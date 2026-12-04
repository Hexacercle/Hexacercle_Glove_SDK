"""12.04 R3 SDK 自检（Python 3.9+，仅标准库）。默认离线检查本机库。"""
import argparse
import ctypes as C
import hashlib
import json
import math
import os
import platform
import sys
import tempfile
import time
from contextlib import ExitStack
from pathlib import Path

U, H, I = C.c_uint32, C.c_void_p, C.c_int
PTR = C.POINTER
MOCAP_VERSION, EXTERNAL_VERSION = 0x00010400, 0x00010000
STABILITY_REVISION = 2026120403
STATUS = {1: "STUB", 2: "NO_GLOVE", 4: "NO_SYNC_FRAME", 8: "R_NOT_DONE", 16: "NOT_IMPLEMENTED"}
STAGES = {0: "无已记录阶段", 1: "参数", 2: "操作系统打开串口", 3: "配置串口", 4: "接收器握手", 5: "接收线程"}
OPEN_HINT = {1: "核对端口参数，双有线须使用两个不同的串口。",
             2: "确认系统能看到指定串口，关闭占用它的程序，并检查读写权限。",
             3: "检查串口驱动和 921600 波特配置，以及 USB 转串口适配器。",
             4: "核对连接模式、设备供电和线缆，再重试。",
             5: "关闭当前会话后重试；如仍失败，保留平台码。"}


class Abi(C.Structure):
    _fields_ = [(s, U) for s in ("struct_size api_version input_version pointer_size quat_size "
        "input_hand_size input_frame_size skeleton_size joint_angles_size calib_size "
        "input_timestamp_offset input_left_offset input_right_offset hand_root_offset hand_tip_offset "
        "skeleton_left_offset skeleton_right_offset skeleton_status_offset angles_left_offset "
        "angles_right_offset angles_status_offset real_joint_count display_joint_count").split()]


class Receive(C.Structure):
    _fields_ = [("struct_size", U), ("version", U)]
    _fields_ += [(s, C.c_uint64) for s in ("bytes", "frames", "checksum_mismatches", "framing_errors")]
    _fields_ += [("rotations", C.c_uint64 * 4)]


class Error(C.Structure):
    _fields_ = [("struct_size", U), ("code", U), ("message_utf8", C.c_char * 128)]


class Pose(C.Structure):
    _fields_ = [("struct_size", U), ("version", U), ("timestamp_ms", C.c_int64),
                ("frame_sequence", U), ("valid_mask", U), ("tracked_mask", U), ("status_flags", U)]
    _fields_ += [(s, (C.c_float * n) * 21) for s, n in (
        ("world_position", 3), ("world_rotation", 4), ("local_position", 3), ("local_rotation", 4),
        ("local_scale", 3), ("world_scale", 3), ("world_matrix", 16))]


class Frame(C.Structure):
    _fields_ = [("struct_size", U), ("version", U), ("update_index", C.c_uint64),
                ("host_timestamp_ms", C.c_int64), ("mocap_status", U), ("tracked_hand_mask", U),
                ("fresh_hand_mask", U), ("angle_valid_mask", U), ("pose", Pose * 2),
                ("flexion_deg", (C.c_float * 15) * 2)]


def sized(cls):
    obj = cls()
    obj.struct_size = C.sizeof(obj)
    return obj


def fail(message):
    raise RuntimeError(message)


def _read_receiver_id(lib, glove):
    # With CDLL, indexing obtains an independent function object. Leave the
    # host application's cached ctypes argtypes/restype untouched.
    wired_mask = lib["hex_glove_get_wired_open_mask"]
    wired_mask.argtypes, wired_mask.restype = (H,), U
    if wired_mask(glove):
        return -3, None
    get_id = lib["hex_glove_get_device_id"]
    get_id.argtypes, get_id.restype = (H, PTR(C.c_char), U), I
    buf = C.create_string_buffer(7)
    if get_id(glove, buf, len(buf)) != 1:
        return 0, None
    digits = buf.raw[:6]
    if not digits.isdigit() or buf.raw[6] != 0:
        return 0, None
    return 1, digits.decode("ascii")


def _slot_id(receiver, hand):
    return receiver + ("-L", "-R")[hand]


def get_hand_source_id(lib, glove, hand):
    """Return (status, source_id or None) for a borrowed, valid SDK handle.

    Pass the ctypes.CDLL used to create glove, its c_void_p (or integer
    address), and 0 for left / 1 for right. Status 1 means that a receiver
    ID is available, 0 means waiting or disconnected, -1 means bad argument,
    and -3 means an active dual-wired session. This only reads the cache.
    A slot can be named even if its hand is offline. Do not pass a destroyed
    handle. Serialize this call with start/abort/destroy in the host.
    """
    addr = glove.value if isinstance(glove, H) else glove
    if (not isinstance(lib, C.CDLL) or type(hand) is not int or hand not in (0, 1)
            or type(addr) is not int or not 0 < addr < (1 << (8 * C.sizeof(H)))):
        return -1, None
    rc, receiver = _read_receiver_id(lib, addr)
    return rc, _slot_id(receiver, hand) if rc == 1 else None


def _source_identity(lib, glove, wired):
    # The doctor knows which transport it opened, even if both wired ports
    # dropped during the observation window and the native open mask is zero.
    rc, receiver = (-3, None) if wired else _read_receiver_id(lib, glove)
    return {"status": rc, "receiver_id": receiver,
            "left_source_id": _slot_id(receiver, 0) if rc == 1 else None,
            "right_source_id": _slot_id(receiver, 1) if rc == 1 else None}


def bind(lib):
    specs = [
        ("glove_create", H), ("glove_abort", None, H), ("glove_destroy", None, H),
        ("mocap_create", H, H), ("mocap_destroy", None, H),
        ("mocap_profile_points_json", I, H, C.c_void_p, U, PTR(U)),
        ("mocap_get_abi_info", I, PTR(Abi)), ("mocap_get_capabilities", U), ("mocap_get_stability_revision", U),
        ("external_create", H, H, H), ("external_destroy", None, H),
        ("external_get_api_version", U), ("external_start", I, H, C.c_char_p),
        ("external_capture", I, H), ("external_update", I, H), ("external_get_frame", I, H, PTR(Frame)),
        ("external_get_last_error", I, H, PTR(Error)), ("mocap_get_status", U, H),
        ("mocap_get_fresh_hand_mask", U, H), ("glove_get_receive_diagnostics", I, H, PTR(Receive)),
        ("glove_start_wired", I, H, C.c_char_p, C.c_char_p), ("glove_get_wired_open_mask", U, H),
        ("glove_get_last_open_error", I, H, PTR(U), PTR(U)),
        ("glove_get_last_wired_open_error", I, H, PTR(I), PTR(U), PTR(U))]
    for name, result, *args in specs:
        fn = getattr(lib, "hex_" + name)
        fn.argtypes, fn.restype = args, result
    return lib


def locate(args, report):
    bits = report["pointer_bits"]
    machine, system = report["machine"].lower(), report["system"]
    if hasattr(sys, "getandroidapilevel") or sys.platform == "android":
        fail("Android 请按 ANDROID_INTEGRATION.zh-CN.md 通过 JNI 查询诊断。")
    if system not in ("Windows", "Linux"):
        fail("本包提供 Windows x64 和 GNU/Linux 桌面动态库，当前平台无法运行此工具。")
    override = args.lib or os.environ.get("HEX_GLOVE_LIBRARY")
    if override:
        return Path(override).expanduser().resolve()
    if system == "Windows" and bits == 64 and machine in ("amd64", "x86_64"):
        targets = [("windows-x64-MSVC", "HexaCercleGlove.dll"), ("windows-x64", "HexaCercleGlove.dll")]
    elif system == "Linux":
        folders = {(64, "x86_64"): "linux-x64", (64, "amd64"): "linux-x64",
                   (64, "aarch64"): "linux-arm64", (64, "arm64"): "linux-arm64",
                   (32, "armv7l"): "linux-armv7hf", (32, "armv8l"): "linux-armv7hf",
                   (32, "aarch64"): "linux-armv7hf"}
        folder = folders.get((bits, machine))
        if not folder:
            fail("没有匹配当前 Python 架构的 GNU/Linux 库。请核对用户空间、浮点 ABI 和 Python 位数。")
        targets = [(folder, "libHexaCercleGlove.so")]
    else:
        fail("Windows 版需要 x64 Python 进程和对应的 x64 DLL。")
    root = Path(__file__).resolve().parents[2]
    candidates = [base / arch / filename for base in (root / "接口文档" / "library", root / "library")
                  for arch, filename in targets]
    report["searched_libraries"] = [str(path) for path in candidates]
    return next((path for path in candidates if path.is_file()), candidates[0])


def external_error(lib, external):
    err = sized(Error)
    rc = lib.hex_external_get_last_error(external, C.byref(err))
    return ({"query_return": rc, "code": err.code, "message": err.message_utf8.decode("utf-8", "replace")}
            if rc else {"query_return": rc})


def open_error(lib, glove, wired):
    hand, stage, code = I(-1), U(), U()
    if wired:
        rc = lib.hex_glove_get_last_wired_open_error(glove, C.byref(hand), C.byref(stage), C.byref(code))
    else:
        rc = lib.hex_glove_get_last_open_error(glove, C.byref(stage), C.byref(code))
    if not rc:
        return {"query_return": rc}
    result = {"query_return": rc, "stage": stage.value, "stage_name": STAGES.get(stage.value, "未知阶段"),
              "platform_code": code.value}
    if wired:
        result["hand"] = hand.value
    if code.value:
        result["platform_message"] = (C.FormatError(code.value) if os.name == "nt" else os.strerror(code.value)).strip()
    return result


def receive(lib, glove):
    d = sized(Receive)
    if not lib.hex_glove_get_receive_diagnostics(glove, C.byref(d)):
        fail("hex_glove_get_receive_diagnostics 返回 0。检查结构体大小与库版本。")
    result = {name: getattr(d, name) for name in ("bytes", "frames", "checksum_mismatches", "framing_errors")}
    result.update(zip(("left_root", "left_tip", "right_root", "right_tip"), d.rotations))
    return result


def classify(hand, mask, delta):
    mask &= 3
    want = {"left": 1, "right": 2, "both": 3}.get(hand, 0)
    target_seen = (mask & want) == want if want else bool(mask)
    if target_seen:
        return 0, "FRESH_INPUT", "采样期间已观察到目标手的新输入。角度、标定和持续帧率需另行验证。"
    if mask:
        return 3, "HAND_MISSING", "仅部分手出现新输入。检查未出现的手是否上电、接收器配对或左右有线端口顺序。"
    if not delta["bytes"]:
        return 3, "NO_RX_BYTES", "端口已打开，采样期间未收到新字节。检查接线、供电、端口选择和连接模式。"
    if not delta["frames"]:
        return 3, "NO_PROTOCOL_FRAMES", "有新字节但未形成协议帧。核对设备、921600 波特率、线缆与 framing_errors。"
    return 3, "NO_FRESH_HAND", "有协议帧，未观察到目标手的新输入。比较左右 root/tip 增量、手套供电及配对。"


def save_new_board(path, data):
    # 同目录完成写入后再发布。若另一进程已创建目标，保留其文件。
    tmp = tempfile.NamedTemporaryFile(dir=path.parent, delete=False)
    try:
        with tmp:
            tmp.write(data)
            tmp.flush()
            os.fsync(tmp.fileno())
        if os.name == "nt":
            os.rename(tmp.name, path)
        else:
            os.link(tmp.name, path)
    finally:
        Path(tmp.name).unlink(missing_ok=True)


def check_profile(args, r, lib, session):
    """在本次离线会话校验完整档或板包。只有显式 --board-out 才创建新板包。"""
    limit = 160 * 1024 * 1024  # HEX_MOCAP_MAX_PROFILE_BYTES
    with args.profile.open("rb") as src:
        data = src.read(limit + 1)
    if not 20 <= len(data) <= limit:
        fail("档案长度无效。请核对源文件和复制后的字节数。")
    layouts = (C.c_int32 * 2)()
    info = r["profile"] = {"bytes": len(data), "sha256": hashlib.sha256(data).hexdigest()}
    if not lib.hex_mocap_profile_layouts(data, len(data), layouts):
        r["failed_call"] = "hex_mocap_profile_layouts"
        fail("无法读取档案型号。请检查文件格式、版本和校验值。")
    info["layouts"] = list(layouts)
    info["import_return"] = lib.hex_mocap_profile_import(session, data, len(data))
    if not info["import_return"]:
        r["failed_call"] = "hex_mocap_profile_import"
        fail("型号可读，完整校验失败。请检查档案来源与模型数据。")
    if not args.board_out:
        return 0, "PROFILE_OK", "档案通过离线导入校验。型号按左右手排列，0 表示缺少该侧零位。"
    if not data.startswith(b"HXMPCR01"):
        fail("补生成板包需要完整的 .hexprofile 原始档案。")
    out = C.create_string_buffer(29999)
    n = lib.hex_mocap_board_encode(data, len(data), out, C.sizeof(out))
    info["board_encode_return"] = n
    if n <= 0 or n > C.sizeof(out):
        meanings = {-1: "检查输入和输出参数，编码源长度上限为 4 MiB",
                    -2: "无法生成合规板包，请保留完整档",
                    -3: "输出容量不足", -4: "SDK 内部错误"}
        fail(f"hex_mocap_board_encode 返回 {n}。{meanings.get(n, '核对库版本')}。")
    # 回读新的包进行完整校验后，再对外提供文件。
    if not lib.hex_mocap_profile_import(session, out, n):
        r["failed_call"] = "hex_mocap_profile_import"
        fail("新板包未通过导入校验，请保留原档并核对库版本。")
    save_new_board(args.board_out, out.raw[:n])
    info["board_out"] = str(args.board_out)
    return 0, "BOARD_CREATED", f"已生成并验证 {n} 字节板包。"


def check(args, r):
    path = locate(args, r)
    r["library"] = str(path)
    if not path.is_file():
        fail("找不到 SDK 动态库。解压本机平台包及其依赖，或用 --lib 指定 DLL/SO 文件。")
    digest = hashlib.sha256()
    try:
        with path.open("rb") as file:
            for block in iter(lambda: file.read(1024 * 1024), b""):
                digest.update(block)
    except OSError:
        r["failed_step"] = "hash_library"
        raise
    r["library_sha256"] = digest.hexdigest()
    with ExitStack() as stack:
        if os.name == "nt":
            stack.enter_context(os.add_dll_directory(str(path.parent)))
        lib = bind(C.CDLL(str(path)))
        abi = sized(Abi)
        if not lib.hex_mocap_get_abi_info(C.byref(abi)):
            fail("hex_mocap_get_abi_info 返回 0。请核对安装包与位数。")
        version, revision = lib.hex_external_get_api_version(), lib.hex_mocap_get_stability_revision()
        r["abi"] = {"mocap_version": hex(abi.api_version), "external_version": hex(version),
                    "pointer_bytes": abi.pointer_size, "quat_bytes": abi.quat_size,
                    "display_joints": abi.display_joint_count, "capabilities": hex(lib.hex_mocap_get_capabilities()),
                    "stability_revision": revision}
        if revision != STABILITY_REVISION:
            r["warnings"].append(f"稳定性修订号 {revision} 与 12.04 R3 基准 {STABILITY_REVISION} 不同。"
                                 "请按主库 SHA-256 核对构建版本。")
        if (abi.api_version, version, abi.pointer_size, abi.quat_size, abi.display_joint_count) != (
                MOCAP_VERSION, EXTERNAL_VERSION, C.sizeof(H), 16, 21):
            fail("ABI 字段与 12.04 头文件不匹配，已停止调用。请使用同一交付包。")
        g = lib.hex_glove_create()
        if not g:
            fail("hex_glove_create 返回 NULL。")
        stack.callback(lib.hex_glove_destroy, g)
        stack.callback(lib.hex_glove_abort, g)
        m = lib.hex_mocap_create(g)
        if not m:
            fail("hex_mocap_create 返回 NULL。")
        stack.callback(lib.hex_mocap_destroy, m)
        e = lib.hex_external_create(g, m)
        if not e:
            fail("hex_external_create 返回 NULL。")
        stack.callback(lib.hex_external_destroy, e)
        f = sized(Frame)

        def required(name, *params):
            if not getattr(lib, "hex_external_" + name)(e, *params):
                r["failed_call"] = "hex_external_" + name
                r["external_error"] = external_error(lib, e)
                r["mocap_status"] = lib.hex_mocap_get_status(m)
                r["receive_total"] = receive(lib, g)
                fail("External 调用返回 0，详见报告中的原始错误。")

        if r["mode"] == "offline":
            try:
                lib.hex_mocap_profile_layouts.argtypes = (H, U, PTR(C.c_int32))
                lib.hex_mocap_board_encode.argtypes = (H, U, H, U)
                lib.hex_mocap_profile_import.argtypes = (H, H, U)
            except AttributeError as exc:
                fail(f"当前库缺少 12.04 R3 的离线接口。用 --lib 指定新发布的 DLL/SO。{exc}")
            lib.hex_mocap_profile_layouts.restype = I
            lib.hex_mocap_board_encode.restype = I
            lib.hex_mocap_profile_import.restype = I
            probe = (C.c_int32 * 2)()
            if lib.hex_mocap_profile_layouts(None, 0, probe) != 0 or lib.hex_mocap_board_encode(None, 0, None, 0) != -1:
                fail("离线档案接口返回值异常，请核对库版本。")
            required_size = U()
            empty_rc = lib.hex_mocap_profile_points_json(m, None, 0, C.byref(required_size))
            r["empty_q17_points_return"] = empty_rc
            if empty_rc != 0:
                fail("新会话尚无 Q17 端点，点表查询应返回 0。")
            if lib.hex_external_get_frame(e, C.byref(f)):
                fail("新会话在 capture 前意外返回了快照。")
            r["expected_before_capture"] = external_error(lib, e)
            if r["expected_before_capture"].get("code") != 6:
                fail("新会话未返回预期的错误码 6。请核对 SDK 版本。")
            required("capture")
            required("get_frame", C.byref(f))
            if f.version != 1 or f.update_index != 1 or f.fresh_hand_mask != 0:
                fail("离线快照的版本、索引或新帧掩码异常。")
            r["receive_total"] = receive(lib, g)
            if args.profile:
                try:
                    return check_profile(args, r, lib, m)
                except OSError as exc:
                    fail(f"档案读写失败。核对输入文件、目标目录权限与同名文件。{exc}")
            return 0, "OFFLINE_OK", "动态库、ABI、句柄与快照检查通过。未打开串口，设备链路尚未验证。"

        wired = r["mode"] == "wired"
        if wired:
            rc = lib.hex_glove_start_wired(g, args.left_port.encode(), args.right_port.encode())
        else:
            rc = lib.hex_external_start(e, args.port.encode())
        if not rc:
            r["failed_call"] = "hex_glove_start_wired" if wired else "hex_external_start"
            if not wired:
                r["external_error"] = external_error(lib, e)
            r["open_error"] = open_error(lib, g, wired)
            return 1, "OPEN_FAILED", OPEN_HINT.get(r["open_error"].get("stage"), "查看原始阶段、平台码和端口名。")

        before = receive(lib, g)
        start = time.monotonic()
        seen, ext_seen, tracked_seen, angle_seen, status_seen, last_fresh = 0, 0, 0, 0, 0, [None, None]
        samples = 0
        while True:
            required("update")
            raw = lib.hex_mocap_get_fresh_hand_mask(m)
            required("get_frame", C.byref(f))
            samples += 1
            elapsed = time.monotonic() - start
            for h in (0, 1):
                if raw & (1 << h):
                    last_fresh[h] = round(elapsed, 3)
            seen |= raw
            ext_seen |= f.fresh_hand_mask
            tracked_seen |= f.tracked_hand_mask
            angle_seen |= f.angle_valid_mask
            status_seen |= f.mocap_status
            if elapsed >= args.timeout:
                break
            time.sleep(min(.02, args.timeout - elapsed))
        after = receive(lib, g)
        delta = {key: value - before[key] for key, value in after.items()}
        r.update(samples=samples, elapsed_seconds=round(elapsed, 3), receive_total=after,
                 receive_delta=delta, mocap_fresh_seen_mask=seen, external_fresh_seen_mask=ext_seen,
                 tracked_seen_mask=tracked_seen, angle_valid_seen_mask=angle_seen,
                 last_fresh_seconds_from_start=last_fresh, last_mocap_status=f.mocap_status,
                 mocap_status_seen_bits=status_seen, status_names_seen=[s for bit, s in STATUS.items() if status_seen & bit])
        if wired:
            r["wired_open_mask_at_end"] = lib.hex_glove_get_wired_open_mask(g)
        r["source_identity"] = _source_identity(lib, g, wired)
        if delta["checksum_mismatches"] or delta["framing_errors"]:
            r["warnings"].append("接收异常计数增加。核对线缆和波特率。校验不符计数不等于丢帧数。")
        return classify(args.hand, seen, delta)


def parse(argv):
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--port", help="接收器串口，如 COM3 或 /dev/ttyUSB0")
    p.add_argument("--left-port", help="双有线的左手串口")
    p.add_argument("--right-port", help="双有线的右手串口")
    p.add_argument("--hand", choices=("any", "left", "right", "both"), default="any", help="需要观察到新输入的手")
    p.add_argument("--timeout", type=float, default=5., help="串口成功打开后的采样秒数，默认 5")
    p.add_argument("--lib", help="本机 SDK 动态库文件的路径，默认从本包定位")
    p.add_argument("--profile", type=Path, help="离线读取左右手型号并完整校验 .hexprofile 或 .hxb")
    p.add_argument("--board-out", type=Path, help="从 --profile 完整档生成新 .board.hxb 文件")
    p.add_argument("--json", metavar="PATH", help="写到新 JSON 文件（已存在则不覆盖并退出 1）；用 - 将 JSON 单独输出到 stdout")
    a = p.parse_args(argv)
    ports = [s for s in (a.port, a.left_port, a.right_port) if s is not None]
    if ports and a.profile:
        p.error("--profile 仅用于离线检查，请省略串口参数。")
    if a.board_out and (not a.profile or not a.board_out.name.lower().endswith(".board.hxb")):
        p.error("--board-out 需要 --profile 和一个以 .board.hxb 结尾的新文件名。")
    if a.json and a.json != "-" and any(
        path and path.resolve() == Path(a.json).resolve() for path in (a.profile, a.board_out)
    ):
        p.error("诊断报告需要使用独立文件名。")
    if any(not s.strip() for s in ports) or (a.port and (a.left_port or a.right_port)) or bool(a.left_port) != bool(a.right_port):
        p.error("请单独提供 --port，或同时提供 --left-port 和 --right-port。")
    if a.left_port and os.path.normcase(a.left_port) == os.path.normcase(a.right_port):
        p.error("左右有线串口不能相同。")
    if not ports and a.hand != "any":
        p.error("指定 --hand 时需要提供实际端口。")
    if not math.isfinite(a.timeout) or not 0 < a.timeout <= 300:
        p.error("--timeout 必须大于 0 且不超过 300 秒。")
    return a


def show(r):
    print(f"[{r['result']}] {r['hint']}")
    print(f"{r['system']} {r['machine']} / Python {r['python']} ({r['pointer_bits']} 位)")
    if r.get("library"):
        print("SDK", r["library"])
    if "library_sha256" in r:
        print("主库 SHA-256", r["library_sha256"])
    if "profile" in r:
        print("档案校验结果", r["profile"])
    if "abi" in r:
        abi = r["abi"]
        print(f"Mocap API {abi['mocap_version']} / External API {abi['external_version']} / "
              f"稳定性修订号 {abi['stability_revision']}")
    if "failed_call" in r:
        print(f"{r['failed_call']} 返回 0")
    if "external_error" in r:
        err = r["external_error"]
        print(f"External 错误码 {err.get('code', '未取得')}  {err.get('message', '')}")
    if "open_error" in r:
        err = r["open_error"]
        print(f"串口阶段 {err.get('stage', '未取得')} {err.get('stage_name', '')}，"
              f"系统码 {err.get('platform_code', '未取得')} {err.get('platform_message', '')}")
        if "hand" in err:
            print("失败侧", {-1: "未定位到单侧", 0: "左", 1: "右"}.get(err["hand"], err["hand"]))
    if "receive_delta" in r:
        d = r["receive_delta"]
        print(f"采样 {r['elapsed_seconds']:.3f} 秒，新增 {d['bytes']} 字节、{d['frames']} 个协议帧，"
              f"校验不符 {d['checksum_mismatches']}，帧格式错误 {d['framing_errors']}。")
        print(f"旋转包增量  左 root/tip {d['left_root']}/{d['left_tip']}，"
              f"右 root/tip {d['right_root']}/{d['right_tip']}。")
        print(f"窗口内掩码（1 左、2 右）  Mocap 新输入 {r['mocap_fresh_seen_mask']}，"
              f"External 新快照 {r['external_fresh_seen_mask']}，跟踪 {r['tracked_seen_mask']}，"
              f"角度有效 {r['angle_valid_seen_mask']}。最后 Mocap 状态 {r['last_mocap_status']:#x}。")
    if "source_identity" in r:
        identity = r["source_identity"]
        if identity["status"] == 1:
            print(f"接收器 {identity['receiver_id']}，左来源 {identity['left_source_id']}，"
                  f"右来源 {identity['right_source_id']}。有无新输入请看上方 Mocap 新输入掩码。")
        elif identity["status"] == -3:
            print("来源编号状态 -3。双有线连接没有共享接收器 ID。")
        else:
            print("来源编号状态 0。本次采样结束时尚无可读的接收器 ID。")
    for warning in r["warnings"]:
        print(warning)


def main(argv=None):
    a = parse(argv)
    r = {"schema_version": 1, "system": platform.system(), "machine": platform.machine(),
         "python": platform.python_version(), "pointer_bits": C.sizeof(H) * 8,
         "mode": "receiver" if a.port else "wired" if a.left_port else "offline",
         "ports": [s for s in (a.port, a.left_port, a.right_port) if s],
         "hand": a.hand, "warnings": []}
    try:
        code, result, hint = check(a, r)
    except (OSError, AttributeError, RuntimeError) as exc:
        code, result, hint = 1, "CHECK_FAILED", str(exc)
        if isinstance(exc, OSError):
            r["os_error"] = {"errno": exc.errno, "winerror": getattr(exc, "winerror", None)}
            hint = (f"无法读取 SDK 主库以计算 SHA-256。{hint}" if r.get("failed_step") == "hash_library"
                    else hint + " 请检查库路径、Python 位数及同目录运行库。")
    r.update(exit_code=code, result=result, hint=hint)
    if a.json == "-":
        # ASCII JSON also round-trips through non-UTF-8 Windows pipes.
        print(json.dumps(r, ensure_ascii=True, indent=2))
    else:
        show(r)
        if a.json:
            try:
                with open(a.json, "x", encoding="utf-8") as file:
                    json.dump(r, file, ensure_ascii=False, indent=2)
                    file.write("\n")
                print("已保存诊断报告", a.json)
            except FileExistsError:
                print(f"[REPORT_WRITE_FAILED] 报告文件已存在且未覆盖：{a.json}。请换文件名。命令退出码 1。")
                return 1
            except OSError as exc:
                print(f"[REPORT_WRITE_FAILED] 无法完成报告写入：{exc}。命令退出码 1。")
                return 1
    return code


if __name__ == "__main__":
    sys.exit(main())

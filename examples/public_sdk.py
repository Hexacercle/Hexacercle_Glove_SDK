"""ctypes bindings used by the public Python examples."""
import ctypes as C
import os
from pathlib import Path
import platform
import time
from contextlib import ExitStack, contextmanager

HERE = Path(__file__).resolve().parent
U32, I32, I64, U64, F32 = C.c_uint32, C.c_int32, C.c_int64, C.c_uint64, C.c_float
PTR, HANDLE, STR = C.POINTER, C.c_void_p, C.c_char_p
NODES = 21
ALL_NODES = (1 << NODES) - 1
FINGERS = ("thumb", "index", "middle", "ring", "little")

class Vec3(C.Structure):
    _fields_ = [(name, F32) for name in ("x", "y", "z")]


class Quat(C.Structure):
    _fields_ = [(name, F32) for name in ("x", "y", "z", "w")]


class Pose(C.Structure):
    _fields_ = [("struct_size", U32), ("version", U32), ("timestamp_ms", I64)]
    _fields_ += [(name, U32) for name in ("frame_sequence", "valid_mask", "tracked_mask", "status_flags")]
    _fields_ += [
        ("world_position", Vec3 * NODES), ("world_rotation", Quat * NODES),
        ("local_position", Vec3 * NODES), ("local_rotation", Quat * NODES),
        ("local_scale", Vec3 * NODES), ("world_scale", Vec3 * NODES),
        ("world_matrix", (F32 * 16) * NODES),
    ]


class Skeleton(C.Structure):
    _fields_ = [
        ("struct_size", U32), ("version", U32), ("parent", I32 * NODES),
        ("rest_local_position", Vec3 * NODES), ("rest_local_rotation", Quat * NODES),
        ("rest_local_scale", Vec3 * NODES), ("root_position", Vec3),
        ("root_rotation", Quat), ("root_scale", Vec3),
    ]


class Angles(C.Structure):
    _fields_ = [(name, U32) for name in ("struct_size", "version", "valid_mask", "calibrated")]
    _fields_ += [
        ("timestamp_ms", I64), ("frame_sequence", U32), ("flags", U32),
        ("finger", (F32 * 4) * 5), ("ui_finger", (F32 * 4) * 5),
        ("palm_twist_degrees", Vec3), ("thumb_twist_degrees", F32),
        ("thumb_plane_degrees", F32), ("thumb_hardware_smoothed_degrees", F32),
        ("thumb_hardware_255", I32), ("thumb_flexion_readout_degrees", F32),
        ("thumb_to_tip_mm", F32 * 4), ("wrist_speed_deg_sec", F32),
        ("wrist_smooth_blend", F32), ("finger_speed_deg_sec", F32 * 5),
    ]
    _fields_ += [(name, U32) for name in (
        "flex_hold_mask", "spread_hold_mask", "static_hold_mask", "thumb_plane_valid")]


class Config(C.Structure):
    _fields_ = [("struct_size", U32), ("version", U32)]
    _fields_ += [(name, I32) for name in (
        "auto_detect", "auto_reconnect", "probe_ms", "reconnect_ms", "data_timeout_ms",
        "auto_load_profile", "auto_save_profile")]
    _fields_ += [("preferred_port_utf8", C.c_char * 256), ("profile_dir_utf8", C.c_char * 512)]


class Status(C.Structure):
    _fields_ = [(name, U32) for name in (
        "struct_size", "version", "phase", "receiver_phase", "online_hand_mask",
        "fresh_hand_mask", "streaming_hand_mask", "attempts", "failures", "last_error",
        "event_sequence", "last_event")]
    _fields_ += [
        ("timestamp_ms", I64), ("last_fresh_ms", I64 * 2), ("port_utf8", C.c_char * 256),
        ("device_code", (C.c_char * 3) * 2),
    ]
    _fields_ += [(name, U32) for name in (
        "profile_loaded", "operation_sequence", "operation_kind", "operation_state",
        "operation_error", "port_error_stage", "platform_error_code", "stream_requested")]


class Event(C.Structure):
    _fields_ = [
        ("struct_size", U32), ("sequence", U32), ("kind", U32), ("error", U32),
        ("timestamp_ms", I64), ("operation_sequence", U32), ("message_utf8", C.c_char * 160),
    ]


class HardwareInfo(C.Structure):
    _fields_ = [("struct_size", U32)]
    _fields_ += [(name, I32) for name in (
        "valid", "layout", "glove_size", "sensor_count", "all_sys_mag_ready")]
    _fields_ += [("ready_sensor_mask", U32)]
    _fields_ += [(name, C.c_uint8) for name in (
        "hardware_major", "hardware_minor", "software_major", "software_minor")]
    _fields_ += [("device_code", C.c_char * 3)]
    _fields_ += [(name, C.c_uint8 * 11) for name in (
        "sensor_sys", "sensor_gyro", "sensor_acc", "sensor_mag")]
    _fields_ += [("glove_model", C.c_int8), ("revision", U64)]


class Receive(C.Structure):
    _fields_ = [
        ("struct_size", U32), ("version", U32), ("bytes", U64), ("frames", U64),
        ("checksum_mismatches", U64), ("framing_errors", U64), ("rotations", U64 * 4),
    ]


class RInfo(C.Structure):
    _fields_ = [
        ("struct_size", U32), ("state", I32), ("hand_mask", I32),
        ("progress", F32), ("fresh_hand_mask", U32),
    ]


def sized(cls):
    value = cls()
    value.struct_size = C.sizeof(value)
    return value


def locate(path):
    if path or os.environ.get("HEX_GLOVE_LIBRARY"):
        return Path(path or os.environ["HEX_GLOVE_LIBRARY"]).resolve(strict=True)
    library = HERE.parent / "接口文档" / "library"
    machine = platform.machine().lower()
    if os.name == "nt" and machine in ("amd64", "x86_64") and C.sizeof(HANDLE) == 8:
        candidates = [library / target / "HexaCercleGlove.dll"
                      for target in ("windows-x64-MSVC", "windows-x64")]
    elif platform.system() == "Linux":
        target = {"x86_64": "linux-x64", "aarch64": "linux-arm64",
                  "arm64": "linux-arm64", "armv7l": "linux-armv7hf"}.get(machine)
        candidates = [library / target / "libHexaCercleGlove.so"] if target else []
    else:
        candidates = []
    for candidate in candidates:
        if candidate.is_file():
            return candidate
    raise FileNotFoundError("SDK library missing for this process architecture; specify --lib")


def bind(lib, name, result, *args):
    fn = getattr(lib, name)
    fn.restype, fn.argtypes = result, args
    return fn


def connection_args(parser, positional=True):
    if positional:
        parser.add_argument("receiver", nargs="?", help="receiver port, e.g. COM3 or /dev/ttyUSB0")
    parser.add_argument("--port", help="receiver port")
    parser.add_argument("--wired", nargs=2, metavar=("LEFT", "RIGHT"), help="two distinct wired ports")
    parser.add_argument("--lib", type=Path, help="SDK DLL or .so")
    parser.add_argument("--profile", type=Path, help="import a matching saved calibration profile in memory")
    parser.add_argument("--profile-dir", type=Path, help="read port-bound profiles from this directory")
    parser.add_argument("--r", action="store_true", help="request a two-second remount R after fresh input")
    parser.add_argument("--check", action="store_true", help="check SDK and sessions without opening ports")


def check_options(parser, args):
    args.receiver = getattr(args, "receiver", None)
    if sum(bool(value) for value in (args.receiver, args.port, args.wired)) > 1:
        parser.error("choose one receiver port or --wired LEFT RIGHT")
    if args.wired and args.wired[0].casefold() == args.wired[1].casefold():
        parser.error("wired ports must be distinct")
    if args.profile and args.profile_dir:
        parser.error("choose --profile or --profile-dir")


class Session:
    def __init__(self, lib, stack, args):
        self.lib = lib
        self.started = time.monotonic_ns()
        self.r_requested = False
        self.cursor = 0
        self.glove = bind(lib, "hex_glove_create", HANDLE)()
        if not self.glove:
            raise RuntimeError("Cannot create glove")
        stack.callback(bind(lib, "hex_glove_destroy", None, HANDLE), self.glove)
        self.mocap = bind(lib, "hex_mocap_create", HANDLE, HANDLE)(self.glove)
        if not self.mocap:
            raise RuntimeError("Cannot create mocap")
        stack.callback(bind(lib, "hex_mocap_destroy", None, HANDLE), self.mocap)
        if args.profile:
            image = args.profile.read_bytes()
            if not image or len(image) > 0xFFFFFFFF:
                raise ValueError("Empty or oversized profile")
            import_profile = bind(lib, "hex_mocap_profile_import", C.c_int, HANDLE, STR, U32)
            if not import_profile(self.mocap, image, len(image)):
                raise RuntimeError(f"SDK rejected profile {args.profile}")
        config = sized(Config)
        if not bind(lib, "hex_partner_config_init", C.c_int, PTR(Config))(C.byref(config)):
            raise RuntimeError(f"Invalid HexPartnerConfig size: {C.sizeof(config)}")
        config.auto_load_profile = 0
        config.auto_save_profile = 0
        preferred = getattr(args, "receiver", None) or args.port
        if preferred:
            config.preferred_port_utf8 = preferred.encode("utf-8")
            config.auto_detect = 0
        if args.profile_dir:
            config.profile_dir_utf8 = str(args.profile_dir.resolve(strict=True)).encode("utf-8")
            config.auto_load_profile = 1
        if args.wired:
            create = bind(lib, "hex_partner_create_wired", HANDLE, HANDLE, HANDLE, HANDLE, PTR(Config), STR, STR)
            self.partner = create(self.glove, self.mocap, None, C.byref(config), *(p.encode("utf-8") for p in args.wired))
        else:
            create = bind(lib, "hex_partner_create", HANDLE, HANDLE, HANDLE, HANDLE, PTR(Config))
            self.partner = create(self.glove, self.mocap, None, C.byref(config))
        if not self.partner:
            raise RuntimeError("Cannot create partner session")
        stack.callback(bind(lib, "hex_partner_destroy", None, HANDLE), self.partner)
        self._connect = bind(lib, "hex_partner_connect", C.c_int, HANDLE, I64)
        self._tick = bind(lib, "hex_partner_tick", C.c_int, HANDLE, I64)
        self._status = bind(lib, "hex_partner_get_status", C.c_int, HANDLE, PTR(Status))
        self._event = bind(lib, "hex_partner_get_event", C.c_int, HANDLE, U32, PTR(Event))
        self._pose = bind(lib, "hex_mocap_get_display_pose", C.c_int, HANDLE, C.c_int, PTR(Pose))
        self._angles = bind(lib, "hex_mocap_get_precise_angles", C.c_int, HANDLE, C.c_int, PTR(Angles))
        self._skeleton = bind(lib, "hex_mocap_get_skeleton_definition", C.c_int, HANDLE, C.c_int, PTR(Skeleton))
        self._start_r = bind(lib, "hex_mocap_start_r_capture_remount", C.c_int, HANDLE, C.c_int, F32)
        self._r_info = bind(lib, "hex_mocap_get_r_capture_info", C.c_int, HANDLE, PTR(RInfo))

    def now(self):
        return (time.monotonic_ns() - self.started) // 1_000_000

    def connect(self):
        if not self._connect(self.partner, self.now()):
            raise RuntimeError(f"Connection request failed, error={self.status().last_error}")

    def status(self):
        value = sized(Status)
        if not self._status(self.partner, C.byref(value)):
            raise RuntimeError(f"Cannot read status, size={C.sizeof(value)}")
        return value

    def tick(self, start_r=False):
        updated = self._tick(self.partner, self.now())
        status = self.status()
        if updated != 1:
            raise RuntimeError(f"Partner update failed, phase={status.phase}, error={status.last_error}")
        if start_r and status.fresh_hand_mask and not self.r_requested:
            self.r_requested = True
            if not self._start_r(self.mocap, status.fresh_hand_mask, 2.0):
                raise RuntimeError("R request failed; check SDK R diagnostics and current hand pose")
        if self.r_requested:
            info = sized(RInfo)
            if self._r_info(self.mocap, C.byref(info)) and info.state == 3:
                raise RuntimeError("R sampling failed; check hand position and connection")
        return status

    def events(self):
        event = sized(Event)
        while self._event(self.partner, self.cursor, C.byref(event)) == 1:
            self.cursor = event.sequence
            yield event.sequence, event.kind, event.error

    def pose(self, hand):
        value = sized(Pose)
        return value if self._pose(self.mocap, hand, C.byref(value)) else None

    def angles(self, hand):
        value = sized(Angles)
        return value if self._angles(self.mocap, hand, C.byref(value)) else None

    def skeleton(self, hand):
        value = sized(Skeleton)
        return value if self._skeleton(self.mocap, hand, C.byref(value)) else None

    def _read_hardware(self, hand):
        if not hasattr(self.lib, "hex_glove_get_hardware_info"):
            return None
        value = sized(HardwareInfo)
        read = bind(self.lib, "hex_glove_get_hardware_info", C.c_int, HANDLE, C.c_int, PTR(HardwareInfo))
        return value if read(self.glove, hand, C.byref(value)) == 1 else None

    def probe_model_field(self):
        # Call only on a new, disconnected session. Older DLLs had an unused
        # padding byte here. Only a library reporting UNKNOWN can supply a model.
        baseline = self._read_hardware(0)
        return baseline is not None and not baseline.valid and baseline.glove_model == -1

    def hardware_info(self, hand, model_available):
        hw = self._read_hardware(hand)
        if hw is None:
            return dict(read_ok=False)
        model = hw.glove_model if hw.valid and model_available and 0 <= hw.glove_model <= 3 else -1
        size = hw.glove_size if hw.valid and 0 <= hw.glove_size <= 3 else -1
        layout = hw.layout if hw.valid and hw.layout in (7, 11) else 0
        return dict(read_ok=True, valid=bool(hw.valid), layout=layout, glove_model=model,
                    glove_size=size, revision=hw.revision)

    def receive(self):
        value = sized(Receive)
        receiver = bind(self.lib, "hex_glove_get_receive_diagnostics", C.c_int, HANDLE, PTR(Receive))
        if not receiver(self.glove, C.byref(value)):
            raise RuntimeError("Cannot read receive diagnostics")
        return value

    def ports(self):
        list_ports = bind(self.lib, "hex_glove_list_ports", C.c_int, HANDLE, U32, PTR(U32))
        required = U32()
        if not list_ports(None, 0, C.byref(required)):
            raise RuntimeError("Cannot query serial port list size")
        for _ in range(2):
            buffer = C.create_string_buffer(required.value)
            if list_ports(C.cast(buffer, HANDLE), len(buffer), C.byref(required)):
                return buffer.value.decode("utf-8", errors="replace").splitlines()
        raise RuntimeError("Cannot read serial port list")


@contextmanager
def open_session(args):
    library = locate(args.lib)
    with ExitStack() as stack:
        if os.name == "nt":
            stack.enter_context(os.add_dll_directory(str(library.parent)))
        sdk = C.CDLL(str(library))
        yield Session(sdk, stack, args), library


def pose_record(pose, hand):
    def vec(values, fields):
        return [[getattr(value, name) for name in fields] for value in values]

    return {
        "hand": hand, "timestamp_ms": pose.timestamp_ms, "frame_sequence": pose.frame_sequence,
        "valid_mask": pose.valid_mask, "tracked_mask": pose.tracked_mask,
        "local_rotation": vec(pose.local_rotation, "xyzw"),
        "world_rotation": vec(pose.world_rotation, "xyzw"),
        "local_position": vec(pose.local_position, "xyz"),
        "world_position": vec(pose.world_position, "xyz"),
        "local_scale": vec(pose.local_scale, "xyz"),
    }

"""Export a local calibration point table from a saved profile without hardware."""
import argparse
import ctypes as c
from hashlib import sha256
import json
import os
from pathlib import Path
import tempfile


def export_points(library, profile, directory):
    image = profile.read_bytes()
    if not image or len(image) > 0xffffffff:
        raise ValueError("Invalid profile size")
    digest = sha256(image).hexdigest()
    library = library.resolve(strict=True)
    loader = os.add_dll_directory(str(library.parent)) if os.name == "nt" else None
    try:
        sdk = c.CDLL(str(library))
        def api(name, result, *args):
            proc = getattr(sdk, "hex_mocap_" + name)
            proc.argtypes, proc.restype = args, result
            return proc
        ptr, u32 = c.c_void_p, c.c_uint32
        create = api("create", ptr, ptr)
        destroy = api("destroy", None, ptr)
        read = api("profile_import", c.c_int, ptr, ptr, u32)
        points = api("profile_points_json", c.c_int, ptr, ptr, u32, c.POINTER(u32))
        session = create(None)
        if not session:
            raise RuntimeError("Could not create an offline SDK session")
        try:
            if not read(session, image, len(image)):
                raise ValueError("The SDK rejected this calibration profile")
            n = u32()
            if not points(session, None, 0, c.byref(n)) or not n.value:
                raise ValueError("This profile has no exportable Q17 endpoint table")
            blob = c.create_string_buffer(n.value)
            if not points(session, blob, len(blob), c.byref(n)) or not 1 <= n.value <= len(blob) or blob[n.value-1] != b"\0":
                raise RuntimeError("The SDK could not generate the calibration point table")
            payload = blob.raw[:n.value-1]
        finally:
            destroy(session)
    finally:
        if loader:
            loader.close()
    # Match Unity's envelope, preserving the SDK's float precision and ordering.
    table = json.loads(payload)
    if not isinstance(table, dict) or "sourceSha256" in table or not payload.startswith(b"{"):
        raise ValueError("Unrecognized point table")
    result = b'{"sourceSha256":"' + digest.encode("ascii") + b'",' + payload[1:]
    directory.mkdir(exist_ok=True, parents=True)
    output = directory / (digest + ".points.json")
    if output.resolve() == profile.resolve():
        raise ValueError("Refusing to replace the source")
    tmp = None
    try:
        with tempfile.NamedTemporaryFile("wb", dir=directory, suffix=".tmp", delete=False) as f:
            tmp = Path(f.name)
            f.write(result)
            f.flush()
            os.fsync(f.fileno())
        os.replace(tmp, output)
    finally:
        if tmp:
            tmp.unlink(missing_ok=True)
    return output


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("library", type=Path, help="Native SDK DLL or shared library")
    parser.add_argument("profile", type=Path, help="Source .hexprofile or .hxb")
    parser.add_argument("directory", type=Path, help="Local output directory")
    args = parser.parse_args()
    try:
        print(export_points(args.library, args.profile, args.directory))
    except (ValueError, OSError, RuntimeError, AttributeError) as e:
        parser.exit(1, f"{e}\n")

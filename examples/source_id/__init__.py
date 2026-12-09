"""Logical receiver IDs for a live SDK glove handle."""
import ctypes as C

H = C.c_void_p
U = C.c_uint32
I = C.c_int
PTR = C.POINTER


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

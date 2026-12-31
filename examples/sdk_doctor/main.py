"""Diagnose SDK loading, serial ports, received frames and connection faults."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from public_sdk import check_options, connection_args, open_session


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    connection_args(parser)
    parser.add_argument("--timeout", type=float, default=5, help="seconds to poll an explicitly selected connection")
    parser.add_argument("--hand", choices=("any", "left", "right", "both"), default="any")
    parser.add_argument("--json", metavar="PATH", help="new JSON file, or - for stdout")
    args = parser.parse_args()
    check_options(parser, args)
    if not 0 < args.timeout <= 3600:
        parser.error("--timeout must be in (0, 3600]")
    report = {}
    with open_session(args) as (session, library):
        report.update(library=str(library), ports=session.ports(),
                      profile_imported=bool(args.profile), library_sha256=sha256(library.read_bytes()).hexdigest())
        model_available = session.probe_model_field()
        observed = 0
        events = []
        live = bool(args.receiver or args.port or args.wired) and not args.check
        if live:
            session.connect()
            deadline = time.monotonic() + args.timeout
            while time.monotonic() < deadline:
                observed |= session.tick(args.r).fresh_hand_mask
                events.extend(dict(sequence=s, kind=k, error=e) for s, k, e in session.events())
                time.sleep(0.016)
        status = session.status()
        received = session.receive()
        needed = {"any": 0, "left": 1, "right": 2, "both": 3}[args.hand]
        success = not live or bool(observed and (observed & needed) == needed)
        report.update(
            ok=success, phase=status.phase, error=status.last_error,
            port_error_stage=status.port_error_stage, platform_error_code=status.platform_error_code,
            observed_hand_mask=observed, bytes=received.bytes, frames=received.frames,
            checksum_mismatches=received.checksum_mismatches, framing_errors=received.framing_errors,
            rotations=dict(zip(('left_root','left_tip','right_root','right_tip'), received.rotations)),
            hardware=dict(left=session.hardware_info(0, model_available),
                          right=session.hardware_info(1, model_available)),
            events=events,
        )
    output = json.dumps(report, ensure_ascii=False, indent=2)
    if args.json not in (None, "-"):
        with Path(args.json).open("x", encoding="utf-8") as file:
            file.write(output + "\n")
    else:
        print(output)
    return 0 if success else 1


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, RuntimeError) as error:
        sys.exit(str(error))

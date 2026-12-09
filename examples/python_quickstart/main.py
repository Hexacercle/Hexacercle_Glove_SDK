"""Connect a receiver and read the SDK's latest tracked hand pose."""
import argparse
from pathlib import Path
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from public_sdk import check_options, connection_args, open_session


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    connection_args(parser)
    parser.add_argument("--seconds", type=float, default=10, help="seconds to poll the receiver")
    args = parser.parse_args()
    check_options(parser, args)
    if not 0 < args.seconds <= 3600:
        parser.error("--seconds must be in (0, 3600]")
    with open_session(args) as (session, library):
        print(f"SDK {session.revision()}  {library}")
        if args.check:
            print(f"Offline session ready, phase={session.status().phase}")
            return 0
        session.connect()
        deadline = time.monotonic() + args.seconds
        last = {}
        status = session.status()
        while time.monotonic() < deadline:
            status = session.tick(args.r)
            for hand in (0, 1):
                if not status.fresh_hand_mask & (1 << hand):
                    continue
                pose = session.pose(hand)
                if pose is None or pose.valid_mask & pose.tracked_mask & 1 == 0:
                    continue
                if last.get(hand) == pose.frame_sequence:
                    continue
                last[hand] = pose.frame_sequence
                p = pose.world_position[0]
                print(f"hand={hand} sequence={pose.frame_sequence} palm_m=({p.x:.3f}, {p.y:.3f}, {p.z:.3f})")
            time.sleep(0.016)
        if not last:
            print(f"No tracked frame. phase={status.phase} error={status.last_error}", file=sys.stderr)
        return 0 if last else 1


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, RuntimeError) as error:
        sys.exit(str(error))

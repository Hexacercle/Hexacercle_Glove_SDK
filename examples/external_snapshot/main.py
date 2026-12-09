"""Read dual-hand poses and angles after one SDK update, with JSONL and CSV export."""
import argparse
import csv
from contextlib import ExitStack
import json
from pathlib import Path
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from public_sdk import ALL_NODES, FINGERS, check_options, connection_args, open_session, pose_record

MOVING_NODES = ALL_NODES ^ sum(1 << node for node in range(4, 21, 4))
ANGLE_FIELDS = [f"{finger}_{axis}_deg" for finger in FINGERS for axis in ("mcp", "pip", "dip", "spread")]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    connection_args(parser)
    parser.add_argument("--ticks", type=int, default=300)
    parser.add_argument("--jsonl", help="new JSONL file, or - for stdout")
    parser.add_argument("--csv", type=Path, help="new CSV of timestamped finger angles")
    parser.add_argument("--pose-dir", type=Path, help="new directory for the last tracked 21-joint pose per hand")
    args = parser.parse_args()
    check_options(parser, args)
    if not 1 <= args.ticks <= 225000:
        parser.error("--ticks must be 1 to 225000")
    with open_session(args) as (session, _), ExitStack() as files:
        if args.check:
            print(f"Offline session ready, SDK={session.revision()} phase={session.status().phase}")
            return 0
        session.connect()
        if args.pose_dir:
            args.pose_dir.mkdir(exist_ok=False)
        output = sys.stdout if args.jsonl in ("-", None) else files.enter_context(
            open(args.jsonl, "x", encoding="utf-8"))
        writer = None
        if args.csv:
            f = files.enter_context(args.csv.open("x", encoding="utf-8", newline=""))
            writer = csv.writer(f)
            writer.writerow(["update_index", "timestamp_ms", "frame_sequence", "hand", "valid_mask", *ANGLE_FIELDS])
        latest = {}
        last_sequence = {}
        for tick in range(args.ticks):
            status = session.tick(args.r)
            hands = []
            for hand in (0, 1):
                if not status.fresh_hand_mask & (1 << hand):
                    continue
                pose = session.pose(hand)
                if pose is None or pose.valid_mask != ALL_NODES or pose.tracked_mask & MOVING_NODES != MOVING_NODES:
                    continue
                if last_sequence.get(hand) == pose.frame_sequence:
                    continue
                last_sequence[hand] = pose.frame_sequence
                record = pose_record(pose, hand)
                record["update_index"] = tick
                latest[hand] = record.copy()
                angles = session.angles(hand)
                if angles and angles.calibrated and angles.valid_mask and angles.frame_sequence == pose.frame_sequence:
                    record["angle_valid_mask"] = angles.valid_mask
                    record["angles_deg"] = [list(row) if angles.valid_mask & (1 << finger) else None
                                            for finger, row in enumerate(angles.finger)]
                    if writer:
                        flat = [value for row in record["angles_deg"] for value in (row or [None] * 4)]
                        writer.writerow([tick, angles.timestamp_ms, angles.frame_sequence, hand, angles.valid_mask, *flat])
                hands.append(record)
            if hands:
                print(json.dumps({"update_index": tick, "fresh_hand_mask": status.fresh_hand_mask,
                                  "hands": hands}, ensure_ascii=False, allow_nan=False), file=output, flush=True)
            time.sleep(0.016)
        if args.pose_dir:
            for hand, record in latest.items():
                dest = args.pose_dir / ("left.json" if hand == 0 else "right.json")
                with dest.open("x", encoding="utf-8") as file:
                    json.dump(record, file, ensure_ascii=False, allow_nan=False)
        if not latest:
            print(f"No tracked frame. phase={status.phase} error={status.last_error}", file=sys.stderr)
        return 0 if latest else 1


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, RuntimeError) as error:
        sys.exit(str(error))

"""Render the two 21-joint hand skeletons using the public SDK and MuJoCo."""
import argparse
import ctypes as C
import json
from pathlib import Path
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from public_sdk import (ALL_NODES, HANDLE, NODES, Skeleton, bind, check_options,
                        connection_args, open_session, sized)


def load_model(session, model_path, hands):
    model = json.loads(model_path.read_text(encoding="utf-8"))["hands"]
    install = bind(session.lib, "hex_mocap_set_skeleton_definition", C.c_int, HANDLE, C.c_int, C.POINTER(Skeleton))
    for hand in hands:
        data = model["left" if hand == 0 else "right"]
        skeleton = sized(Skeleton)
        skeleton.version = 1
        for field in ("parent", "rest_local_position", "rest_local_rotation", "rest_local_scale"):
            source = data[field]
            target = getattr(skeleton, field)
            if len(source) != NODES:
                raise ValueError(f"{field} requires {NODES} entries")
            for index, value in enumerate(source):
                target[index] = int(value) if field == "parent" else target._type_(*value)
        for field in ("root_position", "root_rotation", "root_scale"):
            setattr(skeleton, field, type(getattr(skeleton, field))(*data[field]))
        if not install(session.mocap, hand, C.byref(skeleton)):
            raise RuntimeError(f"SDK rejected skeleton for hand {hand}")


def palm_local_points(pose, np):
    """把 SDK 世界节点变换到手掌局部坐标，供 MuJoCo 固定视角显示。"""
    # SDK/Unity local +Z follows the fingers. MuJoCo uses +Z as up here.
    # TipSync negates coordinates before its robot retarget transform; this
    # direct skeleton viewer has no such later transform.
    if pose.valid_mask != ALL_NODES:
        return None
    points = np.array([(p.x, p.y, p.z) for p in pose.world_position], dtype=np.float64)
    palm = np.array(pose.world_matrix[0], dtype=np.float64).reshape(4, 4).T
    if not np.isfinite(points).all() or not np.isfinite(palm).all():
        return None
    try:
        local = np.linalg.solve(palm[:3, :3], (points - palm[:3, 3]).T).T
    except np.linalg.LinAlgError:
        return None
    if not np.isfinite(local).all():
        return None
    local[0] = 0
    return local


def draw(viewer, latest, parents, mujoco, np):
    """用球体表示关节、胶囊表示骨段；断流/未跟踪时将手显示成灰色。"""
    with viewer.lock():
        scene = viewer.user_scn
        scene.ngeom = 0
        for hand, (points, tracked_mask) in latest.items():
            offset = np.array((-.14 if hand == 0 else .14, 0., 0.))
            color = np.array((.22, .55, 1., 1.) if hand == 0 else (1., .45, .22, 1.), dtype=np.float32)
            if tracked_mask != ALL_NODES:
                color = np.array((.42, .42, .42, .65), dtype=np.float32)
            points = points + offset
            for index, point in enumerate(points):
                if scene.ngeom >= scene.maxgeom:
                    return
                mujoco.mjv_initGeom(scene.geoms[scene.ngeom], mujoco.mjtGeom.mjGEOM_SPHERE,
                                   np.array((.008 if index == 0 else .005, 0., 0.)),
                                   point, np.eye(3).ravel(), color)
                scene.ngeom += 1
                parent = parents[hand][index]
                if parent < 0 or scene.ngeom >= scene.maxgeom:
                    continue
                mujoco.mjv_initGeom(scene.geoms[scene.ngeom], mujoco.mjtGeom.mjGEOM_CAPSULE,
                                   np.zeros(3), np.zeros(3), np.zeros(9), color)
                mujoco.mjv_connector(scene.geoms[scene.ngeom], mujoco.mjtGeom.mjGEOM_CAPSULE,
                                    .003, points[parent], point)
                scene.ngeom += 1


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    connection_args(parser)
    parser.add_argument("--hand", choices=("left", "right", "both"), default="both")
    parser.add_argument("--skeleton", type=Path, help="optional skeleton JSON instead of the packaged model")
    args = parser.parse_args()
    check_options(parser, args)
    if args.skeleton and (args.profile or args.profile_dir):
        parser.error("select a skeleton JSON or calibrated profiles")
    hands = {"left": (0,), "right": (1,), "both": (0, 1)}[args.hand]
    with open_session(args) as (session, _):
        if not (args.profile or args.profile_dir):
            load_model(session, args.skeleton or Path(__file__).with_name("xgf_skeleton.json"), hands)
        parents = {}
        latest = {}
        for hand in hands:
            skeleton = session.skeleton(hand)
            if skeleton:
                parents[hand] = list(skeleton.parent)
        if args.check:
            if len(parents) != len(hands):
                raise RuntimeError("SDK did not return all selected skeleton definitions")
            print(f"Offline check: SDK {session.revision()}, {len(parents)} x {NODES} nodes")
            return 0
        import mujoco
        import mujoco.viewer
        import numpy as np

        session.connect()
        model = mujoco.MjModel.from_xml_string('<mujoco><worldbody><light pos="0 0 1"/></worldbody></mujoco>')
        data = mujoco.MjData(model)
        with mujoco.viewer.launch_passive(model, data, show_left_ui=False, show_right_ui=False) as viewer:
            viewer.cam.distance = 0.65
            viewer.cam.lookat[:] = (0., 0., 0.08)
            viewer.cam.azimuth = 95
            viewer.cam.elevation = -15
            while viewer.is_running():
                status = session.tick(args.r)
                for hand in hands:
                    pose = session.pose(hand)
                    if pose is None:
                        latest.pop(hand, None)
                        continue
                    points = palm_local_points(pose, np)
                    skeleton = session.skeleton(hand)
                    if points is None or skeleton is None:
                        latest.pop(hand, None)
                        continue
                    parents[hand] = list(skeleton.parent)
                    tracked = pose.tracked_mask if status.fresh_hand_mask & (1 << hand) else 0
                    latest[hand] = points, tracked
                draw(viewer, latest, parents, mujoco, np)
                viewer.sync()
                time.sleep(0.016)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, RuntimeError, ImportError) as error:
        sys.exit(str(error))

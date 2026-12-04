"""
RAVEN 仿生鸟起飞动力学建模与力矩换算主入口 (Main Simulation Entry)

功能说明:
    1. 读取 config/raven_params.yaml 中的物理参数与 2.5 m/s 起飞目标。
    2. 调用 Step 5 (切空间 -> 余切空间同构逆动力学) 换算所需电机力矩序列。
    3. 调用仿真后端 (纯数学引擎或后期 MuJoCo 引擎) 进行闭环验证，检查离地瞬间速度。

运行方式 (macOS 终端):
    python3 main.py --backend math     # 前期：纯数学正动力学闭环验证
    python3 main.py --backend mujoco   # 后期：接入 MuJoCo 物理引擎验证
"""
import argparse
from pathlib import Path
import yaml
import numpy as np

from src.step5_takeoff_torque_solver import solve_takeoff_torques
from src.simulation.math_sim_backend import MathSimBackend
from src.simulation.mujoco_sim_backend import MujocoSimBackend


def load_config(config_path: str = "config/raven_params.yaml") -> dict:
    """加载单一物理参数数据源 (Load Physical Parameters)"""
    path = Path(config_path)
    if not path.exists():
        raise FileNotFoundError(f"未找到配置文件: {path.resolve()}")
    with open(path, "r", encoding="utf-8") as f:
        return yaml.safe_load(f)


def main():
    parser = argparse.ArgumentParser(description="RAVEN 2.5 m/s 起飞动力学建模与力矩仿真")
    parser.add_argument(
        "--backend",
        choices=["math", "mujoco"],
        default="math",
        help="选择仿真验证后端: math (纯数学积分器) 或 mujoco (物理引擎)",
    )
    parser.add_argument(
        "--config",
        type=str,
        default="config/raven_params.yaml",
        help="物理参数配置文件路径",
    )
    args = parser.parse_args()

    # 1. 加载参数配置
    params = load_config(args.config)
    target_vz = params["target"]["takeoff_velocity_z"]
    max_rated_torque = params["actuators"]["max_motor_torque"]

    print("=" * 55)
    print("🚀 RAVEN 仿生鸟起飞动力学建模与电机力矩换算")
    print("=" * 55)
    print(f"目标起飞垂直速度 (Target Takeoff Vz) : {target_vz:.2f} m/s")
    print(f"有效蹬地伸展行程 (Stance Stroke)     : {params['target']['stance_stroke_z']:.3f} m")

    # 2. 逆动力学同构求解所需电机力矩 (切空间 -> 余切空间)
    result = solve_takeoff_torques(params)
    peak_torques = result["peak_motor_torques"]
    joint_names = ["髋关节 (Hip)", "膝关节 (Knee)", "踝关节 (Ankle)"]

    print("\n--- [逆动力学换算结果：所需电机峰值力矩] ---")
    for name, torque in zip(joint_names, peak_torques):
        status = "✅ 在额定范围内" if torque <= max_rated_torque else "⚠️ 超出额定参考值"
        print(f"  {name:<16}: {torque:.4f} N·m  ({status}, 参考上限 {max_rated_torque} N·m)")

    # 3. 初始化仿真后端进行闭环验证 (余切空间 -> 切空间正动力学)
    print(f"\n--- [闭环仿真验证 | 后端引擎: {args.backend.upper()}] ---")
    sim = MathSimBackend(params) if args.backend == "math" else MujocoSimBackend(params)

    # 初始下蹲预备姿态 q0 = [x_b, z_b, theta_b, theta_1, theta_2, theta_3]
    q0 = np.array([0.0, 0.20, 0.0, -0.50, 1.00, -0.50], dtype=float)
    q_dot0 = np.zeros(6, dtype=float)
    sim.reset(q0=q0, q_dot0=q_dot0)

    takeoff_achieved = False
    for tau_motor in result["motor_torques"]:
        state = sim.step(tau_motor)
        if not state["foot_contact"]:
            vz_actual = state["q_dot"][1]
            error = abs(vz_actual - target_vz)
            print(f"  离地瞬间时间 (Takeoff Time)     : {state['time']:.4f} s")
            print(f"  实际离地垂直速度 (Actual Vz)    : {vz_actual:.4f} m/s")
            print(f"  与目标速度误差 (Velocity Error) : {error:.4f} m/s")
            takeoff_achieved = True
            break

    if not takeoff_achieved:
        final_state = sim.get_state()
        print("  ⚠️ 警告：力矩序列执行完毕仍未检测到离地，请检查 Milestone 4/5 动力学参数与轨迹规划。")
        print(f"  结束时刻垂直速度: {final_state['q_dot'][1]:.4f} m/s")

    print("=" * 55)


if __name__ == "__main__":
    main()

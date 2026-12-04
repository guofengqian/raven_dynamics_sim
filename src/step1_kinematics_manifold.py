"""
Step 1: 运动学建模 - 位置层 (位形流形 Configuration Manifold M)
职责：根据广义坐标 q 计算刚体位姿变换，并提取系统控制状态（质心位置、足端位置）。
"""
import numpy as np


def rotation_matrix_2d(theta: float) -> np.ndarray:
    """计算平面旋转矩阵 R in SO(2)"""
    c, s = np.cos(theta), np.sin(theta)
    return np.array([[c, -s], [s, c]], dtype=float)


def forward_kinematics(q: np.ndarray, params: dict) -> dict:
    """
    正运动学 (Forward Kinematics)：将流形上的广义坐标 q 映射为任务空间控制状态。
    参数:
        q: shape (6,) -> [x_b, y_b, theta_b, theta_1, theta_2, theta_3]
        params: 从 raven_params.yaml 加载的参数字典
    返回:
        control_state: 包含质心位置 'com_pos' (2,) 与足端位置 'foot_pos' (2,) 的字典
    """
    x_b, y_b, theta_b, th1, th2, th3 = q
    l1 = params["links"]["thigh_length"]
    l2 = params["links"]["shank_length"]
    l3 = params["links"]["foot_length"]

    a1 = theta_b + th1
    a2 = a1 + th2
    a3 = a2 + th3

    p_hip = np.array([x_b, y_b])
    p_knee = p_hip + np.array([l1 * np.sin(a1), -l1 * np.cos(a1)])
    p_ankle = p_knee + np.array([l2 * np.sin(a2), -l2 * np.cos(a2)])
    p_foot = p_ankle + np.array([l3 * np.sin(a3), -l3 * np.cos(a3)])

    # TODO (Milestone 1): 补充各连杆质心加权计算系统总质心 com_pos
    com_pos = p_hip.copy()

    return {
        "hip_pos": p_hip,
        "knee_pos": p_knee,
        "ankle_pos": p_ankle,
        "foot_pos": p_foot,
        "com_pos": com_pos,
    }

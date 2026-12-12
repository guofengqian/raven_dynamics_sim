# 03. MuJoCo 仿真接口规范 (MuJoCo Interface Spec)

## 设计原则
为保证前期纯数学仿真与后期 MuJoCo 物理引擎无缝切换，所有仿真后端必须继承 `src/simulation/base_sim_interface.py` 并遵循以下数据契约：

1. **状态字典 (`state: dict`)**：
   - `"q"`: `np.ndarray`, shape `(6,)`, 广义坐标 ($\text{m}, \text{rad}$)
   - `"q_dot"`: `np.ndarray`, shape `(6,)`, 广义速度 ($\text{m/s}, \text{rad/s}$)
   - `"time"`: `float`, 当前仿真时间 ($\text{s}$)
   - `"foot_contact"`: `bool`, 足端是否触地（用于判断离地起飞瞬间）
2. **控制输入 (`tau_motor: np.ndarray`)**：
   - shape `(3,)`, 三个驱动关节的电机输出力矩 ($\text{N}\cdot\text{m}$)，后端内部统一乘以减速比 $N$。
3. **MJCF 模型同步**：
   - 后期创建 `models/mujoco/raven.xml` 时，连杆质量、质心偏移与惯量必须与 `config/raven_params.yaml` 保持 100% 一致。

# 01. 运动学建模规范 (Kinematics Modeling)

## 1. 广义坐标定义 (Generalized Coordinates, $q \in \mathbb{R}^6$)
系统采用 6 个广义坐标描述平面/空间跳跃起飞姿态：
- $q = [x_b, y_b, \theta_b, \theta_1, \theta_2, \theta_3]^T$
  - $x_b, y_b$：机身质心 (Body Frame 原点) 在世界坐标系 (World Frame) 下的水平与垂直位置 ($\text{m}$)。
  - $\theta_b$：机身俯仰角 (Pitch Angle, $\text{rad}$)。
  - $\theta_1, \theta_2, \theta_3$：腿部/翼部驱动关节相对角度 ($\text{rad}$)。

## 2. 流形 $M$ 与控制状态提取 (`step1`)
- **基本目的**：运动学建模的核心目的之一是**提取系统的控制状态 (Control State)**（如质心高度 $y_{com}$、足端相对质心位置 $p_{foot}$）。
- **坐标变换**：定义从体坐标系 (Body Frame $\{B\}$) 到世界坐标系 (World Frame $\{W\}$) 的齐次变换矩阵 $T^W_B(q) \in SE(3)$。

## 3. 切空间 $T_q M$ 与约束 (`step2`)
- **速度映射**：任务空间速度（切向量）由解析雅可比矩阵映射：
  $$v = \dot{x} = J(q)\dot{q}$$
- **蹬地约束 (Stance Constraint)**：在起跳蹬地阶段，足端与地面接触且无滑动，速度必须满足约束方程：
  $$J_{foot}(q)\dot{q} = 0$$

# 项目分步学习与验收里程碑 (Learning & Acceptance Milestones)

> **核心原则**：
> 1. **先懂推导，再写代码**：每个阶段先读懂对应的详尽推导文档，再由你亲手编写 `src/` 代码（AI 只辅助引导、审阅与测试，不代写核心算法）。
> 2. **严格过关制**：当前阶段的知识检查与 `pytest` 测试全部通过后，再进入下一阶段。

---

## Stage 0：前置数学与物理工具箱（零基础打底）
- [x] **学习目录**：`docs/stage0_prerequisites/README.md`（按 `01 → 07` 单向顺序完成）
  - `01_二维旋转矩阵.md`、`02_多变量链式法则与雅可比矩阵.md`、`03_虚功原理与前推拉回对偶.md`
  - `04_转动惯量可视化指南.md`、`05_欧拉拉格朗日方程与质量矩阵图解.md`、`06_旋转参考系三大假想力可视化指南.md`
  - `07_Stage0过关自测题.md`
- **知识掌握目标**：
  - [x] 能从几何三角形推出二维旋转矩阵 \(R(\theta) \in SO(2)\) 及其正交性 \(R^T R = I\)。
  - [x] 能用多变量链式法则，手算一个 2 维向量函数对 2 个变量的雅可比矩阵 \(J\)。
  - [x] 理解“功率守恒 / 虚功原理”为什么直接导出 \(\tau = J^T F\)。
  - [x] 理解拉格朗日方程 \(\frac{d}{dt}\left(\frac{\partial L}{\partial \dot{q}}\right) - \frac{\partial L}{\partial q} = \tau\) 中每一项的物理含义。
- **编码任务**：无（完成文档末尾的 4 道手推自测题即可过关）。

---

## Stage 1：位形流形与位置层正运动学 (`step1`)
- [ ] **详尽推导文档**：`docs/stage1_kinematics/01_运动学建模规范.md`
- [ ] **你亲手实现的文件**：`src/step1_kinematics_manifold.py`
- [ ] **验收测试文件**：`tests/test_step1_kinematics_pos.py`
- **知识掌握目标**：
  - [ ] 明确 6 维广义坐标 \(q = [x_b, y_b, \theta_b, \theta_1, \theta_2, \theta_3]^T\) 的正方向约定与物理单位。
  - [ ] 能自己手推机身、大腿 / 胫跗骨段、小腿 / 跗跖骨 + 后爪组合体、前爪 / 前趾段 4 个刚体的关节点与各自质心的世界坐标表达式。
  - [ ] 能手推整个多刚体系统的总质心加权公式 \(p_{\text{com}}(q)\)。
- **编码与测试验收标准**：
  1. 从 `config/raven_params.yaml` 动态加载参数，无任何硬编码常数。
  2. 旋转矩阵满足正交性 \(\lVert R^T R - I \rVert_F < 10^{-12}\) 且 \(\det(R) = 1\)。
  3. 给定零位姿态 \(q = 0\)，提取的系统总质心位置与足端位置误差 \(< 10^{-12}\text{ m}\)。

---

## Stage 2：切空间、解析雅可比与蹬地约束 (`step2`)
- [ ] **详尽推导文档**：`docs/02_kinematics_velocity.md`
- [ ] **你亲手实现的文件**：`src/step2_kinematics_tangent.py`
- [ ] **验收测试文件**：`tests/test_step2_kinematics_vel.py`
- **知识掌握目标**：
  - [ ] 能对 Stage 1 的足端位置 \(p_{\text{foot}}(q)\) 和质心位置 \(p_{\text{com}}(q)\) 逐项求偏导，手推出解析雅可比矩阵 \(J(q)\)。
  - [ ] 理解为什么中心差分 \(\frac{f(q+\varepsilon e_i)-f(q-\varepsilon e_i)}{2\varepsilon}\) 可以用来检验解析求导有没有写错。
  - [ ] 理解起跳蹬地阶段“脚不打滑”等价于速度约束 \(J_{\text{foot}}(q)\dot{q} = 0\)。
- **编码与测试验收标准**：
  1. 解析雅可比矩阵 \(J(q)\) 与数值中心差分雅可比矩阵误差 \(< 10^{-7}\)。
  2. 满足蹬地约束的速度向量 \(\dot{q}\) 代入后，足端世界速度 \(\lVert J_{\text{foot}}\dot{q} \rVert_2 < 10^{-12}\text{ m/s}\)。

---

## Stage 3：余切空间、虚功原理与减速传动 (`step3`)
- [ ] **详尽推导文档**：`docs/03_dynamics_force.md`
- [ ] **你亲手实现的文件**：`src/step3_dynamics_cotangent.py`
- [ ] **验收测试文件**：`tests/test_step3_dynamics_force.py`
- **知识掌握目标**：
  - [ ] 理解为什么末端外力 \(F\) 映射到关节广义力必须用雅可比的**转置** \(\tau_{\text{ext}} = J^T(q) F\)。
  - [ ] 理解减速比 \(N\) 和传动效率 \(\eta\) 如何把电机力矩 \(\tau_{\text{motor}}\) 转换为关节力矩 \(\tau_{\text{joint}}\)。
- **编码与测试验收标准**：
  1. 虚功原理验证：随机生成 \(\dot{q}\) 与末端力 \(F\)，满足 \(\lvert \tau^T \dot{q} - F^T (J\dot{q}) \rvert < 10^{-12}\)。
  2. 减速比放大与传动效率正反向换算准确无误。

---

## Stage 4：拉格朗日动力学与空间同构 (`step4`)
- [ ] **详尽推导文档**：`docs/04_dynamics_isomorphism.md`
- [ ] **你亲手实现的文件**：`src/step4_dynamics_isomorphism.py`
- [ ] **验收测试文件**：`tests/test_step4_isomorphism.py`
- **知识掌握目标**：
  - [ ] 能写出机身、大腿 / 胫跗骨段、小腿 / 跗跖骨 + 后爪组合体、前爪 / 前趾段 4 个刚体的平动动能、转动动能与重力势能表达式。
  - [ ] 理解质量矩阵 \(M(q)\)、科氏力/离心力矩阵 \(C(q, \dot{q})\)、重力向量 \(G(q)\) 的逐项来源。
  - [ ] 理解逆动力学（\(\flat\)：给定 \(\ddot{q}\) 求 \(\tau\)）与正动力学（\(\sharp\)：给定 \(\tau\) 求 \(\ddot{q}\)）为何互为逆映射。
- **编码与测试验收标准**：
  1. 质量矩阵 \(M(q)\) 严格对称正定（\(M = M^T\) 且所有特征值 \(> 0\)）。
  2. 同构互逆测试：给定任意 \(\ddot{q}\)，先经逆动力学（\(\flat\)）求 \(\tau\)，再代入正动力学（\(\sharp\)）求 \(\ddot{q}_{\text{rec}}\)，误差 \(\lVert \ddot{q} - \ddot{q}_{\text{rec}} \rVert_2 < 10^{-10}\)。

---

## Stage 5：\(2.5\text{ m/s}\) 起飞轨迹规划与力矩换算 (`step5`)
- [ ] **详尽推导文档**：`docs/05_takeoff_trajectory_and_torque.md`
- [ ] **你亲手实现的文件**：`src/step5_takeoff_torque_solver.py`
- [ ] **验收测试文件**：`tests/test_step5_takeoff_target.py`
- **知识掌握目标**：
  - [ ] 能根据目标起飞速度 \(v_{y,\text{target}} = 2.5\text{ m/s}\) 与有效蹬地行程 \(\Delta y = 0.15\text{ m}\) 推导出平滑轨迹 \((q(t), \dot{q}(t), \ddot{q}(t))\)。
  - [ ] 理解如何结合逆动力学与减速比换算出 3 个关节电机的峰值与连续力矩需求曲线 \(\tau_{\text{motor}}(t)\)。
- **编码与测试验收标准**：
  1. 将换算得到的电机力矩曲线 \(\tau_{\text{motor}}(t)\) 输入纯数学正动力学仿真器。
  2. 足端离地瞬间（地面反作用力归零时刻），系统质心垂直速度满足 \(\lvert v_{y,\text{takeoff}} - 2.5 \rvert < 0.02\text{ m/s}\)。

---

## Stage 6：纯数学仿真闭环与 MuJoCo 仿真接口对齐 (`step6`)
- [ ] **详尽推导文档**：`docs/06_simulation_and_mujoco.md`
- [ ] **你亲手实现的文件**：`src/simulation/`
- [ ] **验收测试文件**：`tests/test_step6_mujoco_sync.py`
- **知识掌握目标**：
  - [ ] 理解显式欧拉法与四阶龙格-库塔法 (RK4) 对二阶常微分方程的离散积分原理。
  - [ ] 理解 MJCF (`models/mujoco/raven.xml`) 如何与 `config/raven_params.yaml` 保持物理参数 100% 一致。
- **编码与测试验收标准**：
  1. 相同初始状态与力矩输入下，MuJoCo 后端与纯数学后端的起飞速度偏差在预期物理阻尼误差范围内。

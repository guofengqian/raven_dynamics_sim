# 02. 动力学建模与同构规范 (Dynamics & Isomorphism)

## 1. 余切空间 $T^*_q M$ 与对偶映射 (`step3`)
- **虚功原理 (Virtual Work Principle)**：切空间速度 $\dot{q}$ 与余切空间广义力 $\tau$ 满足对偶配对：
  $$\langle \tau, \dot{q} \rangle = \tau^T \dot{q} = F^T v = F^T J(q)\dot{q} \implies \tau_{ext} = J^T(q) F$$
- **传动减速比方程 (Gear Ratio)**：考虑电机转子惯量与减速比 $N$：
  $$\tau_{joint} = N \cdot \eta \cdot \tau_{motor}$$

## 2. 切空间到余切空间的同构 (`step4`)
广义质量矩阵 $M(q)$ 在流形 $M$ 上定义了**黎曼度量 (Riemannian Metric)**，建立了切空间与余切空间之间的自然同构（Musical Isomorphism）：
- **降指标同构 ($\flat$: 切空间 $\rightarrow$ 余切空间 / 逆动力学)**：已知期望运动轨迹 $(q, \dot{q}, \ddot{q})$，直接换算所需广义力：
  $$\tau = M(q)\ddot{q} + C(q, \dot{q})\dot{q} + G(q) - J_{foot}^T(q)\lambda$$
- **升指标同构 ($\sharp$: 余切空间 $\rightarrow$ 切空间 / 正动力学)**：已知输入力矩 $\tau$，求解系统加速度用于仿真：
  $$\ddot{q} = M(q)^{-1} \left( \tau + J_{foot}^T(q)\lambda - C(q, \dot{q})\dot{q} - G(q) \right)$$

## 3. $2.5\text{ m/s}$ 起飞力矩换算 (`step5`)
给定起飞垂直目标速度 $v_{y,target} = 2.5\text{ m/s}$ 与有效蹬地行程 $\Delta y$，生成平滑加速度曲线 $\ddot{q}(t)$，通过降指标同构 $\flat$ 求得全过程关节力矩 $\tau_{joint}(t)$，除以减速比 $N$ 即得电机所需力矩。

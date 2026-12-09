# Stage 0 专题 B：转动惯量、离心力与科氏力可视化指南

> **专题定位**：本文是 [Stage 0 主干文档](./00_Stage0_前置数学与物理工具箱.md) 的配套图解专题，专门攻克机器人动力学方程 \(M(q)\ddot{q} + C(q, \dot{q})\dot{q} + G(q) = \tau\) 中最容易“只见公式、不见画面”的三个核心概念——**转动惯量 (Moment of Inertia)**、**离心力项 (Centrifugal Force)** 与 **科氏力项 (Coriolis Force)**。  
> **配套阅读**：[← 返回 Stage 0 主干](./00_Stage0_前置数学与物理工具箱.md) ｜ [← 专题 A：拉格朗日推导与质量矩阵 \(M(q)\)](./00_Stage0_专题A_欧拉拉格朗日方程推导与质量矩阵图解.md)

---

## 1. 为什么刚体的质元相对于转轴的离散程度越高，便越难被加速或减速？

**答案**：转动惯量变大。

> **简化证明**：**力矩 = 转动惯量 × 角加速度**（\(\tau = I\alpha\)）。**质元相对于转轴的离散程度越高 → 转动惯量** \(I = \sum m_i r_i^2\) **越大 → 同力矩下角加速度** \(\alpha\) **越小**。

![质元相对转轴越离散则惯量越大：同力矩下加减速对比](./assets/00b_01_moment_of_inertia_visual.svg)

---

## 2. 为什么转轴离刚体质心越远，便越难被加减速？

**答案**：转动惯量变大。

> **简化证明**：**力矩 = 转动惯量 × 角加速度**（\(\tau = I\alpha\)）。**转轴离刚体质心越远 → 转动惯量** \(I_O = I_c + md^2\) **越大 → 同力矩下角加速度** \(\alpha\) **越小**。

![转轴离质心越远则惯量越大：纯力矩推导平行轴定理与 RAVEN 大腿实测算例](./assets/00b_01b_parallel_axis_theorem.svg)

---

## 3. 为什么在（非惯性）旋转参考系中的物体依然可以使用牛顿第二定律？

**答案**：引入了离心力这个假想力（若物体还在旋转参考系内移动，还需同时引入第 4 节的科氏力）。

> **简化证明**：将地面惯性系下的径向动力学方程 \(m\ddot{r} - m r\dot{\theta}^2 = F_r\) 移项，即得旋转系牛顿第二定律 \(F_r + \underbrace{m r\dot{\theta}^2}_{\text{假想离心力}} = m\ddot{r}\)。因为 \((\pm\dot{\theta})^2 \ge 0\)，无论顺逆转，离心力永远只往外甩。

![离心力的物理来源：惯性系向心力与旋转参考系假想力](./assets/00b_02a_centrifugal_visual.svg)

**详细推导**（2-DoF 平面旋转伸缩杆模型 \(q = \begin{bmatrix} r \\ \theta \end{bmatrix}\)，可视为 RAVEN“髋关节摆动 + 膝关节伸长”抽象版）：

1. **向心加速度推导（相似三角形法，为什么地面惯性系会冒出** \(-r\dot{\theta}^2\)**？）**：

![用相似三角形法推导向心加速度](./assets/00b_02a2_centripetal_similar_triangles.svg)

   - 滑块随杆做圆周运动，在 \(t\) 与 \(t+\Delta t\) 时刻位于 \(A\)、\(B\) 两点，构成等腰**位置三角形** \(\triangle OAB\)（腰长 \(r\)，顶角 \(\Delta\theta\)，底边弦长 \(\Delta s\)）；
   - 将两时刻的切向速度 \(\boldsymbol{v}_1\)、\(\boldsymbol{v}_2\)（大小均为 \(v = r\dot{\theta}\)）平移到同一起点 \(P\)，构成等腰**速度三角形** \(\triangle PQR\)。因为 \(\boldsymbol{v}_1 \perp \boldsymbol{r}_1\) 且 \(\boldsymbol{v}_2 \perp \boldsymbol{r}_2\)，两速度夹角严格等于 \(\Delta\theta\)，故 \(\triangle OAB \sim \triangle PQR\)；
   - 由相似比 \(\frac{\lvert\Delta\boldsymbol{v}\rvert}{v} = \frac{\Delta s}{r}\)，当 \(\Delta t \to 0\) 时弦长趋近弧长 \(\Delta s \approx v\Delta t\)，且 \(\Delta\boldsymbol{v}\) 指向圆心（沿径向向外为正故带负号），代回 \(v = r\dot{\theta}\) 即得**向心加速度**：

$$
a_n = -\lim_{\Delta t \to 0}\frac{\lvert\Delta\boldsymbol{v}\rvert}{\Delta t} = -\lim_{\Delta t \to 0}\frac{v}{r}\cdot\frac{\Delta s}{\Delta t} = -\frac{v^2}{r} = -r\dot{\theta}^2
$$

当滑块同时沿杆有径向相对加速度 \(\ddot{r}\) 时，地面惯性系下的径向总加速度为 \(a_r = \ddot{r} + a_n = \ddot{r} - r\dot{\theta}^2\)；代入牛顿第二定律 \(F_r = m a_r\) 并移项，直接得到旋转系方程 \(F_r + m r\dot{\theta}^2 = m\ddot{r}\)。

2. **欧拉-拉格朗日视角验证**：
   水平面内径向速度 \(\dot{r}\) 与切向线速度 \(r\dot{\theta}\) 正交，总动能为 \(T(q, \dot{q}) = \frac{1}{2} m \dot{r}^2 + \frac{1}{2} m r^2 \dot{\theta}^2\)。对径向坐标 \(r\) 套用欧拉-拉格朗日方程，得出完全一致的结果：

$$
\frac{d}{dt}\left(\frac{\partial T}{\partial \dot{r}}\right) - \frac{\partial T}{\partial r} = m\ddot{r} - \underbrace{m r \dot{\theta}^2}_{\text{离心力项}} = F_r \iff F_r + m r\dot{\theta}^2 = m\ddot{r}
$$

- **物理直觉**：无论滑块相对杆静止（\(\ddot{r}=0\) 平衡）还是沿杆运动（\(\ddot{r}\neq 0\)），只要处在旋转参考系中，补上向外的假想离心力 \(+m r\dot{\theta}^2\)，就能直接适用 \(F_{\text{合}} = m\ddot{r}\)（在 RAVEN 上，大腿高速摆动时离心力矩会自动把折叠的小腿向外“甩直”）。

---

## 4. 为什么在旋转参考系中移动的物体，还必须引入科氏力？

**答案**：相对旋转参考系移动会额外产生 2 倍交叉加速度 \(2\dot{r}\dot{\theta}\)，必须引入假想科氏力（\(-2m\dot{r}\dot{\theta}\)）才能继续适用牛顿第二定律。

> **简化证明**：对旋转伸缩杆转角 \(\theta\) 求欧拉-拉格朗日方程，因 \(r\) 随时间变化触发乘积法则，自动产生交叉项 \(2m r\dot{r}\dot{\theta}\)——系数 **2** 来自“轨道提速”与“速度拐弯”两半效应叠加，边转边伸长（\(\dot{r}>0\)）拖慢旋转、收缩（\(\dot{r}<0\)）助推旋转。

![科氏力的物理来源：旋转参考系移动物体假想力与系数 2 拆解](./assets/00b_02b_coriolis_visual.svg)

**详细推导**（对照上图左、右栏）：
对转角坐标 \(\theta\) 套用欧拉-拉格朗日方程（\(\frac{\partial T}{\partial \dot{\theta}} = m r^2\dot{\theta},\; \frac{\partial T}{\partial \theta} = 0\)）：

$$
\frac{d}{dt}(m r^2 \dot{\theta}) - 0 = m r^2 \ddot{\theta} + \underbrace{2 m r \dot{r} \dot{\theta}}_{\text{科氏力矩项}} = \tau_\theta
$$

- **系数 2 的两半来源**：① **轨道提速**（半径增大 \(\dot{r}\Delta t\)，切向线速度需增 \(\Delta v_1 = \dot{r}\dot{\theta}\Delta t\)）；② **速度拐弯**（径向速度 \(\dot{r}\) 随杆转过 \(\Delta\theta = \dot{\theta}\Delta t\)，切向偏转 \(\Delta v_2 = \dot{r}\dot{\theta}\Delta t\)）。两半相加得切向总科氏加速度 \(2\dot{r}\dot{\theta}\)：在惯性系需杆提供切向推力 \(+2m\dot{r}\dot{\theta}\)，在旋转系则表现为反向假想科氏力 \(-2m\dot{r}\dot{\theta}\)。

---

## 5. 装进动力学矩阵 \(C(q, \dot{q})\dot{q}\)：为什么“只倒腾动能、不做净功”？

> **本节核心结论速览**：
>
> 1. **物理根源**：离心力与科氏力全部来源于**质量矩阵** \(M(q)\) **随姿态** \(q\) **的变化**（\(\frac{\partial M}{\partial q} \neq 0\)），统一由克里斯托费尔符号组装进矩阵 \(C(q, \dot{q})\)。
> 2. **反对称与能量守恒**：\(\dot{M}(q) - 2C(q, \dot{q})\) 永远是**反对称矩阵**，意味着离心力与科氏力**总体不做净功**，只在不同自由度间“搬运”动能——这也是 Stage 4 / Stage 6 `pytest` 验证 6-DoF 代码正负号的黄金判据。

![科氏与离心力矩阵拆解及反对称能量搬运](./assets/00b_03_coriolis_matrix_breakdown.svg)

### 5.1 论证一：把离心项与科氏项写成标准矩阵形式

把第 3、4 节推出来的两条方程合并，就能直接对应机器人学标准形式 \(M(q)\ddot{q} + C(q, \dot{q})\dot{q} = \tau\)：

$$
\underbrace{\begin{bmatrix} m & 0 \\ 0 & m r^2 \end{bmatrix}}_{M(q)}
\begin{bmatrix} \ddot{r} \\ \ddot{\theta} \end{bmatrix}
+
\underbrace{\begin{bmatrix} 0 & -m r \dot{\theta} \\ m r \dot{\theta} & m r \dot{r} \end{bmatrix}}_{C(q, \dot{q})}
\begin{bmatrix} \dot{r} \\ \dot{\theta} \end{bmatrix}
=
\begin{bmatrix} F_r \\ \tau_\theta \end{bmatrix}
$$

把 \(C(q, \dot{q})\dot{q}\) 乘开验证：

- 第 1 行：\((0)\dot{r} + (-m r \dot{\theta})\dot{\theta} = -m r \dot{\theta}^2\)（**离心力项**）；
- 第 2 行：\((m r \dot{\theta})\dot{r} + (m r \dot{r})\dot{\theta} = 2 m r \dot{r} \dot{\theta}\)（**科氏力矩项**，两半合体成 2 倍！）。

在一般的 \(n\) 自由度机器人（如 6 自由度 RAVEN）中，矩阵 \(C(q, \dot{q})\) 的第 \((i, j)\) 个元素由**克里斯托费尔符号 (Christoffel Symbols)** 统一定义：

$$
C_{ij}(q, \dot{q}) = \sum_{k=1}^{n} c_{ijk}(q)\,\dot{q}_k, \qquad
c_{ijk}(q) = \frac{1}{2}\left( \frac{\partial M_{ij}}{\partial q_k} + \frac{\partial M_{ik}}{\partial q_j} - \frac{\partial M_{jk}}{\partial q_i} \right)
$$

可见一旦质量矩阵为常数（如 1 维质块），所有偏导 \(\frac{\partial M}{\partial q}\) 全为 0，离心和科氏项就不复存在。

### 5.2 论证二：\(\dot{M}(q) - 2C(q, \dot{q})\) 反对称性与工程验算

用旋转伸缩杆的矩阵直接做减法（其中 \(\dot{M} = \begin{bmatrix} 0 & 0 \\ 0 & 2 m r \dot{r} \end{bmatrix}\)）：

$$
N(q, \dot{q}) = \dot{M} - 2C = \begin{bmatrix} 0 & 2 m r \dot{\theta} \\ -2 m r \dot{\theta} & 0 \end{bmatrix} \implies N^T = -N
$$

对任意速度向量 \(\dot{q}\)，反对称矩阵的二次型恒等于零：\(\dot{q}^T (\dot{M} - 2C)\dot{q} \equiv 0\)。

- **能量搬运机制**：当无外力与重力时（\(\tau = 0, G = 0\)），总动能变化率 \(\frac{dT}{dt} = \dot{q}^T \tau = 0\)——旋转杆被离心力甩长时，旋转动能 \(T_\theta\) 减少的量恰好等于径向伸缩动能 \(T_r\) 增加的量。
- **Stage 4 / Stage 6 工程福利**：手写 6 自由度 RAVEN 的 \(C(q, \dot{q})\) 代码极易写错正负号，只要在 `pytest` 里验证 \(\lVert (\dot{M} - 2C) + (\dot{M} - 2C)^T \rVert_F < 10^{-10}\)，就能一秒确认矩阵完全正确！

---

> **下一站**：回到 [Stage 0 主干文档](./00_Stage0_前置数学与物理工具箱.md#5-stage-0-过关自测题请动笔推导不用写代码) 完成 4 道手推自测题，即可解锁 **Stage 1：位形流形与位置层正运动学**！

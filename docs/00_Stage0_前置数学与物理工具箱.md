# Stage 0：前置数学与物理工具箱 (Math & Physics Prerequisites)

> **本篇目标**：在写第一行代码之前，把整个 RAVEN 动力学项目反复用到的 5 个核心数学/物理工具从零推一遍。读完并完成文末 4 道自测题后，后面 Stage 1 到 Stage 6 的所有推导你都能轻松跟上。

---

## 1. 二维旋转矩阵 \(R(\theta) \in SO(2)\) 的几何推导

### 1.1 问题背景

在平面内（例如 RAVEN 仿生鸟的侧面视图 \(x\text{-}y\) 平面，其中 \(x\) 水平向前、\(y\) 竖直向上），刚体不仅会平移，还会绕垂直于平面的 \(z\) 轴旋转角度 \(\theta\)。如果一个点在刚体自身坐标系（**体坐标系 (Body Frame)**）里的坐标是 \((x_b, y_b)\)，当刚体逆时针旋转角度 \(\theta\) 后，它在**世界坐标系 (World Frame)** 里的坐标 \((x_w, y_w)\) 是多少？

### 1.2 从基向量一步步推导

先看两个最简单的单位基向量：

- 体坐标系的横轴单位向量 \(\hat{e}_x = \begin{bmatrix} 1 \\ 0 \end{bmatrix}\)，逆时针旋转 \(\theta\) 后，根据直角三角形投影，它在世界坐标系下变成：

$$
\hat{e}'_x = \begin{bmatrix} \cos\theta \\ \sin\theta \end{bmatrix}
$$

- 体坐标系的纵轴单位向量 \(\hat{e}_y = \begin{bmatrix} 0 \\ 1 \end{bmatrix}\)，原本指向 \(90^\circ\)，逆时针旋转 \(\theta\) 后指向 \(90^\circ + \theta\)，在世界坐标系下变成：

$$
\hat{e}'_y = \begin{bmatrix} \cos(90^\circ + \theta) \\ \sin(90^\circ + \theta) \end{bmatrix} = \begin{bmatrix} -\sin\theta \\ \cos\theta \end{bmatrix}
$$

任意一个体坐标系下的向量 \(v_b = \begin{bmatrix} x_b \\ y_b \end{bmatrix} = x_b \hat{e}_x + y_b \hat{e}_y\)，旋转后就是这两个新基向量的线性组合：

$$
v_w = x_b \hat{e}'_x + y_b \hat{e}'_y = x_b \begin{bmatrix} \cos\theta \\ \sin\theta \end{bmatrix} + y_b \begin{bmatrix} -\sin\theta \\ \cos\theta \end{bmatrix} = \begin{bmatrix} \cos\theta & -\sin\theta \\ \sin\theta & \cos\theta \end{bmatrix} \begin{bmatrix} x_b \\ y_b \end{bmatrix}
$$

由此直接得到**二维旋转矩阵 (2D Rotation Matrix)**：

$$
R(\theta) = \begin{bmatrix} \cos\theta & -\sin\theta \\ \sin\theta & \cos\theta \end{bmatrix}
$$

### 1.3 为什么必须验证正交性与行列式？（对应 Stage 1 验收标准）

刚体旋转不能把连杆拉长、缩短，也不能把物体做镜像翻转，这在数学上等价于两个严格条件（称为**特殊正交群 (Special Orthogonal Group)** \(SO(2)\)）：

1. **正交性 (Orthogonality)** \(R^T R = I\)：

$$
R^T R = \begin{bmatrix} \cos\theta & \sin\theta \\ -\sin\theta & \cos\theta \end{bmatrix} \begin{bmatrix} \cos\theta & -\sin\theta \\ \sin\theta & \cos\theta \end{bmatrix} = \begin{bmatrix} \cos^2\theta + \sin^2\theta & -\cos\theta\sin\theta + \sin\theta\cos\theta \\ -\sin\theta\cos\theta + \cos\theta\sin\theta & \sin^2\theta + \cos^2\theta \end{bmatrix} = \begin{bmatrix} 1 & 0 \\ 0 & 1 \end{bmatrix} = I
$$

正交性保证了旋转后向量长度不变：\(\lVert R v \rVert^2 = (Rv)^T (Rv) = v^T R^T R v = v^T v = \lVert v \rVert^2\)。

2. **行列式等于 1** \(\det(R) = 1\)：

$$
\det(R) = \cos\theta \cdot \cos\theta - (-\sin\theta) \cdot \sin\theta = \cos^2\theta + \sin^2\theta = 1
$$

行列式为 \(+1\) 保证了旋转是“右手系到右手系”的纯旋转，不会出现镜像翻转（镜像矩阵的行列式是 \(-1\)）。

### 1.4 补充：从几何角度彻底看懂“行列式 (Determinant)”

很多初学者只背过二阶行列式公式 \(\det\begin{bmatrix} a & b \\ c & d \end{bmatrix} = ad - bc\)，却不知道它到底在算什么。用几何视角看，只需要记住一句话：

> **核心几何直觉**：二维矩阵 \(A\) 的行列式 \(\det(A)\)，就是它把“单位正方形”变换成一个“平行四边形”后的**有向面积**（绝对值 = 面积缩放倍数，正负号 = 有没有翻面）。

#### 第一步：看矩阵对“单位正方形”做了什么

在平面上，两个标准基向量 \(\hat{e}_x = \begin{bmatrix} 1 \\ 0 \end{bmatrix}\) 和 \(\hat{e}_y = \begin{bmatrix} 0 \\ 1 \end{bmatrix}\) 围成一个边长为 \(1\)、面积为 \(1\) 的**单位正方形**。

当一个 \(2 \times 2\) 矩阵 \(A = \begin{bmatrix} a & b \\ c & d \end{bmatrix}\) 作用在整个平面上时：

- \(\hat{e}_x\) 被变到了矩阵的第 1 列向量 \(u = \begin{bmatrix} a \\ c \end{bmatrix}\)；
- \(\hat{e}_y\) 被变到了矩阵的第 2 列向量 \(v = \begin{bmatrix} b \\ d \end{bmatrix}\)。

原本的单位正方形，就变成了一个以 \(u\) 和 \(v\) 为邻边的**平行四边形**。

#### 第二步：为什么有向面积恰好等于 \(ad - bc\)？

设向量 \(u\) 的长度为 \(r_1\)、与横轴夹角为 \(\alpha\)（所以 \(a = r_1\cos\alpha\)，\(c = r_1\sin\alpha\)）；向量 \(v\) 的长度为 \(r_2\)、与横轴夹角为 \(\beta\)（所以 \(b = r_2\cos\beta\)，\(d = r_2\sin\beta\)）。

初中几何告诉我们，平行四边形面积等于两边之积乘以夹角正弦。保留夹角方向（从 \(u\) 逆时针转到 \(v\) 为正，顺时针为负），有向面积为：

$$
\begin{aligned}
S &= r_1 r_2 \sin(\beta - \alpha) \\
  &= r_1 r_2 (\sin\beta \cos\alpha - \cos\beta \sin\alpha) \\
  &= (r_1 \cos\alpha)(r_2 \sin\beta) - (r_2 \cos\beta)(r_1 \sin\alpha) \\
  &= a d - b c = \det(A)
\end{aligned}
$$

所以 \(ad - bc\) 并不是凭空发明的代数套路，它就是变换后平行四边形的**有向面积**（推广到三维空间，就是单位立方体变换后的**有向体积**）！

#### 第三步：用 4 种几何情形一眼读懂行列式的数值

| 行列式取值 | 几何画面（单位正方形变成了什么） | 物理与工程含义 |
| :--- | :--- | :--- |
| \(\det(A) > 0\)（例如 \(2\)） | 面积放大了 \(2\) 倍，且从 \(u\) 到 \(v\) 仍是逆时针（**纸片没翻面**） | 保向的缩放/剪切/旋转变换 |
| \(\det(A) < 0\)（例如 \(-1\)） | 面积缩放 \(\lvert \det(A) \rvert\) 倍，但从 \(u\) 到 \(v\) 变成了顺时针（**纸片翻了个面 / 照镜子**） | 包含镜像翻转（如 \(\begin{bmatrix} 1 & 0 \\ 0 & -1 \end{bmatrix}\) 把 \(y\) 轴上下翻折） |
| \(\det(A) = 0\) | 平行四边形面积被压扁成 \(0\)（两条边重合或缩成一点） | 空间降维、信息永久丢失，因此**矩阵不可逆**（无法还原） |
| \(\det(R) = +1\) 且 \(R^T R = I\) | 单位正方形既没被拉长压扁（面积 = \(1\)、边长不变、夹角仍 \(90^\circ\)），也没被翻面（符号为 \(+\)） | **纯刚体旋转**（RAVEN 的连杆在物理世界里只能这样动，不能穿模镜像） |

---

## 2. 多变量链式法则与雅可比矩阵 (Jacobian Matrix)

### 2.1 从位置求导到速度

假设机器人的某个末端位置 \(p = \begin{bmatrix} x \\ y \end{bmatrix}\) 由 \(n\) 个广义坐标 \(q = [q_1, q_2, \dots, q_n]^T\) 决定，即 \(x = x(q_1, \dots, q_n)\)，\(y = y(q_1, \dots, q_n)\)。

当所有广义坐标随时间 \(t\) 变化时，由多元微积分的**链式法则 (Chain Rule)**，末端速度的每个分量等于“对每个坐标的偏导数”乘以“该坐标的变化率”再求和：

$$
\begin{aligned}
\dot{x} &= \frac{\partial x}{\partial q_1}\dot{q}_1 + \frac{\partial x}{\partial q_2}\dot{q}_2 + \dots + \frac{\partial x}{\partial q_n}\dot{q}_n \\
\dot{y} &= \frac{\partial y}{\partial q_1}\dot{q}_1 + \frac{\partial y}{\partial q_2}\dot{q}_2 + \dots + \frac{\partial y}{\partial q_n}\dot{q}_n
\end{aligned}
$$

把上面两行写成矩阵乘法，就得到了机器人学最核心的**速度映射公式**：

$$
\dot{p} = \begin{bmatrix} \dot{x} \\ \dot{y} \end{bmatrix} = \underbrace{\begin{bmatrix} \frac{\partial x}{\partial q_1} & \frac{\partial x}{\partial q_2} & \cdots & \frac{\partial x}{\partial q_n} \\ \frac{\partial y}{\partial q_1} & \frac{\partial y}{\partial q_2} & \cdots & \frac{\partial y}{\partial q_n} \end{bmatrix}}_{J(q) \in \mathbb{R}^{2 \times n}} \begin{bmatrix} \dot{q}_1 \\ \dot{q}_2 \\ \vdots \\ \dot{q}_n \end{bmatrix} = J(q)\dot{q}
$$

这个由所有一阶偏导数组成的矩阵 \(J(q)\)，就叫**雅可比矩阵 (Jacobian Matrix)**。

- **行数** = 任务空间输出维度（例如平面坐标 \((x, y)\) 就是 2 行）。
- **列数** = 广义坐标维度（本项目 \(q \in \mathbb{R}^6\)，所以是 6 列）。

### 2.2 小例子手推：一根单连杆

假设一根长度为 \(l\) 的腿，上端固定在原点，与竖直向下方向夹角为 \(\theta\)，下端足端位置为：

$$
p(\theta) = \begin{bmatrix} x(\theta) \\ y(\theta) \end{bmatrix} = \begin{bmatrix} l \sin\theta \\ -l \cos\theta \end{bmatrix}
$$

对 \(\theta\) 求偏导（记住 \((\sin\theta)' = \cos\theta\)，\((\cos\theta)' = -\sin\theta\)）：

$$
J(\theta) = \begin{bmatrix} \frac{\partial x}{\partial \theta} \\ \frac{\partial y}{\partial \theta} \end{bmatrix} = \begin{bmatrix} l \cos\theta \\ l \sin\theta \end{bmatrix}
$$

所以足端速度就是 \(\dot{p} = J(\theta)\dot{\theta} = \begin{bmatrix} l \cos\theta \\ l \sin\theta \end{bmatrix} \dot{\theta}\)。

### 2.3 如何用“中心差分”检查你手推的雅可比有没有算错？（对应 Stage 2 验收标准）

手推 6 维偏导数很容易漏掉负号。为了验证，我们在计算机里用**数值中心差分 (Central Finite Difference)** 近似第 \(i\) 列偏导数。

对函数 \(f(q)\) 在 \(q + \varepsilon e_i\) 和 \(q - \varepsilon e_i\) 处分别做泰勒展开（\(e_i\) 是第 \(i\) 个分量为 1、其余为 0 的单位向量，\(\varepsilon\) 是极小步长，例如 \(10^{-6}\)）：

$$
\begin{aligned}
f(q + \varepsilon e_i) &= f(q) + \varepsilon \frac{\partial f}{\partial q_i} + \frac{\varepsilon^2}{2}\frac{\partial^2 f}{\partial q_i^2} + \frac{\varepsilon^3}{6}\frac{\partial^3 f}{\partial q_i^3} + \cdots \\
f(q - \varepsilon e_i) &= f(q) - \varepsilon \frac{\partial f}{\partial q_i} + \frac{\varepsilon^2}{2}\frac{\partial^2 f}{\partial q_i^2} - \frac{\varepsilon^3}{6}\frac{\partial^3 f}{\partial q_i^3} + \cdots
\end{aligned}
$$

两式相减，**二阶误差项** \(\frac{\varepsilon^2}{2}\frac{\partial^2 f}{\partial q_i^2}\) **刚好完全抵消**，再除以 \(2\varepsilon\)：

$$
\frac{f(q + \varepsilon e_i) - f(q - \varepsilon e_i)}{2\varepsilon} = \frac{\partial f}{\partial q_i} + O(\varepsilon^2)
$$

当 \(\varepsilon = 10^{-6}\) 时，截断误差在 \(10^{-12}\) 量级，足以高精度检验解析雅可比是否正确！

---

## 3. 虚功原理 (Virtual Work Principle) 与为什么是转置 \(J^T\)

### 3.1 小白最容易困惑的问题

为什么速度映射是 \(v = J\dot{q}\)，而力的映射不是 \(F = J\tau\)，反而是 \(\tau = J^T F\)？

### 3.2 三行推导彻底搞懂

在物理学中，**瞬时机械功率 (Instantaneous Power)** 在任何坐标系下观察都必须相等（能量守恒）。

- 在**广义坐标空间（含机身平动与关节转动）**中，广义力 \(\tau \in \mathbb{R}^n\)（对平动坐标是力 \(\text{N}\)，对转动关节是力矩 \(\text{N}\cdot\text{m}\)）推动广义速度 \(\dot{q} \in \mathbb{R}^n\) 做功的功率是两者的内积：

$$
P_{\text{joint}} = \tau^T \dot{q}
$$

- 在**任务空间 (Task Space)** 中，末端受力 \(F \in \mathbb{R}^2\) 推动末端速度 \(v \in \mathbb{R}^2\) 做功的功率是：

$$
P_{\text{task}} = F^T v
$$

令两个功率相等，并代入上一节的速度关系 \(v = J(q)\dot{q}\)：

$$
\tau^T \dot{q} = F^T v = F^T \big(J(q)\dot{q}\big) = \big(J^T(q) F\big)^T \dot{q}
$$

因为上式对**任意**可能的虚速度 \(\dot{q}\) 都必须成立，移项得 \(\big(\tau - J^T(q)F\big)^T \dot{q} = 0\)，唯一解就是：

$$
\tau = J^T(q) F
$$

### 3.3 对照概念图理解“前推 (Pushforward)”与“拉回 (Pullback)”

结合下面的空间结构图，可以一眼看懂刚刚推导出的方向关系：

![切空间与余切空间：构型流形 Q 纤维结构与对偶映射](./assets/00_tangent_cotangent_v2.svg)

- **绿色箭头（前推 Pushforward）**：广义速度 \(\dot{q}\) 位于左上角**切空间 (Tangent Space)** \(T_q Q\)，顺着运动学方向经 \(J(q)\) **往前推**到右侧**任务空间 (Task Space)** 切空间 \(T_p W\)，得到末端速度 \(\dot{p} = J(q)\dot{q}\)。
- **紫色虚线箭头（拉回 Pullback）**：地面反力或气动力 \(F\) 位于右侧任务空间余切空间 \(T^*_p W\)，逆着运动学方向经 \(J^T(q)\) **往回拉**到中上方**余切空间 (Cotangent Space)** \(T^*_q Q\)，得到等效广义力 \(J^T(q) F\)，并和主动驱动 \(S^T \tau\)、势能梯度 \(-dV(q)\) 在同一空间里直接相加。
- **中央灰框（自然对偶配对）**：\(\langle f, \dot{q} \rangle = f^T \dot{q} = F^T J(q)\dot{q} = \langle F, \dot{p} \rangle\)，表明无论在左侧关节空间算功率，还是在右侧任务空间算功率，数值永远完全相等。

---

## 4. 拉格朗日方程 (Euler-Lagrange Equation) 的直觉与手推示例

### 4.1 为什么不用牛顿法 \(F = ma\)？

RAVEN 仿生鸟由机身、大腿 / 胫跗骨段、小腿 / 跗跖骨 + 后爪组合体、前爪 / 前趾段 4 个刚体铰接在一起。如果用牛顿第二定律对每个刚体分别列方程，每个关节处都会冒出未知的“铰链内力（约束反力）”，要写一堆联立方程再去消元，极易出错。

**拉格朗日力学 (Lagrangian Mechanics)** 的绝妙之处在于：**只用能量（标量，直接相加即可），自动消去所有理想铰链内力**。

### 4.2 标准公式

定义系统的**拉格朗日量 (Lagrangian)** 为总动能 \(T\) 减去总势能 \(V\)：

$$
L(q, \dot{q}) = T(q, \dot{q}) - V(q)
$$

对每一个广义坐标 \(q_i\)（\(i = 1, \dots, n\)），系统运动严格满足**欧拉-拉格朗日方程**：

$$
\frac{d}{dt}\left(\frac{\partial L}{\partial \dot{q}_i}\right) - \frac{\partial L}{\partial q_i} = \tau_i
$$

其中 \(\tau_i\) 是作用在第 \(i\) 个广义坐标上的非保守广义力（如电机驱动力矩、地面反作用力通过 \(J^T\) 映射过来的广义力）。

### 4.3 极简验证：1 维竖直起跳质块

假设一个质量为 \(m\) 的质块只在竖直方向 \(y\) 运动，受到向上的推力 \(F\) 和向下的重力 \(mg\)。

> **为什么这里选** \(y\) **作为广义坐标？（广义坐标的 3 条选择标准）**
> 1. **完备性 (Completeness)**：给定坐标值就能唯一确定系统内所有刚体/质点的空间位置。
> 2. **独立性 (Independence)**：坐标之间没有冗余约束，个数恰好等于系统自由度（DoF）。此处质块只在竖直方向运动（DoF = 1），选单个标量即已完备且独立。
> 3. **最简性与工程对齐**：满足前两条的选法不唯一（例如选距天花板距离 \(H - y\) 在数学上也合法），工程上优先选能让动能 \(T\)、势能 \(V\) 与外力写起来最简的变量。本项目统一约定平面右手坐标系中 \(x\) 水平向前、\(y\) 竖直向上，因此选 \(y\) 可使 \(V = mgy\)、向上推力的广义力直接为 \(+F\)，且与后续 RAVEN 的 6 维广义坐标 \(q = [x_b, y_b, \theta_b, \theta_1, \theta_2, \theta_3]^T\)（4 刚体 12 自由度减去 3 铰链 6 个约束 = 6 个独立坐标，后 3 项直接对齐 3 个关节电机）保持同一套选型逻辑。

1. 写动能与势能：

$$
T = \frac{1}{2} m \dot{y}^2, \qquad V = m g y
$$

2. 写拉格朗日量：

$$
L(y, \dot{y}) = T - V = \frac{1}{2} m \dot{y}^2 - m g y
$$

3. 分别计算两项偏导数：

$$
\frac{\partial L}{\partial \dot{y}} = m \dot{y} \implies \frac{d}{dt}\left(\frac{\partial L}{\partial \dot{y}}\right) = m \ddot{y}
$$

$$
\frac{\partial L}{\partial y} = -m g
$$

4. 代入欧拉-拉格朗日方程：

$$
m \ddot{y} - (-m g) = F \implies m \ddot{y} + m g = F
$$

它与牛顿第二定律 \(F - mg = m\ddot{y}\) 完全一致！而在 Stage 4 中，当 \(q \in \mathbb{R}^6\) 时，用完全相同的步骤，就能自动把 6 自由度系统的方程整理成机器人学标准矩阵形式：

$$
M(q)\ddot{q} + C(q, \dot{q})\dot{q} + G(q) = \tau
$$

### 4.4 展开拆解：\(M(q)\ddot{q} + C(q, \dot{q})\dot{q} + G(q) = \tau\) 每一项从哪来？

很多人第一次看到这条方程都会发懵：1 维质块明明只有 \(m\ddot{y} + mg = F\) 两项，怎么一到 6 维就多出了矩阵 \(M(q)\)、向量 \(G(q)\)，还凭空冒出一个 \(C(q, \dot{q})\dot{q}\)？

其实它完全是**把 6 维动能和势能照样代入欧拉-拉格朗日方程，用一次乘法求导法则拆出来的**。

#### 第一步：把拉格朗日方程拆开看来源
在 6 维多刚体系统中：
- 总动能是速度的二次型：\(T(q, \dot{q}) = \frac{1}{2}\dot{q}^T M(q)\dot{q}\)；
- 总势能只与位置有关：\(V = V(q)\)。

把 \(L = T - V\) 代入欧拉-拉格朗日方程 \(\frac{d}{dt}\left(\frac{\partial L}{\partial \dot{q}}\right) - \frac{\partial L}{\partial q} = \tau\)：

1. 先算第一项 \(\frac{\partial L}{\partial \dot{q}}\)（因为 \(V(q)\) 不含 \(\dot{q}\)，求偏导直接为 0）：

$$
\frac{\partial L}{\partial \dot{q}} = \frac{\partial T}{\partial \dot{q}} = M(q)\dot{q}
$$

2. 再对时间 \(t\) 求导。**关键差别就在这里**：1 维质块的质量 \(m\) 是常数，而多刚体的广义质量矩阵 \(M(q)\) 会随着姿态 \(q(t)\) 变化！因此必须用**乘积求导法则** \((u \cdot v)' = u' v + u v'\)：

$$
\frac{d}{dt}\big(M(q)\dot{q}\big) = \underbrace{M(q)\ddot{q}}_{\text{惯性加速度项}} + \underbrace{\dot{M}(q)\dot{q}}_{\text{姿态变化衍生项}}
$$

3. 再算第二项 \(-\frac{\partial L}{\partial q} = -\frac{\partial T}{\partial q} + \frac{\partial V}{\partial q}\)：
   - 动能对位置的偏导 \(-\frac{\partial T}{\partial q} = -\frac{1}{2}\dot{q}^T \frac{\partial M(q)}{\partial q}\dot{q}\)，它和上面的 \(\dot{M}(q)\dot{q}\) 一样，全都是关于速度乘积 \(\dot{q}_i \dot{q}_j\) 的项；
   - 势能对位置的偏导 \(+\frac{\partial V(q)}{\partial q}\)，就是重力项 \(G(q)\)。

4. 把上述结果合在一起，把所有含“速度乘积 \(\dot{q}_i \dot{q}_j\)”的项打包记作 \(C(q, \dot{q})\dot{q}\)：

$$
\underbrace{M(q)\ddot{q}}_{\text{让系统加速所需的力}} + \underbrace{\left(\dot{M}(q)\dot{q} - \frac{\partial T}{\partial q}\right)}_{C(q,\dot{q})\dot{q} \text{：高速运动甩动项}} + \underbrace{\frac{\partial V(q)}{\partial q}}_{G(q) \text{：重力项}} = \underbrace{\tau}_{\text{外力与电机驱动}}
$$

#### 第二步：用 1 维质块逐项对照理解物理直觉

| 6 维矩阵方程中的项 | 维度 | 1 维质块对应物 | 小白物理直觉（用 RAVEN 仿生鸟来想） |
| :--- | :--- | :--- | :--- |
| **惯性项** \(M(q)\ddot{q}\) | \(6 \times 1\) | \(m\ddot{y}\) | **质量为什么变成了随姿态变化的矩阵？** 就像花样滑冰运动员收手/张手时转动惯量会变，RAVEN 的腿蜷缩和伸直时，电机驱动起来“沉重程度”不同；而且大腿加速会通过铰链拽动小腿和机身（非对角元即耦合惯量）。 |
| **科氏力与离心力项** \(C(q,\dot{q})\dot{q}\) | \(6 \times 1\) | 无（因为 \(m\) 是常数，\(\dot{m}=0\)） | **高速摆腿产生的额外“甩力”**：分为**离心力**（\(\dot{q}_i^2\) 项，像甩湿毛巾一样把小腿往外甩）和**科氏力**（\(\dot{q}_i\dot{q}_j\) 交叉项，大腿转的同时小腿伸缩产生的侧向牵连力）。当鸟静止不动（\(\dot{q}=0\)）时，这一整项严格为 \(0\)。 |
| **重力项** \(G(q)\) | \(6 \times 1\) | \(mg\) | **托住体重对抗重力所需的静力/静力矩**：在 1 维里是常数 \(mg\)；在 6 维里，大腿平举时重力矩最大、垂直下垂时重力矩为 \(0\)，所以随姿态 \(q\) 变化。 |
| **广义力项** \(\tau\) | \(6 \times 1\) | 推力 \(F\) | **作用在余切空间上的总非保守广义力**：包括 3 个关节电机输出的驱动力矩（经选择矩阵 \(S^T\) 嵌入），以及脚蹬地时由地面反作用力经 \(J_{\text{foot}}^T(q)\) 拉回来的等效广义力。 |

> **一句话记住整条方程**：电机和地面提供的**总广义力** \(\tau\)，总共花在三个地方——一部分用来**托住重力** \(G(q)\)，一部分用来**抵消高速摆腿的离心/科氏甩动** \(C(q,\dot{q})\dot{q}\)，剩下的才真正用来**产生加速度** \(M(q)\ddot{q}\)。


### 4.5 延伸阅读：两篇配套图文专题（按需点开深挖）

为了保持本主干手册精炼易读，动力学中最核心的两大深度推导与可视化图解已拆分为独立专题文档（全部配有高清 SVG 矢量图）：

- [专题 A：欧拉-拉格朗日方程推导与质量矩阵 \(M(q)\) 图解](./00_Stage0_专题A_欧拉拉格朗日方程推导与质量矩阵图解.md)
  - **包含 5 张高清 SVG 图**：约束质点受力分析与虚功投影（为什么无铰链内力、为何是 \(L = T - V\)）、质量矩阵 \(M(q)\) 维度拉回拼装、\(6 \times 6\) 物理解剖与 RAVEN 铰链耦合、2-DoF 双姿态解耦/强耦合对比、对称正定动能碗与度量同构桥。
- [专题 B：转动惯量、离心力与科氏力可视化指南](./00_Stage0_专题B_转动惯量离心力与科氏力可视化指南.md)
  - **包含 3 张高清 SVG 图**：转动惯量与平行轴定理 \(I_O = I_c + m d^2\)、离心力（\(\dot{\theta}^2\)）与科氏力（\(2 m \dot{r} \dot{\theta}\)）几何拆解、\(C(q, \dot{q})\dot{q}\) 矩阵结构与跨自由度能量重分配。

---

## 5. Stage 0 过关自测题（请动笔推导，不用写代码）

在你进入 Stage 1 之前，建议花 5 分钟在纸上完成以下 4 道小题，把你的推导发给 AI 核对，确认无误即可解锁 Stage 1：

1. **旋转矩阵测试**：代入 \(\theta = \frac{\pi}{2}\)（\(90^\circ\)），写出 \(R(\frac{\pi}{2})\)，并计算它把向量 \(\begin{bmatrix} 1 \\ 0 \end{bmatrix}\) 旋转到了哪里？
2. **雅可比手推**：已知双连杆末端坐标为 \(x = l_1 \sin\theta_1 + l_2 \sin(\theta_1 + \theta_2)\)，\(y = -l_1 \cos\theta_1 - l_2 \cos(\theta_1 + \theta_2)\)，请手写出 \(2 \times 2\) 雅可比矩阵 \(J(\theta_1, \theta_2)\)。
3. **虚功原理直觉**：在 2.2 节的单连杆例子中，当 \(\theta = 0\)（腿垂直向下伸直）时，若地面给足端一个纯向上的力 \(F = \begin{bmatrix} 0 \\ 10 \end{bmatrix}\text{ N}\)，用 \(\tau = J^T F\) 算出此时关节需要承受多大的力矩？为什么结果是这个数？（提示：先翻回 2.2 节找到 \(J(\theta)\)，代入 \(\theta = 0\) 后转置再乘 \(F\)；物理上想想这股力是否直接穿过关节转轴、力臂有多长？）
4. **拉格朗日练习**：如果一个质点绕固定点做半径为 \(l\) 的无重力纯圆周运动（角度为 \(\theta\)，线速度 \(v = l\dot{\theta}\)），动能 \(T = \frac{1}{2}m l^2 \dot{\theta}^2\)，势能 \(V = 0\)，代入拉格朗日方程求出驱动力矩 \(\tau\) 与角加速度 \(\ddot{\theta}\) 的关系。

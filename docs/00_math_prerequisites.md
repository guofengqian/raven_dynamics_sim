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

![切空间与余切空间：构型流形 Q 纤维结构与对偶映射](./assets/tangent_cotangent_v2.svg)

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

### 4.5 彻底告别死记硬背：从牛顿第二定律 \(F = ma\) 五步推出欧拉-拉格朗日方程

很多教材会用晦涩的“最小作用量原理 + 变分法”推导欧拉-拉格朗日方程，但其实**完全不需要变分法**！只用高中物理 \(F = ma\) 和大一微积分的**链式法则 + 乘积求导法则**，5 步就能原原本本地推出来（为了清晰，下面先对 1 个广义坐标 \(q\) 推导，多自由度只需对每个 \(q_i\) 重复完全相同的过程并把各质点求和）。

#### 第 1 步：起点——牛顿第二定律 + 虚功原理（消掉铰链内力）
设质点质量为 \(m\)，空间位置向量 \(r = r(q)\) 由广义坐标 \(q\) 决定。质点受到两类力：主动外力/重力 \(F\)，以及铰链或轨道给它的**理想约束内力** \(F_c\)。由牛顿第二定律：

$$
m\ddot{r} = F + F_c
$$

现在给广义坐标一个极小的、符合约束的**虚位移 (Virtual Displacement)** \(\delta q\)，对应的空间虚位移为 \(\delta r = \frac{\partial r}{\partial q}\delta q\)。将牛顿方程两边与 \(\delta r\) 做点积：

$$
m\ddot{r} \cdot \frac{\partial r}{\partial q}\delta q = F \cdot \frac{\partial r}{\partial q}\delta q + \underbrace{F_c \cdot \delta r}_{=\,0}
$$

因为理想铰链/约束力永远垂直于允许运动方向（比如圆周运动里的绳子拉力永远垂直于切线方向），**约束内力不做虚功**，自动归零！消去 \(\delta q\) 得到：

$$
m\ddot{r} \cdot \frac{\partial r}{\partial q} = F \cdot \frac{\partial r}{\partial q} = Q_{\text{总}}
$$

等号右边 \(Q_{\text{总}} = F \cdot \frac{\partial r}{\partial q}\) 正是第 3 节的**广义力**（这就是约束内力自动消失的全部秘密）。接下来，我们只需要把**等号左边** \(m\ddot{r} \cdot \frac{\partial r}{\partial q}\) 改写成动能 \(T\) 的形式！

#### 第 2 步：对等号左边反向使用“乘积求导法则”（减号的由来！）
回顾微积分乘积求导法则 \(\frac{d}{dt}(u \cdot v) = \dot{u} \cdot v + u \cdot \dot{v}\)。取 \(u = \dot{r}\)、\(v = \frac{\partial r}{\partial q}\)：

$$
\frac{d}{dt}\left(\dot{r} \cdot \frac{\partial r}{\partial q}\right) = \ddot{r} \cdot \frac{\partial r}{\partial q} + \dot{r} \cdot \frac{d}{dt}\left(\frac{\partial r}{\partial q}\right)
$$

把我们想要的 \(\ddot{r} \cdot \frac{\partial r}{\partial q}\) 移到等号一边（欧拉-拉格朗日方程中间的**减号**正是从这里移项来的！）：

$$
\ddot{r} \cdot \frac{\partial r}{\partial q} = \frac{d}{dt}\left(\dot{r} \cdot \frac{\partial r}{\partial q}\right) - \dot{r} \cdot \frac{d}{dt}\left(\frac{\partial r}{\partial q}\right)
$$

#### 第 3 步：两个简单的微积分小恒等式
由链式法则，质点速度为 \(\dot{r} = \frac{\partial r}{\partial q}\dot{q}\)。记住在拉格朗日力学里 \(q\) 和 \(\dot{q}\) 是**两个独立自变量**：

- **小恒等式 A（“消点公式”）**：把 \(\dot{r} = \frac{\partial r}{\partial q}\dot{q}\) 两边直接对 \(\dot{q}\) 求偏导（此时 \(\frac{\partial r}{\partial q}\) 只含 \(q\)，当作常数）：

$$
\frac{\partial \dot{r}}{\partial \dot{q}} = \frac{\partial r}{\partial q}
$$

- **小恒等式 B（求导顺序交换）**：把 \(\frac{\partial r}{\partial q}\) 对时间 \(t\) 求导（用链式法则），和把 \(\dot{r} = \frac{\partial r}{\partial q}\dot{q}\) 对 \(q\) 求偏导对比，两者完全一样：

$$
\frac{d}{dt}\left(\frac{\partial r}{\partial q}\right) = \frac{\partial^2 r}{\partial q^2}\dot{q} = \frac{\partial}{\partial q}\left(\frac{\partial r}{\partial q}\dot{q}\right) = \frac{\partial \dot{r}}{\partial q}
$$

#### 第 4 步：把两个恒等式代回第 2 步，动能 \(T\) 自动现身！
把恒等式 A 和 B 代入第 2 步，两边乘以质量 \(m\)：

$$
m\ddot{r} \cdot \frac{\partial r}{\partial q} = \frac{d}{dt}\left(m\dot{r} \cdot \frac{\partial \dot{r}}{\partial \dot{q}}\right) - m\dot{r} \cdot \frac{\partial \dot{r}}{\partial q}
$$

现在回头看看动能 \(T = \frac{1}{2}m \dot{r} \cdot \dot{r}\)，用复合函数求导法则 \(\left(\frac{1}{2}w^2\right)' = w \cdot w'\) 分别对 \(\dot{q}\) 和 \(q\) 求偏导：

$$
\frac{\partial T}{\partial \dot{q}} = m\dot{r} \cdot \frac{\partial \dot{r}}{\partial \dot{q}}, \qquad \frac{\partial T}{\partial q} = m\dot{r} \cdot \frac{\partial \dot{r}}{\partial q}
$$

严丝合缝！直接替换进去，第 1 步的牛顿方程瞬间就变成了：

$$
\frac{d}{dt}\left(\frac{\partial T}{\partial \dot{q}}\right) - \frac{\partial T}{\partial q} = Q_{\text{总}}
$$

#### 第 5 步：把保守广义力移到左边，为什么是 \(L = T - V\) 而不是 \(T + V\)？
把第 1 步中的总广义力 \(Q_{\text{总}} = F \cdot \frac{\partial r}{\partial q}\) 拆成**保守广义力**和**非保守广义力**两部分：
- 对于重力等保守力，空间中的力等于势能的负梯度 \(F_{\text{保}} = -\frac{\partial V}{\partial r}\)，由链式法则，它投影到广义坐标上就是**保守广义力**：

$$
Q_{\text{保}} = F_{\text{保}} \cdot \frac{\partial r}{\partial q} = -\frac{\partial V}{\partial r} \cdot \frac{\partial r}{\partial q} = -\frac{\partial V(q)}{\partial q}
$$

- 其余的**非保守广义力**（如电机驱动力矩、地面反力经 \(J^T\) 拉回的等效广义力）统记为 \(\tau\)。

代入第 4 步的结果，得到：

$$
\frac{d}{dt}\left(\frac{\partial T}{\partial \dot{q}}\right) - \frac{\partial T}{\partial q} = -\frac{\partial V}{\partial q} + \tau
$$

> **概念辨析（易错点）：它们都是“力矩”吗？**
> **不完全是，准确统称应为“广义力 (Generalized Force)”**——具体是**力**还是**力矩**，完全取决于对应的广义坐标 \(q_i\) 是位移还是角度（因为两者相乘必须是功/能量，单位 \(\text{J}\)）：
> - 当 \(q_i\) 是**平动位移**（如 RAVEN 的机身坐标 \(x_b, y_b\)，单位 \(\text{m}\)）时，对应的保守广义力 \(-\frac{\partial V}{\partial y_b} = -m_{\text{总}}g\) 和地面反力拉回项，单位都是 \(\text{N}\)，它们是实实在在的**力**；
> - 当 \(q_i\) 是**转动角度**（如 RAVEN 的机身俯仰角与关节角 \(\theta_b, \theta_1, \theta_2, \theta_3\)，单位 \(\text{rad}\)）时，对应的重力项 \(-\frac{\partial V}{\partial \theta_k}\)、电机驱动项以及地面反力拉回项 \(J^T F_{\text{GRF}}\)，单位都是 \(\text{N}\cdot\text{m}\)，此时它们全部都是**力矩**！

把 \(-\frac{\partial V}{\partial q}\) 移到等号左边，变成 \(+\frac{\partial V}{\partial q}\)：

$$
\frac{d}{dt}\left(\frac{\partial T}{\partial \dot{q}}\right) - \frac{\partial T}{\partial q} + \frac{\partial V}{\partial q} = \tau
$$

把后两项合并进同一个减号括号里，就是 \(-\frac{\partial (T - V)}{\partial q}\)。又因为势能 \(V(q)\) 只与位置有关、不含速度 \(\dot{q}\)，所以 \(\frac{\partial V}{\partial \dot{q}} = 0\)，我们可以“免费”把 \(-V\) 也塞进第一项里：

$$
\frac{d}{dt}\left(\frac{\partial (T - V)}{\partial \dot{q}}\right) - \frac{\partial (T - V)}{\partial q} = \tau
$$

最后给 \(T - V\) 起个简写名字，叫做**拉格朗日量** \(L = T - V\)，欧拉-拉格朗日方程就此完整诞生：

$$
\frac{d}{dt}\left(\frac{\partial L}{\partial \dot{q}}\right) - \frac{\partial L}{\partial q} = \tau
$$

> **三句话彻底记住推导精髓（从此再也不用死背）**：
> 1. **为什么没有铰链内力？** 第 1 步用虚功原理，理想约束力与虚位移垂直，直接归零。
> 2. **为什么方程中间是减号？** 第 2 步反向用乘积求导法则，移项把多余的一项减掉了。
> 3. **为什么是** \(T - V\) **而不是机械能** \(T + V\)？第 5 步把保守广义力 \(-\frac{\partial V}{\partial q}\) 从右边移到左边变正号，塞进 \(-\frac{\partial(\cdot)}{\partial q}\) 里刚好凑成 \(T - V\)！

---

## 5. 质量矩阵 \(M(q)\) 展开分析：它怎么算出来的？为什么必然对称正定？

### 5.1 质量矩阵到底是怎么拼装出来的？（从总动能直接推导）

RAVEN 仿生鸟由 4 个刚体组成：机身（编号 \(k=0\)）、大腿 / 胫跗骨段（\(k=1\)）、小腿 / 跗跖骨 + 后爪组合体（\(k=2\)）、前爪 / 前趾段（\(k=3\)）。

在平面运动中，第 \(k\) 个刚体的质心线速度是列向量 \(v_k = \begin{bmatrix} v_{k,x} \\ v_{k,y} \end{bmatrix} \in \mathbb{R}^{2 \times 1}\)，绝对角速度是标量（可视为 \(1 \times 1\) 矩阵）\(\omega_k \in \mathbb{R}^{1 \times 1}\)。

为了把每一个矩阵的维度看得清清楚楚，我们不写成标量平方，而是把第 \(k\) 个刚体的动能直接写成**矩阵二次型**（用 \(I_2 = \begin{bmatrix} 1 & 0 \\ 0 & 1 \end{bmatrix}\) 表示 \(2 \times 2\) 单位矩阵）：

$$
T_k = \frac{1}{2} \underbrace{v_k^T}_{1 \times 2} \underbrace{(m_k I_2)}_{2 \times 2} \underbrace{v_k}_{2 \times 1} + \frac{1}{2} \underbrace{\omega_k^T}_{1 \times 1} \underbrace{I_k}_{1 \times 1} \underbrace{\omega_k}_{1 \times 1}
$$

也可以把平动与转动拼在一起，写成一块 \(3 \times 3\) 对角惯性矩阵的形式，维度关系一目了然：

$$
T_k = \frac{1}{2} \underbrace{\begin{bmatrix} v_{k,x} & v_{k,y} & \omega_k \end{bmatrix}}_{1 \times 3} \underbrace{\begin{bmatrix} m_k & 0 & 0 \\ 0 & m_k & 0 \\ 0 & 0 & I_k \end{bmatrix}}_{3 \times 3} \underbrace{\begin{bmatrix} v_{k,x} \\ v_{k,y} \\ \omega_k \end{bmatrix}}_{3 \times 1}
$$

根据第 2 节的雅可比速度映射，每个刚体的质心线速度和角速度都能写成广义速度 \(\dot{q} \in \mathbb{R}^{6 \times 1}\) 的矩阵乘法：

$$
\underbrace{v_k}_{2 \times 1} = \underbrace{J_{v,k}(q)}_{2 \times 6} \underbrace{\dot{q}}_{6 \times 1}, \qquad \underbrace{\omega_k}_{1 \times 1} = \underbrace{J_{\omega,k}(q)}_{1 \times 6} \underbrace{\dot{q}}_{6 \times 1}
$$

利用矩阵转置法则 \((A B)^T = B^T A^T\)，先写出它们的转置与维度：

$$
\underbrace{v_k^T}_{1 \times 2} = \underbrace{\dot{q}^T}_{1 \times 6} \underbrace{J_{v,k}^T(q)}_{6 \times 2}, \qquad \underbrace{\omega_k^T}_{1 \times 1} = \underbrace{\dot{q}^T}_{1 \times 6} \underbrace{J_{\omega,k}^T(q)}_{6 \times 1}
$$

将它们逐项代入 \(T_k\) 的矩阵形式（标量 \(m_k, I_k\) 可以提到对应矩阵前面）：

$$
\begin{aligned}
T_k &= \frac{1}{2} m_k \underbrace{\dot{q}^T}_{1 \times 6} \underbrace{J_{v,k}^T(q)}_{6 \times 2} \underbrace{J_{v,k}(q)}_{2 \times 6} \underbrace{\dot{q}}_{6 \times 1} + \frac{1}{2} I_k \underbrace{\dot{q}^T}_{1 \times 6} \underbrace{J_{\omega,k}^T(q)}_{6 \times 1} \underbrace{J_{\omega,k}(q)}_{1 \times 6} \underbrace{\dot{q}}_{6 \times 1} \\
&= \frac{1}{2} \underbrace{\dot{q}^T}_{1 \times 6} \Big( m_k \underbrace{J_{v,k}^T(q) J_{v,k}(q)}_{6 \times 6} + I_k \underbrace{J_{\omega,k}^T(q) J_{\omega,k}(q)}_{6 \times 6} \Big) \underbrace{\dot{q}}_{6 \times 1}
\end{aligned}
$$

从维度可以清楚看到：\((6 \times 2)(2 \times 6) = 6 \times 6\)，\((6 \times 1)(1 \times 6) = 6 \times 6\)，两项同维度直接相加后仍是 \(6 \times 6\) 矩阵；再左乘 \(1 \times 6\) 的 \(\dot{q}^T\)、右乘 \(6 \times 1\) 的 \(\dot{q}\)，最终恰好得到 \(1 \times 1\) 的动能标量！

把 4 个刚体的动能全部相加，把公因子 \(\frac{1}{2}\dot{q}^T\) 和 \(\dot{q}\) 提到最外侧，中间剩下的 \(6 \times 6\) 矩阵就是**整个系统的广义质量矩阵 (Generalized Mass Matrix)**：

$$
T(q, \dot{q}) = \sum_{k=0}^{3} T_k = \frac{1}{2} \underbrace{\dot{q}^T}_{1 \times 6} \underbrace{M(q)}_{6 \times 6} \underbrace{\dot{q}}_{6 \times 1}
$$

$$
M(q) = \sum_{k=0}^{3} \Big( m_k J_{v,k}^T(q) J_{v,k}(q) + I_k J_{\omega,k}^T(q) J_{\omega,k}(q) \Big) \in \mathbb{R}^{6 \times 6}
$$

> **工程大福利**：到 Stage 4 写代码时，你根本不需要把 \(M(q)\) 手工展开成几页纸的三角函数长公式；只要先写出每个刚体质心的雅可比 \(J_{v,k}\) 和角速度雅可比 \(J_{\omega,k}\)，用一个 4 次循环把上式累加起来，就能直接算出精确的 \(6 \times 6\) 质量矩阵！

---

### 5.2 质量矩阵里的每个元素代表什么物理意义？

把惯性项 \(M(q)\ddot{q}\) 写成分量形式：第 \(i\) 行等于 \(\sum_{j=1}^{6} M_{ij}\ddot{q}_j\)。由此可以直接读出矩阵里每个元素的物理含义：

- **主对角元素** \(M_{ii}\)（**自惯量**）：锁死其他所有坐标不动，只让第 \(i\) 个坐标以单位加速度 \(\ddot{q}_i = 1\) 加速时，第 \(i\) 个坐标上所需的广义力/力矩。
  - 例如 \(M_{11}\)、\(M_{22}\) 对应整只鸟沿 \(x\)、\(y\) 方向平移的总质量 \(m_0 + m_1 + m_2 + m_3\)（单位：\(\text{kg}\)）；
  - \(M_{44}\) 对应大腿关节转动时，连同它带着的小腿和前爪一起转动的等效转动惯量（单位：\(\text{kg}\cdot\text{m}^2\)）。
- **非对角元素** \(M_{ij}\)（\(i \neq j\)，**惯性耦合项**）：当只有第 \(j\) 个坐标在加速（\(\ddot{q}_j = 1\)）时，通过刚体铰链“顺带拽出来”作用在第 \(i\) 个坐标上的惯性力/力矩。
  - 例如大腿或小腿猛地向下蹬腿时，会通过铰链直接给机身一个向上的惯性力和一个俯仰力矩，这种刚体之间的相互牵连就全部记录在非对角元素 \(M_{ij}\) 里。

---

### 5.3 极简 2 自由度手算示例：亲眼看看 \(M(q)\) 长什么样

为了彻底消除抽象感，我们只取 2 个自由度 \(q = \begin{bmatrix} y_b \\ \theta \end{bmatrix}\) 来手算一遍：
- **机身**（质量 \(m_0\)）：只在竖直方向 \(y_b\) 上下平动，不转动，质心位置 \(p_0 = \begin{bmatrix} 0 \\ y_b \end{bmatrix}\)，绝对转角 \(\alpha_0 = 0\)（角速度 \(\omega_0 = 0\)）；
- **大腿 / 胫跗骨段**（质量 \(m_1\)，绕自身质心转动惯量 \(I_1\)，质心距髋关节距离 \(l_c\)）：挂在机身下方，与竖直向下方向夹角为 \(\theta\)，质心位置 \(p_1 = \begin{bmatrix} l_c \sin\theta \\ y_b - l_c \cos\theta \end{bmatrix}\)，绝对转角 \(\alpha_1 = \theta\)（角速度 \(\omega_1 = \dot{\theta}\)）。

1. 用“位置/转角对 \(q = [y_b, \theta]^T\) 求偏导”（完全等价于先对时间求导得到速度 \(v_k, \omega_k\)，再对广义速度 \(\dot{q} = [\dot{y}_b, \dot{\theta}]^T\) 求偏导），把机身（\(k=0\)）和大腿（\(k=1\)）各自的线速度、角速度雅可比竖着堆叠成**一个总雅可比矩阵** \(J_{\text{all}} \in \mathbb{R}^{6 \times 2}\)，这样每个刚体、每个速度分量在矩阵里的位置一目了然：

$$
\underbrace{\begin{bmatrix} v_{0,x} \\ v_{0,y} \\ \omega_0 \\ v_{1,x} \\ v_{1,y} \\ \omega_1 \end{bmatrix}}_{6 \times 1}
=
\underbrace{\begin{bmatrix}
J_{v,0} \\
J_{\omega,0} \\
J_{v,1} \\
J_{\omega,1}
\end{bmatrix}}_{J_{\text{all}} \in \mathbb{R}^{6 \times 2}}
\underbrace{\begin{bmatrix} \dot{y}_b \\ \dot{\theta} \end{bmatrix}}_{2 \times 1}
=
\underbrace{\begin{bmatrix}
0 & 0 \\
1 & 0 \\
0 & 0 \\
0 & l_c \cos\theta \\
1 & l_c \sin\theta \\
0 & 1
\end{bmatrix}}_{J_{\text{all}} \in \mathbb{R}^{6 \times 2}}
\underbrace{\begin{bmatrix} \dot{y}_b \\ \dot{\theta} \end{bmatrix}}_{2 \times 1}
$$

每一行块对应的雅可比名称与维度如下：
- **第 1~2 行**：**机身质心线速度雅可比** \(J_{v,0} = \begin{bmatrix} 0 & 0 \\ 1 & 0 \end{bmatrix} \in \mathbb{R}^{2 \times 2}\)（对应 \(v_{0,x}, v_{0,y}\)）；
- **第 3 行**：**机身角速度雅可比** \(J_{\omega,0} = \begin{bmatrix} 0 & 0 \end{bmatrix} \in \mathbb{R}^{1 \times 2}\)（对应 \(\omega_0\)）；
- **第 4~5 行**：**大腿质心线速度雅可比** \(J_{v,1} = \begin{bmatrix} 0 & l_c \cos\theta \\ 1 & l_c \sin\theta \end{bmatrix} \in \mathbb{R}^{2 \times 2}\)（对应 \(v_{1,x}, v_{1,y}\)）；
- **第 6 行**：**大腿角速度雅可比** \(J_{\omega,1} = \begin{bmatrix} 0 & 1 \end{bmatrix} \in \mathbb{R}^{1 \times 2}\)（对应 \(\omega_1\)）；
- **列方向**：第 1 列对应 \(\dot{y}_b\) 的贡献，第 2 列对应 \(\dot{\theta}\) 的贡献。

2. 与之对应，把两个刚体的 \(3 \times 3\) 本征惯性矩阵沿对角线拼成一个 \(6 \times 6\) 的**总惯性对角矩阵** \(\mathcal{M}_{\text{all}}\)：

$$
\mathcal{M}_{\text{all}} = \begin{bmatrix}
m_0 & 0 & 0 & 0 & 0 & 0 \\
0 & m_0 & 0 & 0 & 0 & 0 \\
0 & 0 & I_0 & 0 & 0 & 0 \\
0 & 0 & 0 & m_1 & 0 & 0 \\
0 & 0 & 0 & 0 & m_1 & 0 \\
0 & 0 & 0 & 0 & 0 & I_1
\end{bmatrix} \in \mathbb{R}^{6 \times 6}
$$

3. 直接做一次矩阵连乘 \(M(q) = J_{\text{all}}^T \mathcal{M}_{\text{all}} J_{\text{all}}\)（它与 5.1 节分项累加公式 \(m_0 J_{v,0}^T J_{v,0} + I_0 J_{\omega,0}^T J_{\omega,0} + m_1 J_{v,1}^T J_{v,1} + I_1 J_{\omega,1}^T J_{\omega,1}\) 在代数上完全等价）：

$$
\begin{aligned}
\underbrace{M(q)}_{2 \times 2}
&= \underbrace{J_{\text{all}}^T}_{2 \times 6} \underbrace{\mathcal{M}_{\text{all}}}_{6 \times 6} \underbrace{J_{\text{all}}}_{6 \times 2} \\
&= \begin{bmatrix}
0 & 1 & 0 & 0 & 1 & 0 \\
0 & 0 & 0 & l_c \cos\theta & l_c \sin\theta & 1
\end{bmatrix}
\begin{bmatrix}
0 & 0 \\
m_0 & 0 \\
0 & 0 \\
0 & m_1 l_c \cos\theta \\
m_1 & m_1 l_c \sin\theta \\
0 & I_1
\end{bmatrix} \\
&= \begin{bmatrix}
m_0 + m_1 & m_1 l_c \sin\theta \\
m_1 l_c \sin\theta & I_1 + m_1 l_c^2
\end{bmatrix}
\end{aligned}
$$

（提示：右下角用到了三角恒等式 \(m_1 l_c^2 \cos^2\theta + m_1 l_c^2 \sin^2\theta + I_1 = m_1 l_c^2 + I_1\)。）

对着这个结果看 3 个惊人的物理细节：
- **左上角** \(m_0 + m_1\)：整机竖直平移总质量；
- **右下角** \(I_1 + m_1 l_c^2\)：正好是大学物理里的**平行轴定理**（大腿绕髋关节的转动惯量）；
- **右上角与左下角完全相等**，都是 \(m_1 l_c \sin\theta\)：
  - 当腿垂直下垂（\(\theta = 0\)）时，\(\sin 0 = 0\)，大腿刚起摆的瞬间只向水平方向动，与机身上下运动**完全解耦**；
  - 当腿水平伸出（\(\theta = \frac{\pi}{2}\)）时，\(\sin\frac{\pi}{2} = 1\)，摆动大腿会直接上下拽动机身，**惯性耦合最强**！

---

### 5.4 为什么 \(M(q)\) 必然对称正定且永远可逆？

结合 5.1 节的构造公式与物理意义，自动得出 \(M(q)\) 的两条铁律（对应 Stage 4 验收标准）：

1. **严格对称性 (Symmetry)**：\(M(q) = M(q)^T\)。
   - 从代数上看，每一项 \(J^T J\) 的转置仍是 \((J^T J)^T = J^T J\)，若干对称矩阵相加必然对称；
   - 从物理上看，第 \(j\) 个坐标加速对第 \(i\) 个坐标的惯性耦合系数，永远等于第 \(i\) 个坐标加速对第 \(j\) 个坐标的耦合系数。
2. **严格正定性 (Positive Definiteness)**：对任意非零速度 \(\dot{q} \neq 0\)，物理动能严格大于零：

$$
T = \frac{1}{2}\dot{q}^T M(q)\dot{q} > 0
$$

   - 以上面的 2 自由度示例验证行列式：\(\det(M) = (m_0 + m_1)(I_1 + m_1 l_c^2) - m_1^2 l_c^2 \sin^2\theta = m_0(I_1 + m_1 l_c^2) + m_1 I_1 + m_1^2 l_c^2 \cos^2\theta > 0\)，在任意姿态 \(\theta\) 下都严格大于 \(0\)。
   - 线性代数定理保证：**对称正定矩阵的所有特征值严格大于 0，行列式严格大于 0，因此矩阵永远可逆！**

正是因为 \(M(q)^{-1}\) 永远存在，我们才能在几何上建立切空间与余切空间的**度量同构**——由力矩唯一解出加速度（正动力学）：

$$
\ddot{q} = M(q)^{-1}\big(\tau - C(q, \dot{q})\dot{q} - G(q)\big)
$$

---

## 6. Stage 0 过关自测题（请动笔推导，不用写代码）

在你进入 Stage 1 之前，建议花 5 分钟在纸上完成以下 4 道小题，把你的推导发给 AI 核对，确认无误即可解锁 Stage 1：

1. **旋转矩阵测试**：代入 \(\theta = \frac{\pi}{2}\)（\(90^\circ\)），写出 \(R(\frac{\pi}{2})\)，并计算它把向量 \(\begin{bmatrix} 1 \\ 0 \end{bmatrix}\) 旋转到了哪里？
2. **雅可比手推**：已知双连杆末端坐标为 \(x = l_1 \sin\theta_1 + l_2 \sin(\theta_1 + \theta_2)\)，\(y = -l_1 \cos\theta_1 - l_2 \cos(\theta_1 + \theta_2)\)，请手写出 \(2 \times 2\) 雅可比矩阵 \(J(\theta_1, \theta_2)\)。
3. **虚功原理直觉**：在 2.2 节的单连杆例子中，当 \(\theta = 0\)（腿垂直向下伸直）时，若地面给足端一个纯向上的力 \(F = \begin{bmatrix} 0 \\ 10 \end{bmatrix}\text{ N}\)，用 \(\tau = J^T F\) 算出此时关节需要承受多大的力矩？为什么结果是这个数？（提示：先翻回 2.2 节找到 \(J(\theta)\)，代入 \(\theta = 0\) 后转置再乘 \(F\)；物理上想想这股力是否直接穿过关节转轴、力臂有多长？）
4. **拉格朗日练习**：如果一个质点绕固定点做半径为 \(l\) 的无重力纯圆周运动（角度为 \(\theta\)，线速度 \(v = l\dot{\theta}\)），动能 \(T = \frac{1}{2}m l^2 \dot{\theta}^2\)，势能 \(V = 0\)，代入拉格朗日方程求出驱动力矩 \(\tau\) 与角加速度 \(\ddot{\theta}\) 的关系。

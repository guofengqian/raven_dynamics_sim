# Stage 0 专题 A：欧拉-拉格朗日方程推导与质量矩阵 \(M(q)\) 图解

> **专题定位**：本文从 [Stage 0 主干文档](./00_Stage0_前置数学与物理工具箱.md) 拆出，专门用图文方式把动力学最核心的两座大山——“从 \(F = ma\) 五步推欧拉-拉格朗日方程”与“质量矩阵 \(M(q)\) 拼装、物理解剖与正定可逆”一次讲透。  
> **配套阅读**：[← 返回 Stage 0 主干](./00_Stage0_前置数学与物理工具箱.md) ｜ [→ 专题 B：转动惯量、离心力与科氏力可视化指南](./00_Stage0_专题B_转动惯量离心力与科氏力可视化指南.md)

---

## 1. 彻底告别死记硬背：从牛顿第二定律 \(F = ma\) 五步推出欧拉-拉格朗日方程

很多教材会用晦涩的“最小作用量原理 + 变分法”推导欧拉-拉格朗日方程，但其实**完全不需要变分法**！只用高中物理 \(F = ma\) 和大一微积分的**链式法则 + 乘积求导法则**，5 步就能原原本本地推出来（为了清晰，下面先对 1 个广义坐标 \(q\) 推导，多自由度只需对每个 \(q_i\) 重复完全相同的过程并把各质点求和）。

#### 第 1 步：起点——牛顿第二定律 + 虚功原理（消掉铰链内力）
设质点质量为 \(m\)，空间位置向量 \(r = r(q)\) 由广义坐标 \(q\) 决定。质点受到两类力：主动外力/重力 \(F\)（可进一步拆分为保守外力 \(F_{\text{保}}\) 与非保守外力 \(F_{\text{非保}}\)），以及铰链或轨道给它的**理想约束内力** \(F_c\)。先对照下面这张**受力分析与虚功投影图**，把各个力的方向和去向一次看清：

![从 F=ma 到欧拉-拉格朗日方程：约束质点受力分析与虚功投影](./assets/00a_01_euler_lagrange_fbd.svg)

由牛顿第二定律：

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
对照上方受力分析图右侧的“三类力虚功投影去向（卡片 B 与 C）”，把第 1 步中的总广义力 \(Q_{\text{总}} = F \cdot \frac{\partial r}{\partial q}\) 拆成**保守广义力**和**非保守广义力**两部分：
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

## 2. 质量矩阵 \(M(q)\) 展开分析：它怎么算出来的？为什么必然对称正定？

### 2.1 质量矩阵到底是怎么拼装出来的？（从总动能直接推导）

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

![质量矩阵 M(q) 的拉回拼装与四刚体叠加流水线](./assets/00a_02_mass_matrix_assembly.svg)

---

### 2.2 质量矩阵里的每个元素代表什么物理意义？

把惯性项 \(M(q)\ddot{q}\) 写成分量形式：第 \(i\) 行等于 \(\sum_{j=1}^{6} M_{ij}\ddot{q}_j\)。由此可以直接读出矩阵里每个元素的物理含义：

- **主对角元素** \(M_{ii}\)（**自惯量**）：锁死其他所有坐标不动，只让第 \(i\) 个坐标以单位加速度 \(\ddot{q}_i = 1\) 加速时，第 \(i\) 个坐标上所需的广义力/力矩。
  - 例如 \(M_{11}\)、\(M_{22}\) 对应整只鸟沿 \(x\)、\(y\) 方向平移的总质量 \(m_0 + m_1 + m_2 + m_3\)（单位：\(\text{kg}\)）；
  - \(M_{44}\) 对应大腿关节转动时，连同它带着的小腿和前爪一起转动的等效转动惯量（单位：\(\text{kg}\cdot\text{m}^2\)）。
- **非对角元素** \(M_{ij}\)（\(i \neq j\)，**惯性耦合项**）：当只有第 \(j\) 个坐标在加速（\(\ddot{q}_j = 1\)）时，通过刚体铰链“顺带拽出来”作用在第 \(i\) 个坐标上的惯性力/力矩。
  - 例如大腿或小腿猛地向下蹬腿时，会通过铰链直接给机身一个向上的惯性力和一个俯仰力矩，这种刚体之间的相互牵连就全部记录在非对角元素 \(M_{ij}\) 里。

![6×6 质量矩阵物理解剖与 RAVEN 铰链惯性耦合](./assets/00a_03_mass_matrix_anatomy.svg)

---

### 2.3 极简 2 自由度手算示例：亲眼看看 \(M(q)\) 长什么样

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

3. 直接做一次矩阵连乘 \(M(q) = J_{\text{all}}^T \mathcal{M}_{\text{all}} J_{\text{all}}\)（它与 2.1 节分项累加公式 \(m_0 J_{v,0}^T J_{v,0} + I_0 J_{\omega,0}^T J_{\omega,0} + m_1 J_{v,1}^T J_{v,1} + I_1 J_{\omega,1}^T J_{\omega,1}\) 在代数上完全等价）：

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

![2-DoF 滑块摆杆模型与双姿态惯性耦合对比](./assets/00a_04_mass_matrix_2dof_coupling.svg)

---

### 2.4 为什么 \(M(q)\) 必然对称正定且永远可逆？

结合 2.1 节的构造公式与物理意义，自动得出 \(M(q)\) 的两条铁律（对应 Stage 4 验收标准）：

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

![对称正定动能碗与切—余切空间度量同构桥](./assets/00a_05_mass_matrix_spd_invertible.svg)

---

> **下一站**：搞懂质量矩阵 \(M(q)\) 后，继续阅读 [专题 B：转动惯量、离心力与科氏力可视化指南](./00_Stage0_专题B_转动惯量离心力与科氏力可视化指南.md)，把方程里的 \(I\) 与 \(C(q, \dot{q})\dot{q}\) 也彻底看透，然后回到 [Stage 0 主干](./00_Stage0_前置数学与物理工具箱.md#5-stage-0-过关自测题请动笔推导不用写代码) 完成自测题！

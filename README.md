# RAVEN 仿生鸟平面多刚体动力学建模与仿真 (`raven_dynamics_sim`)

基于 RAVEN 仿生鸟起飞研究（Nature, 2024），从零推导并实现平面 6-DoF 浮动基座多刚体运动学、切空间/余切空间同构动力学、2.5 m/s 起飞力矩反解与闭环仿真验证（纯数学引擎 + MuJoCo 物理引擎对齐）。

---

## 快速导航

- **总览与学习路线**：[docs/README.md](./docs/README.md)
- **分步验收里程碑**：[docs/MILESTONES.md](./docs/MILESTONES.md)
- **Stage 0 前置工具箱（`01 → 07` 单向通关）**：[docs/stage0_prerequisites/README.md](./docs/stage0_prerequisites/README.md)
  - [01. 二维旋转矩阵](./docs/stage0_prerequisites/01_二维旋转矩阵.md) ｜ [02. 雅可比矩阵](./docs/stage0_prerequisites/02_多变量链式法则与雅可比矩阵.md) ｜ [03. 虚功原理](./docs/stage0_prerequisites/03_虚功原理与前推拉回对偶.md)
  - [04. 转动惯量](./docs/stage0_prerequisites/04_转动惯量可视化指南.md) ｜ [05. 欧拉-拉格朗日与质量矩阵](./docs/stage0_prerequisites/05_欧拉拉格朗日方程与质量矩阵图解.md) ｜ [06. 三大假想力](./docs/stage0_prerequisites/06_旋转参考系三大假想力可视化指南.md) ｜ [07. 过关自测](./docs/stage0_prerequisites/07_Stage0过关自测题.md)
- **唯一物理参数源 (SSOT)**：[config/raven_params.yaml](./config/raven_params.yaml)

---

## 目录结构

```text
raven_dynamics_sim/
├── config/          # 唯一物理参数配置 (raven_params.yaml)
├── docs/            # 分阶段推导文档、里程碑与 1:1 对应 SVG 图库
├── literature/      # 原始参考论文与外部参考图
├── models/          # 仿真器物理模型 (MuJoCo MJCF)
├── src/             # Stage 1~6 核心运动学、动力学与仿真源码
├── tests/           # 各阶段 pytest 自动化物理验收测试
├── main.py          # 闭环仿真主入口
└── requirements.txt # Python 依赖清单
```

---

## 环境准备与运行

```bash
python3 -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt
pytest
```

第一阶段
时间：一天内
ros2/examples 和 ros2/demos
只看你“不熟”的点，不做系统学习
重点：lifecycle、composition、 executor
目的：补语法盲区

第二阶段
直接开写你的调度系统

第三阶段
有针对性地看 RMF

第四阶段
补算法： whoenig/libMultiRobotPlanning


Day1：TF2 坐标变换
└── 多AGV位置管理的基础
└── 做一个小demo：广播和监听两个AGV的位置

Day2：Launch 文件
└── 同时启动多个AGV节点
└── 把之前的demo全部用launch跑起来

Day3-4：进阶节点特性
└── lifecycle node → 控制AGV节点生命周期
└── executor       → 调度节点并发回调处理
└── composition    → 多节点组合优化性能
└── 只看不熟的，做小demo验证


里程碑1：单AGV任务闭环
├── task_manager_node  发布任务
├── agv_node           接收执行，Action反馈进度
└── 跑通：任务→分配→执行→完成 全流程

里程碑2：多AGV扩展
├── 多个agv_node同时运行
├── 任务分配节点（简单版：轮询分配）
└── Launch文件统一启动

里程碑3：冲突检测
├── AGV状态监控节点
├── 简单路径冲突检测
└── 冲突时暂停等待


whoenig/libMultiRobotPlanning
└── CBS（基于冲突的搜索）
└── ECBS（增强版CBS）
└── 替换里程碑3的简单冲突检测

RMF（ROS2 Middleware Framework）
└── 对比自己系统和RMF的设计差异
└── 借鉴RMF的任务分配和调度思路
└── 按需重构自己的系统

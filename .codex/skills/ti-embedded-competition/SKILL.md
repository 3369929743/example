---
name: ti-embedded-competition
description: Develop, diagnose, and review TI MSPM0/CCS embedded competition firmware in this repository. Use for UART/Bluetooth/FIFO communication, SysConfig peripherals, interrupt and main-loop architecture, PID control, software timers, keys, LEDs, OLED display, build problems, and competition-oriented reliability or performance work involving C files, example.syscfg, generated ti_msp_dl_config files, or CCS build artifacts.
---

# TI 电赛嵌入式开发

基于仓库中的真实实现工作，不凭通用 HAL 经验猜测接口。优先保证赛场可靠、容易定位故障，再做性能优化。

## 工作流程

1. 先读取相关头文件、实现文件、`main.c`、`example.syscfg` 和构建清单，确认实际参与编译的副本。
2. 区分诊断和修改：用户只问原因时提供证据；用户要求解决时再编辑并验证。
3. 从数据链路逐层定位：引脚/时钟 → 外设状态 → NVIC/中断源 → 回调 → 软件 FIFO → 协议状态机 → 应用显示或执行器。
4. 修改 SysConfig 后确认生成文件已更新，并提醒 Clean、Rebuild、重新烧录；不要把 `Debug/ti_msp_dl_config.c` 当长期手改源文件。
5. 验证初始化、周期调用、单位、边界、并发和实际观测方式。不要把“LED 没亮”直接等同于“数据没收到”。
6. 保留用户已有改动；避免编辑无关生成物和缓存。

## 架构边界

- `BSP/`：TI DriverLib、引脚和板级外设封装，例如 UART、OLED、Delay。
- `Device/`：可复用设备与数据流，例如 Key、DO_Device、Serial_Stream。
- `Utils/`：与硬件弱耦合的 FIFO、PID、SoftTimer、Trace。
- `APP/`：协议解析、任务和业务逻辑。
- `main.c`：初始化、调度和最少量的系统集成。

新增功能时保持依赖从 APP 指向 Device/BSP/Utils，避免底层模块依赖 APP。中断中只采样、清标志、搬运数据和置标志；OLED、printf、协议重处理和阻塞等待放到主循环。

## 必查护栏

- 修改蓝牙代码前检查 `APP/Src/Blue.c` 与 `Device/Src/Blue.c`；仓库存在重复副本，先从 CCS makefile、`Debug/sources.mk` 或 map 文件确认编译的是哪一个。
- UART 枚举 `Serial_0` 对应物理 `UART0`。同时核对 `example.syscfg` 的引脚和 `$suggestSolution`。
- 手机发送文本 `1` 时收到 ASCII `0x31`；只有二进制发送 `0x01` 才得到数值 1。
- FIFO 大小必须为 2 的幂。当前实现适合 ISR 单生产者、主循环单消费者；`volatile` 本身不等于通用线程安全。
- RX 低延迟可关闭硬件 FIFO，或使用一字节阈值；批量高吞吐使用 FIFO 时必须设计不足阈值的尾包处理。不要仅凭 SysConfig UI 的时间单位判断 UART 超时。
- 当前 UART TX callback 表示数据已装入硬件 FIFO，不保证最后一个停止位已发送完成。RS485 方向切换必须检查 BUSY/EOT 状态。
- 所有 `DO_Device_t` 在 ON/OFF/BLINK 前必须执行 `DO_Device_Init()` 并提供有效写引脚回调。
- `SoftTimer_Update()` 必须按假定的 1 ms 周期调用；`SoftTimer_Trigger()` 才会消费超时并重装周期计数。
- `PID_Get_Output()` 只返回旧输出；使用 `PID_Calculate(actual)` 才会更新。控制周期变化时重新评估 Ki/Kd，当前算法没有显式 `dt`。

## 通信设计选择

- 单字符命令、低数据量：逐字节 RX 中断 → 软件 FIFO → 主循环解析，简单可靠。
- 连续高速数据：使用硬件 FIFO 或 DMA，统计溢出/丢包，并用长度、结束符或空闲判帧。
- 文本协议：明确 ASCII、换行、帧头帧尾和最大长度；不要依赖一次读取恰好等于一帧。
- 二进制协议：使用定长头、长度、负载和校验；处理拆包、粘包、重新同步和溢出。

## 验证要求

- 检查空指针、未初始化对象、数组边界、ISR/主循环共享变量和返回值语义。
- 通信问题至少提供一个独立观测点：ISR 计数、FIFO 计数、原始字节十六进制、GPIO 脉冲或调试器变量。
- 控制问题记录目标、反馈、误差、P/I/D 状态、输出限幅和固定采样周期；先验证方向与量纲，再调参。
- 修改后优先运行现有构建；无法完整构建时明确说明，并给出 CCS 上的最短验证步骤。

需要准确接口、已知实现语义或模块路径时，读取 [references/project-modules.md](references/project-modules.md)。

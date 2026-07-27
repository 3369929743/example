# 项目模块速查

此文件记录当前仓库实现，改代码前仍需重新读取源码，避免文档漂移。

## UART 与蓝牙

- `BSP/Inc/Serial.h`, `BSP/Src/Serial.c`：UART 映射、RX/TX 中断和回调。
- `Device/Inc/Serial_Stream.h`, `Device/Src/Serial_Stream.c`：RX 回调将字节写入软件 FIFO。
- `Device/Inc/Blue.h`：蓝牙公开接口。
- `APP/Src/Blue.c` 与 `Device/Src/Blue.c`：存在同名实现，必须确认构建输入。
- `Blue_Receive_RawData()` 读取已有原始字节，不负责组帧。
- `Blue_Loop()` 和 `Blue_ReadPacket()` 解析 `[payload]` 格式。

## FIFO

- `Utils/Inc/FIFO.h`, `Utils/Src/FIFO.c`。
- 缓冲区大小必须是 2 的幂；满时 `FIFO_Enter()` 静默丢弃新字节。
- `Head`/`Tail` 是 16 位递增计数，索引通过 `counter & Mask` 回绕。

## 定时器、输出与按键

- `Utils/Inc/SoftTimer.h`, `Utils/Src/SoftTimer.c`：`TIMER_TICK` 为 1 ms。
- `Device/Inc/DO_Device.h`, `Device/Src/DO_Device.c`：依赖写引脚回调；闪烁依赖每 1 ms 调用 Tick。
- `Device/Inc/Key.h`, `Device/Src/Key.c`：使用前检查初始化和 Tick 周期。

## PID

- `Utils/Inc/PID.h`, `Utils/Src/PID.c`；`PID_USE_FLOAT` 当前为 1。
- `PID_Calculate()` 执行计算；`PID_Get_Output()` 不触发计算。
- `Alpha == 0` 会被改为 1。
- 积分是误差逐周期累加，微分是逐周期差分，没有显式 `dt`。

## 配置与构建

- `example.syscfg` 是外设配置的首要来源。
- `Debug/ti_msp_dl_config.c/.h` 是生成结果，只用于核对。
- `Debug/sources.mk`、`subdir_vars.mk`、`Debug/example.map` 用于确认实际编译和链接文件。
- 配置或源文件列表变化后执行 Clean、Rebuild，再烧录最新 `Debug/example.out`。

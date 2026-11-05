# 仿生蝴蝶｜STM32 四电机控制

**第十二届全国大学生机械创新设计大赛 · 重庆赛区二等奖**

仿生蝴蝶项目的嵌入式控制代码，基于 **STM32G031G8U6 + 4 路 DRV8837**，实现 PWM 电机驱动、正反转与停止、左右镜像极性修正和四翅协同动作接口。

当前公开的是电机驱动调试阶段代码：已有电机转动记录，尚未完成扑翅动作及飞行验证。代码中的 `Fly_*` 函数是动作接口名称，不代表已经实现飞行。

## 硬件与结构

- 主控板：创源启明仿生蝴蝶四驱控制板开源 2.0；每个电机对应一片翅膀。
- MCU：STM32G031G8U6；主频 64 MHz，PWM 约 1 kHz，占空比参数 0–999。
- [驱动实现](firmware/Core/Src/motor_driver.c) · [接口定义](firmware/Core/Inc/motor_driver.h) · [主程序](firmware/Core/Src/main.c) · [CubeMX 配置](firmware/butterfly_motor.ioc)

| 电机 | 位置 | IN1 | IN2 |
| --- | --- | --- | --- |
| MOTOR1 | 左下 | PB3 / TIM1_CH2 | PB4 / TIM3_CH1 |
| MOTOR2 | 右上 | PA2 / TIM2_CH3 | PA3 / TIM2_CH4 |
| MOTOR3 | 左上 | PB5 / TIM3_CH2 | PB6 / TIM1_CH3 |
| MOTOR4 | 右下 | PB1 / TIM3_CH4 | PA8 / TIM1_CH1 |

映射依据实际初始化代码；驱动文件顶部存在旧版引脚注释，以本表和实现为准。

## 软件接口

- `Motor_Set`、`Motor_Stop`、`Motor_StopAll`：单电机方向、速度与停止。
- `Wing_FlapDown`、`Wing_FlapUp`：通过 `motor_polarity[]` 修正左右镜像安装方向。
- `Flap_AllDown`、`Flap_AllStop`：四翅同步动作。
- `Motor_SoftStart`：分步斜坡加速；`Fly_*`：基于 `HAL_Delay` 的阻塞式动作组合。

现有主循环重复执行：四翅向下驱动（700/999 占空比）200 ms，再停止 300 ms。烧录运行即执行该测试动作；先按实际机构完成电机方向与限位检查。

## 打开工程

1. 安装 Keil MDK-ARM 与 STM32G0xx Device Family Pack（工程记录版本 `1.2.0`）。
2. 打开 [butterfly_motor.uvprojx](firmware/MDK-ARM/butterfly_motor.uvprojx)。
3. 如需调整外设，用 STM32CubeMX 打开 `.ioc`，注意保留 `USER CODE` 区域。

本次开源仅整理并静态检查工程文件，未重新编译、烧录或驱动实机。源码保留原始实现；阻塞延时、极性标定及旧注释等问题未在发布时改写。硬件 CAD、比赛实拍和场地通知不包含在本仓库。

## 许可与来源

原创电机控制代码采用 [MIT License](LICENSE)。ST HAL、CMSIS、启动文件及生成代码保留各自原始版权声明与许可证，详见 [第三方说明](THIRD_PARTY_NOTICES.md)。主控板来自上述开源硬件项目，本仓库不主张其硬件设计版权。

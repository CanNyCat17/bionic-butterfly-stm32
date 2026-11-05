# 第三方组件

- `firmware/Drivers/STM32G0xx_HAL_Driver`：STMicroelectronics HAL，保留目录内 `LICENSE.txt` 及源码声明。
- `firmware/Drivers/CMSIS/Include`：Arm CMSIS，许可证见 `firmware/Drivers/CMSIS/LICENSE.txt`。
- `firmware/Drivers/CMSIS/Device/ST/STM32G0xx`：ST 设备支持，保留该目录的许可证。
- `firmware/MDK-ARM/startup_stm32g031xx.s`、CubeMX 生成的 `Core` 文件：按原文件声明使用。
- `Core/Src/motor_driver.c`、`Core/Inc/motor_driver.h` 及原创应用逻辑适用仓库 MIT 许可证；该许可不替代第三方文件的许可证。

仅收录当前工程需要的 HAL、CMSIS 核心及 STM32G0 设备目录，未收录未使用的 CMSIS DSP/NN 示例、IDE 用户设置、J-Link 日志和编译产物。

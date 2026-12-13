# 基于复旦微 FM33LC04X 的双路温度采集

用复旦微 FM33LC04X 读取两枚敏源 T117Z 数字温度传感器。两枚传感器使用相同的 7 位地址 `0x40`，各接一组独立的 GPIO 软件 I²C。每轮测出两个温度后，经 UART0 输出给电脑观察。

## 双路 I²C 接线示意

```mermaid
flowchart LR
  T1["T117Z 通道 1（0x40）"] <-->|"SDA PA7 · SCL PA8"| MCU["复旦微 FM33LC04X"]
  T2["T117Z 通道 2（0x40）"] <-->|"SDA PA9 · SCL PA10"| MCU
  MCU -->|"UART0 TX · PA14"| PC["电脑串口助手"]
```

图中标出通信信号。I²C 的 SDA、SCL 采用开漏配置和外部上拉，T117Z 的 ADDR 接地对应地址 `0x40`。固件依次对两路触发单次转换，读取两个温度字节和一个 CRC 字节，校验后换算成摄氏度。 [T117 系列资料](https://www.mysentech.com/productinfo/5962243.html)

## 历史串口记录

<p align="center">
  <a href="media/dual-channel-serial.jpg"><img src="media/dual-channel-serial.jpg" alt="串口助手中的两路 T117Z 温度记录，Temperature1 由 26.1°C 升至 29.5°C，Temperature2 最高 28.9°C" width="850"></a>
</p>

截图中的第一路读数由 26.1°C 升至 29.5°C，第二路由 26.5°C 升至 28.9°C，随后回落至 28.5°C。

## 代码与构建

| 入口 | 内容 |
| --- | --- |
| [main.c](Src/main.c) | 初始化、依次采样两路，约每秒输出一组读数 |
| [I2CTest.c](Src/I2CTest.c) | GPIO 软件 I²C、T117Z 单次测温、CRC-8 校验和温度换算 |
| [mf_config.c](MF-config/Src/mf_config.c) | 两路 GPIO 初始化和 UART0 的设置 |
| [UART0.uvprojx](MDK-ARM/UART0.uvprojx) | Keil 工程，目标 `FM33LC04X` |

用 Keil MDK 打开工程，选择 `UART0` 目标，使用 ARM Compiler 5 和 FMSH FM33LC0XX 设备包构建。UART0 的项目配置为 115200、8 数据位、偶校验和 1 停止位。 [Arm Keil 器件资料](https://www.keil.arm.com/devices/fmsh-fm33lc04x/features/)

本次发布将 T117Z 的 16 位补码按有符号值换算，计算式为 `有符号原始值 / 256 + 25`。例如寄存器值 `0xFB00` 应解出 20°C。 [T117 数据手册 §9.1](https://www.isweek.com/Uploads/20240703/6685040109654.pdf#page=8)

## 本次验证

- Keil ARM Compiler 5.06 构建通过，零错误、零警告。
- 对实际采温函数做 Cortex-M0 离线仿真，7 组原始温度值和 1 组模拟读取失败用例均通过。样例覆盖零点 25°C、低于 25°C 的数值和补码边界。
- 截图是原工程调试时的串口记录。本次发布的换算修正未重新上板测量。

第三方组件保留源文件的版权声明。[复旦微 SDK 的 Mulan PSL v2](licenses/MulanPSL-2.0.txt) · [ARM CMSIS 的 Apache 2.0 文本](licenses/Apache-2.0.txt)。CMSIS 中按 BSD 条款发布的文件保留各自的文件头。

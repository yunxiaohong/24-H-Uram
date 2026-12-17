# SmartCar_F103 工程 README

本文档按工程当前实际文件整理：`SmartCar_F103.ioc`、`Core/Inc/main.h`、`Core/Src/gpio.c`、`Core/Src/tim.c`、`Core/Src/adc.c`、`Core/Src/i2c.c`、`Core/Src/usart.c`、`Core/Src/main.c`、`Core/Src/stm32f1xx_it.c`、`Makefile`、`STM32F103xx_FLASH.ld` 以及根目录的 OpenOCD/VS Code 配置。除特别标注“示例”或“待用户添加”的内容外，数值均与生成代码一致。

## 1. 工程简介

- **芯片**：STM32F103C8T6，LQFP48 封装（`.ioc`：`Mcu.CPN=STM32F103C8T6`、`Mcu.Name=STM32F103C(8-B)Tx`、`Mcu.Package=LQFP48`），Cortex-M3 内核。
- **存储资源**：链接脚本为 64 KB Flash（起始 `0x08000000`）和 20 KB RAM（起始 `0x20000000`）。
- **驱动与工程格式**：STM32 HAL 驱动；CubeMX 工程配置 `ProjectManager.FirmwarePackage=STM32Cube FW_F1 V1.8.7`。
- **生成来源**：STM32CubeMX **6.18.1**（`MxCube.Version=6.18.1`、`MxDb.Version=DB.6.0.181`）命令行生成；`TargetToolchain=Makefile`，`CoupleFile=true`（每外设独立生成 `.c/.h`），`KeepUserCode=true`，`MainLocation=Core/Src`（Advanced 结构）。
- **当前包含的配置**：GPIO、ADC1、I2C1、I2C2、TIM1、TIM2、TIM3、TIM4、USART1、NVIC、RCC、SYS（Debug=Serial Wire，Timebase=SysTick）。
- **代码状态**：当前是 CubeMX 生成的**初始化骨架**，`main()` 初始化完成后进入空循环；没有应用层控制逻辑，也没有调用外设启动函数（详见第 7 节）。用户代码应放在 `USER CODE BEGIN/END` 区间内，重新生成时会保留。
- **工程根目录还包含**：STM32 for VSCode 扩展相关的 `openocd.cfg`、`.stm32env`、`STM32Make.make`、`STM32-for-VSCode.config.yaml`、`.vscode/`。这些不是 CubeMX 生成的源码，也不改变 CubeMX 根 `Makefile` 的构建方式；详见第 2、8 节。

## 2. 目录结构

```text
D:\Code\电赛24H\SmartCar_F103\
├─ Core\
│  ├─ Inc\                  # 头文件（逐文件说明见下表）
│  └─ Src\                  # 源文件（逐文件说明见下表）
├─ Drivers\
│  ├─ STM32F1xx_HAL_Driver\ # STM32F1 HAL 驱动（Inc/、Src/）
│  └─ CMSIS\                # CMSIS 头文件与 STM32F1 设备头文件
├─ build\                   # Makefile 构建输出（当前还含 build\debug\）
├─ .git\                    # Git 版本控制元数据（如已初始化仓库；不参与构建）
├─ .vscode\                 # VS Code IntelliSense、任务、调试配置
├─ Makefile                 # CubeMX 生成的 GNU Make 构建文件
├─ STM32F103xx_FLASH.ld     # 链接脚本
├─ startup_stm32f103xb.s    # GNU 汇编启动文件
├─ SmartCar_F103.ioc        # CubeMX 工程配置（配置的源文件/依据）
├─ .mxproject               # CubeMX 上次生成记录（自动生成，勿手改）
├─ openocd.cfg              # STM32 for VSCode 的 OpenOCD 配置（ST-Link + stm32f1x）
├─ .stm32env                # VS Code/STM32Make.make 使用的工具路径
├─ STM32Make.make           # STM32 for VSCode 生成的另一份构建 makefile
├─ STM32-for-VSCode.config.yaml # STM32 for VSCode 扩展工程配置
└─ README.md
```

### 2.1 `Core/Inc`（全部 8 个文件）

| 文件 | 作用 |
|---|---|
| `main.h` | 公共 HAL 头文件包含、`Error_Handler()` 声明、全部引脚 User Label 宏（如 `LED1_Pin` / `LED1_GPIO_Port`），以及 `MPU_INT_EXTI_IRQn`（定义为 `EXTI9_5_IRQn`）。 |
| `gpio.h` | `MX_GPIO_Init()` 原型。 |
| `adc.h` | `MX_ADC1_Init()` 原型、`hadc1` 外部声明。 |
| `i2c.h` | `MX_I2C1_Init()`、`MX_I2C2_Init()` 原型及 `hi2c1`、`hi2c2` 外部声明。 |
| `tim.h` | `MX_TIM1_Init()`～`MX_TIM4_Init()` 原型、`htim1`～`htim4` 外部声明等。 |
| `usart.h` | `MX_USART1_UART_Init()` 原型、`huart1` 外部声明。 |
| `stm32f1xx_it.h` | 中断服务函数原型。 |
| `stm32f1xx_hal_conf.h` | HAL 模块开关及系统参数；其中 `HSE_VALUE=8000000U`、`HSE_STARTUP_TIMEOUT=100U`、`TICK_INT_PRIORITY=15U`、`PREFETCH_ENABLE=1U`。 |

### 2.2 `Core/Src`（全部 11 个文件）

| 文件 | 作用 |
|---|---|
| `main.c` | 程序入口 `main()`：`HAL_Init()` → `SystemClock_Config()` → 各 `MX_*_Init()` → 空 `while (1)`；包含 `SystemClock_Config()` 和 `Error_Handler()`。目前 `USER CODE BEGIN 2/3/4` 均为空。 |
| `gpio.c` | `MX_GPIO_Init()`：使能 GPIOC/GPIOD/GPIOA/GPIOB 时钟，设置输出初始电平，配置 LED、按键、电机方向、STBY、MPU_INT EXTI，并使能 `EXTI9_5_IRQn`。 |
| `adc.c` | `MX_ADC1_Init()`：ADC1 单次软件触发、IN8、右对齐、239.5 周期采样；`HAL_ADC_MspInit()` 使能 ADC1 时钟并把 PB0 配为模拟输入。 |
| `i2c.c` | `MX_I2C1_Init()`、`MX_I2C2_Init()`：400 kHz、7-bit、Fast Mode 参数；MSP 初始化分别配置 PB6/PB7、PB10/PB11 为 AF 开漏并开启 I2C 时钟。 |
| `tim.c` | `MX_TIM1_Init()`（5 ms/200 Hz 基础时基）、`MX_TIM2_Init()`、`MX_TIM3_Init()`（编码器接口）、`MX_TIM4_Init()`（CH3/CH4 PWM）；还包含 TIM 的 MSP 初始化（时钟、PA0/PA1、PA6/PA7 编码器输入、PB8/PB9 PWM 复用、TIM1 更新中断 NVIC）。 |
| `usart.c` | `MX_USART1_UART_Init()`：115200、8N1、收发、无流控、16 倍过采样；MSP 配置 PA9/PA10、USART1 时钟并使能 `USART1_IRQn`。 |
| `stm32f1xx_it.c` | 中断服务例程：Cortex-M3 异常、`SysTick_Handler`（调用 `HAL_IncTick`）、`EXTI9_5_IRQHandler`、`TIM1_UP_IRQHandler`、`USART1_IRQHandler`。 |
| `stm32f1xx_hal_msp.c` | 全局 `HAL_MspInit()`：使能 AFIO/PWR 时钟，调用 `__HAL_AFIO_REMAP_SWJ_NOJTAG()`（关闭 JTAG-DP、保留 SW-DP，供 Serial Wire 调试）；其余 MSP 逻辑在外设各自的 `.c` 中。 |
| `system_stm32f1xx.c` | CMSIS Cortex-M3 系统初始化文件（`SystemCoreClock` 更新、系统启动基础设置）。 |
| `sysmem.c` | newlib-nano 的堆内存分配实现（`_sbrk` 等）。 |
| `syscalls.c` | newlib-nano 的最小系统调用桩（`_read`、`_write`、`_close` 等），本工程链接 `-lnosys` 时提供所需桩。 |

### 2.3 `Drivers`、`build` 及其他根目录项

- **`Drivers/STM32F1xx_HAL_Driver/`**：CubeMX 从 `STM32Cube_FW_F1_V1.8.7` 复制的 HAL 驱动（`Inc/`、`Src/`）。根 `Makefile` 的 `C_SOURCES` 只编译其中实际列出的 HAL 源文件（如 `stm32f1xx_hal.c`、`stm32f1xx_hal_rcc.c`、`stm32f1xx_hal_gpio.c`、`stm32f1xx_hal_tim.c`、`stm32f1xx_hal_adc.c`、`stm32f1xx_hal_i2c.c`、`stm32f1xx_hal_uart.c` 等）。
- **`Drivers/CMSIS/`**：CMSIS 核心头文件及 `Device/ST/STM32F1xx/Include` 下的器件头文件（`stm32f103xb.h` 等）。
- **`build/`**：根 `Makefile` 的输出目录：`SmartCar_F103.elf`、`.hex`、`.bin`、`.map`，以及 `.o`、`.d`、`.lst` 中间文件。当前 `build/` 下还有 `debug/` 子目录（含 `SmartCar_F103.elf`、`.hex`、`.bin`），`.vscode/launch.json` 的 `executable` 指向 `./build/debug/SmartCar_F103.elf`。
- **`Makefile`**：CubeMX 生成的 GNU Makefile，目标 `all` 生成 ELF/HEX/BIN；`DEBUG=1`、`OPT=-Og`；链接 `-lnosys -lc -lm`、`-specs=nano.specs`、`-T STM32F103xx_FLASH.ld`。构建方法见第 3 节。
- **`STM32F103xx_FLASH.ld`**：GNU ld 链接脚本。`FLASH` 区域 `ORIGIN = 0x08000000, LENGTH = 64K`；`RAM` 区域 `ORIGIN = 0x20000000, LENGTH = 20K`；`_Min_Heap_Size = 0x200`、`_Min_Stack_Size = 0x400`。
- **`startup_stm32f103xb.s`**：GNU 汇编启动文件，包含向量表、`Reset_Handler`、`Default_Handler` 等，位于工程根目录，由 `Makefile` 的 `ASM_SOURCES` 编译链接。
- **`SmartCar_F103.ioc`**：CubeMX 工程配置文件，记录引脚复用、外设模式、参数、时钟、NVIC 和 Project Manager 设置；`TargetToolchain=Makefile`、`MainLocation=Core/Src`、`KeepUserCode=true`。重新生成前请先备份/审阅此文件。
- **`.mxproject`**：CubeMX 生成记录（记录上次生成的头文件、源文件、库文件等），由 CubeMX 自动维护，不建议手工修改。
- **VS Code / 调试相关文件**：`openocd.cfg`、`.stm32env`、`STM32Make.make`、`STM32-for-VSCode.config.yaml`、`.vscode/`。它们服务于 STM32 for VSCode / Cortex-Debug，详见第 8 节；其中 **根 `Makefile` 仍是 CubeMX 生成的标准构建入口**，`STM32Make.make` 是扩展生成的另一份 makefile，不要混用。
- **`.git/`**：当前工程根目录存在 Git 版本控制元数据；它不属于编译/烧录内容，也不影响 `make` 或 CubeMX 生成。

## 3. 构建方法

### 3.1 依赖工具

在工程根目录执行 `make` 需要：

- `arm-none-eabi-gcc`（本机实测：`D:\ST\STM32CubeCLT_1.22.0\GNU-tools-for-STM32\bin\arm-none-eabi-gcc.exe`，`arm-none-eabi-gcc 14.3.1`）
- GNU make（本机实测：`D:\ST\STM32CubeCLT_1.22.0\Make\bin\make.exe`，GNU Make 4.4.1）
- `arm-none-eabi-objcopy`、`arm-none-eabi-size`（与 GCC 在同一 `bin` 目录）

以上路径是本机示例，可替换为自己安装的 STM32CubeCLT / GNU Arm 工具链路径。若工具不在 `PATH` 中，可在当前 PowerShell 会话临时加入（路径按本机实际修改）：

```powershell
$env:Path = "D:\ST\STM32CubeCLT_1.22.0\GNU-tools-for-STM32\bin;D:\ST\STM32CubeCLT_1.22.0\Make\bin;$env:Path"
```

根 `Makefile` 也支持 `make GCC_PATH=<含 arm-none-eabi-gcc 的 bin 目录>`（见 Makefile 的 `ifdef GCC_PATH` 分支）；使用前请确认路径指向正确。

### 3.2 常用命令

在工程根目录（`D:\Code\电赛24H\SmartCar_F103`）执行：

```powershell
make          # 默认目标 all：编译所有源文件，生成 ELF + HEX + BIN
make -j4      # 并行编译（可按 CPU 核数调整 -j 值）
make clean    # 清理构建目录
```

- `Makefile` 的 `all` 依赖 `build/SmartCar_F103.elf`、`build/SmartCar_F103.hex`、`build/SmartCar_F103.bin`。
- `make clean` 的配方为 `-rm -fR $(BUILD_DIR)`（`BUILD_DIR=build`）。本机 CubeCLT 的 `Make\bin` 中有 `rm.exe`/`sh.exe`；如果换到没有 `rm` 的 Windows 终端，`make clean` 可能提示找不到 `rm` 而未删除目录，此时手动删除 `build`（PowerShell：`Remove-Item -Recurse -Force build`）即可。
- 链接脚本固定使用根目录 `STM32F103xx_FLASH.ld`；启动文件固定为根目录 `startup_stm32f103xb.s`。

### 3.3 产物与含义

| 路径 | 含义 |
|---|---|
| `build/SmartCar_F103.elf` | 链接后的 ELF 可执行文件，含调试信息（`DEBUG=1` 时编译选项含 `-g -gdwarf-2`）；可供 GDB、OpenOCD、STM32CubeProgrammer 等使用。 |
| `build/SmartCar_F103.hex` | 由 ELF 转换得到的 Intel HEX，地址信息包含在文件中，适合 STM32CubeProgrammer 等烧录。 |
| `build/SmartCar_F103.bin` | 由 ELF 转换得到的原始二进制（`objcopy -O binary -S`），不含地址信息；写入 Flash 时需指定起始地址 `0x08000000`。 |
| `build/SmartCar_F103.map` | 链接器生成的映射文件（`-Wl,-Map=...`），列出各段、符号和内存占用，便于排查链接/空间问题。 |
| `build/*.o`、`*.d`、`*.lst` | 编译中间文件、依赖文件和汇编列表（`-Wa,-a,-ad,-alms=...`）。 |

### 3.4 近期一次实测 size 数据

编写本 README 时（2026-12-17），对当前已有的 `build/SmartCar_F103.elf`（文件时间戳 2026-12-17 12:03:15）执行 `arm-none-eabi-size build/SmartCar_F103.elf`，读数为：

```text
   text    data     bss     dec     hex filename
  10140      12    2148   12300    300c build/SmartCar_F103.elf
```

即 `.text=10140` 字节、`.data=12` 字节、`.bss=2148` 字节。该数据是**该次构建**的结果；修改源码、编译选项或 CubeMX 配置后数值会变化，应以重新执行 `arm-none-eabi-size` 的结果为准。当前 `build/debug/SmartCar_F103.elf` 的 `text/data/bss` 读数与上表相同。

### 3.5 VS Code 扩展构建（可选，非根 Makefile 路径）

工程根目录另有 STM32 for VSCode 扩展生成的 `STM32Make.make`、`.stm32env`、`STM32-for-VSCode.config.yaml` 和 `.vscode/` 配置。`.vscode/tasks.json` 定义的任务标签为 `Build STM`、`Build Clean STM`、`Flash STM`，命令分别为扩展命令 `${command:stm32-for-vscode.build}`、`${command:stm32-for-vscode.cleanBuild}`、`${command:stm32-for-vscode.flash}`。使用它们需要安装并启用 STM32 for VSCode 扩展。日常命令行构建请以第 3.2 节的根 `Makefile` 为准。

## 4. 引脚分配表

以下按 `.ioc`、`Core/Inc/main.h`、`Core/Src/gpio.c`、`Core/Src/tim.c`、`Core/Src/adc.c`、`Core/Src/i2c.c`、`Core/Src/usart.c` 整理。“初始电平”仅对 GPIO 输出有效；速度“不适用”表示该模式未使用 GPIO 输出速度。`—` 表示未设置 User Label。

| 引脚 | User Label | CubeMX 模式 | 用途 | 电气属性（初始电平、上下拉、速度） |
|---|---|---|---|---|
| PC13（`PC13-TAMPER-RTC`） | `LED1` | `GPIO_Output` | 状态灯 1（硬件设计为低电平点亮） | 推挽；初始 `High`（灭）；无上下拉；`Low` |
| PA12 | `LED2` | `GPIO_Output` | 状态灯 2 | 推挽；初始 `High`；无上下拉；`Low` |
| PA2 | `KEY1` | `GPIO_Input` | 按键 1 | 输入；内部 `Pull-up`；速度不适用 |
| PA3 | `KEY2` | `GPIO_Input` | 按键 2 | 输入；内部 `Pull-up`；速度不适用 |
| PA4 | `KEY3` | `GPIO_Input` | 按键 3 | 输入；内部 `Pull-up`；速度不适用 |
| PA5 | `KEY4` | `GPIO_Input` | 按键 4 | 输入；内部 `Pull-up`；速度不适用 |
| PB12 | `MOTOR_AIN1` | `GPIO_Output` | TB6612 AIN1（电机 A 方向 1） | 推挽；初始 `Low`；无上下拉；`Medium` |
| PB13 | `MOTOR_AIN2` | `GPIO_Output` | TB6612 AIN2（电机 A 方向 2） | 推挽；初始 `Low`；无上下拉；`Medium` |
| PB14 | `MOTOR_BIN1` | `GPIO_Output` | TB6612 BIN1（电机 B 方向 1） | 推挽；初始 `Low`；无上下拉；`Medium` |
| PB15 | `MOTOR_BIN2` | `GPIO_Output` | TB6612 BIN2（电机 B 方向 2） | 推挽；初始 `Low`；无上下拉；`Medium` |
| PA8 | `MOTOR_STBY` | `GPIO_Output` | TB6612 STBY（待机控制） | 推挽；初始 `Low`；无上下拉；`Low` |
| PB5 | `MPU_INT` | `GPIO_EXTI5` | MPU6050 中断输入 | EXTI 上升沿（`GPIO_MODE_IT_RISING`）；内部 `Pull-down`；速度不适用；`EXTI9_5_IRQn` 已使能 |
| PA0（`PA0-WKUP`） | `ENC1_A` | `TIM2_CH1` | 编码器 1 A 相 | 复用输入（MSP 中 `GPIO_MODE_INPUT`）；无上下拉；速度不适用 |
| PA1 | `ENC1_B` | `TIM2_CH2` | 编码器 1 B 相 | 复用输入；无上下拉；速度不适用 |
| PA6 | `ENC2_A` | `TIM3_CH1` | 编码器 2 A 相 | 复用输入；无上下拉；速度不适用 |
| PA7 | `ENC2_B` | `TIM3_CH2` | 编码器 2 B 相 | 复用输入；无上下拉；速度不适用 |
| PB8 | `MOTOR_PWMA` | `TIM4_CH3` | 电机 A PWM | AF 推挽；无上下拉；`Low`；初始 `Pulse=0`（TIM4 CH3 CCR=0） |
| PB9 | `MOTOR_PWMB` | `TIM4_CH4` | 电机 B PWM | AF 推挽；无上下拉；`Low`；初始 `Pulse=0`（TIM4 CH4 CCR=0） |
| PB0 | `VBAT_ADC` | `ADC1_IN8` | 电池电压采样 | 模拟输入；无上下拉；速度不适用 |
| PB6 | `OLED_SCL` | `I2C1_SCL` | OLED I2C 时钟 | AF 开漏；无内部上下拉；`High` |
| PB7 | `OLED_SDA` | `I2C1_SDA` | OLED I2C 数据 | AF 开漏；无内部上下拉；`High` |
| PB10 | `SENS_SCL` | `I2C2_SCL` | 传感器 I2C 时钟 | AF 开漏；无内部上下拉；`High` |
| PB11 | `SENS_SDA` | `I2C2_SDA` | 传感器 I2C 数据 | AF 开漏；无内部上下拉；`High` |
| PA9 | `BT_TX` | `USART1_TX` | 蓝牙串口发送 | AF 推挽；无上下拉；`High` |
| PA10 | `BT_RX` | `USART1_RX` | 蓝牙串口接收 | 输入；无上下拉；速度不适用 |
| PA13 | — | `SYS_JTMS-SWDIO` | SWDIO 调试数据 | Serial Wire 复用；上下拉/速度未单独配置 |
| PA14 | — | `SYS_JTCK-SWCLK` | SWCLK 调试时钟 | Serial Wire 复用；上下拉/速度未单独配置 |
| PD0（`PD0-OSC_IN`） | — | `RCC_OSC_IN` | HSE 8 MHz 晶振输入 | HSE 外部振荡器；上下拉/速度不适用 |
| PD1（`PD1-OSC_OUT`） | — | `RCC_OSC_OUT` | HSE 8 MHz 晶振输出 | HSE 外部振荡器；上下拉/速度不适用 |

补充说明：

- 除 PA13/PA14、PD0/PD1 外，上表 User Label 在 `Core/Inc/main.h` 中生成 `<LABEL>_Pin` 与 `<LABEL>_GPIO_Port` 宏（如 `LED1_Pin`/`LED1_GPIO_Port`）；PB5 还生成 `MPU_INT_EXTI_IRQn`（即 `EXTI9_5_IRQn`）。
- 输出初始电平在 `MX_GPIO_Init()` 配置前通过 `HAL_GPIO_WritePin()` 设置：LED1/LED2 为 `GPIO_PIN_SET`，电机方向与 STBY 为 `GPIO_PIN_RESET`（`Core/Src/gpio.c:53-63`）。
- `GPIO_EXTI5` 在 `.ioc` 中保存为内部信号名 `GPXTI5`；生成代码中对应 `GPIO_MODE_IT_RISING`、`GPIO_PULLDOWN`，并使能 `EXTI9_5_IRQn`（`Core/Src/gpio.c:92-100`）。
- I2C、USART、TIM4 的 AF 模式、速度来自各自的 MSP 初始化函数（`i2c.c`、`usart.c`、`tim.c`），不是 `MX_GPIO_Init()`。其中 TIM4 的 PB8/PB9 速度为 `GPIO_SPEED_FREQ_LOW`；编码器 PA0/PA1/PA6/PA7 配置为 `GPIO_MODE_INPUT`、`GPIO_NOPULL`。
- `PA13/PA14` 由 SYS 的 Serial Wire 模式占用；`HAL_MspInit()` 调用 `__HAL_AFIO_REMAP_SWJ_NOJTAG()` 释放 JTAG 引脚。工程未使用 PA15/PB3/PB4。

## 5. 时钟树

时钟配置在 `Core/Src/main.c` 的 `SystemClock_Config()`；HSE 标称值 `HSE_VALUE=8000000U` 在 `Core/Inc/stm32f1xx_hal_conf.h` 中定义。

```text
HSE 8 MHz (PD0/PD1, HSE-External-Oscillator)
  │  HSEPredivValue = RCC_HSE_PREDIV_DIV1  (/1)
  ▼
8 MHz ──► PLL (PLLSource = RCC_PLLSOURCE_HSE, PLLMUL = RCC_PLL_MUL9, ×9)
  │
  ▼
PLLCLK = 72 MHz ──► SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK ──► SYSCLK = 72 MHz
  │
  ├─ AHBCLKDivider = RCC_SYSCLK_DIV1    (/1) ──► HCLK = 72 MHz
  │    ├─ APB1CLKDivider = RCC_HCLK_DIV2 (/2) ──► PCLK1 = 36 MHz
  │    │      └─ APB1 定时器时钟 ×2（APB1 分频不为 /1）──► TIM2/TIM3/TIM4 = 72 MHz
  │    └─ APB2CLKDivider = RCC_HCLK_DIV1 (/1) ──► PCLK2 = 72 MHz
  │           ├─ APB2 定时器时钟 ──► TIM1 = 72 MHz
  │           └─ ADC Prescaler = RCC_ADCPCLK2_DIV6 (/6) ──► ADCCLK = 12 MHz
  └─ Cortex System Timer / SysTick = HCLK /1 = 72 MHz
```

- 生成代码中 `RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE`、`HSEState = RCC_HSE_ON`、`HSEPredivValue = RCC_HSE_PREDIV_DIV1`、`PLL.PLLState = RCC_PLL_ON`、`PLL.PLLSource = RCC_PLLSOURCE_HSE`、`PLL.PLLMUL = RCC_PLL_MUL9`。
- 生成代码中 `HSIState = RCC_HSI_ON`（HSI 保持开启），但 PLL 源与 SYSCLK 均选择 HSE/PLLCLK；**LSE 未使能，MCO 未启用**。
- `HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2)`，Flash 等待周期为 2。
- ADC 时钟由 `HAL_RCCEx_PeriphCLKConfig()` 选择 `RCC_PERIPHCLK_ADC` + `RCC_ADCPCLK2_DIV6`。
- `.ioc` 中对应的派生值为：`RCC.SYSCLKFreq_VALUE=72000000`、`RCC.HCLKFreq_Value=72000000`、`RCC.APB1Freq_Value=36000000`、`RCC.APB1TimFreq_Value=72000000`、`RCC.APB2Freq_Value=72000000`、`RCC.ADCFreqValue=12000000`。
- 时基为 SysTick（`VP_SYS_VS_Systick`）；`stm32f1xx_hal_conf.h` 中 `TICK_INT_PRIORITY=15U`（最低优先级）。

换算公式（修改时钟参数时可用）：

```text
f_PLLCLK   = f_HSE / HSE_PREDIV × PLLMUL
f_SYSCLK   = f_PLLCLK（选择 PLLCLK 时）
f_HCLK     = f_SYSCLK / AHB_prescaler
f_PCLK1    = f_HCLK / APB1_prescaler
f_PCLK2    = f_HCLK / APB2_prescaler
f_ADC      = f_PCLK2 / ADC_prescaler
APB1 定时器时钟 = f_PCLK1 × (APB1_prescaler == 1 ? 1 : 2)
APB2 定时器时钟 = f_PCLK2 × (APB2_prescaler == 1 ? 1 : 2)
```

当前值：`f_HCLK = 72/1 = 72 MHz`；`f_PCLK1 = 72/2 = 36 MHz`，APB1 定时器 = `36×2 = 72 MHz`；`f_PCLK2 = 72/1 = 72 MHz`，APB2 定时器 = `72 MHz`；`f_ADC = 72/6 = 12 MHz`。

## 6. 外设参数汇总

### 6.1 通用定时器公式

```text
更新事件频率：f_update = f_TIM_CLK / ((PSC + 1) × (ARR + 1) × (RCR + 1))
更新事件周期：T_update = 1 / f_update
PWM 频率：    f_PWM    = f_TIM_CLK / ((PSC + 1) × (ARR + 1))
PWM 占空比（PWM mode 1、CH Polarity=High）：Duty = CCR / (ARR + 1) × 100%
```

- `PSC`、`ARR`、`RCR` 都是寄存器里的原始值（CubeMX 的 Prescaler / Counter Period / Repetition Counter 输入框），所以分母用 `PSC+1`、`ARR+1`、`RCR+1`。
- 普通定时器 TIM4 没有 RCR（可视为 RCR=0，额外乘数 1）；TIM1 有 RCR，生成值为 0。
- 修改 PWM 占空比时，`Pulse` 就是 CCR 初值；运行期可在启动对应 PWM 通道后用 `__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, value)` 修改（以 HAL 实际 API 与启动状态为准）。

### 6.2 TIM2 / TIM3：双路编码器接口

| 项目 | TIM2 | TIM3 |
|---|---|---|
| 模式 | Combined Channels = Encoder Mode | 同左 |
| Encoder Mode | `TIM_ENCODERMODE_TI12`（TI1 and TI2） | 同左 |
| PSC | `0` | `0` |
| ARR（Period） | `65535` | `65535` |
| Counter Mode | `TIM_COUNTERMODE_UP` | 同左 |
| Clock Division | `TIM_CLOCKDIVISION_DIV1`（No Division） | 同左 |
| Auto-reload preload | `TIM_AUTORELOAD_PRELOAD_ENABLE` | 同左 |
| IC1 / IC2 Polarity | `TIM_ICPOLARITY_RISING` | 同左 |
| IC1 / IC2 Selection | `TIM_ICSELECTION_DIRECTTI` | 同左 |
| IC1 / IC2 Prescaler | `TIM_ICPSC_DIV1`（No division） | 同左 |
| IC1 / IC2 Input Filter | `10` | `10` |
| 引脚（CH1 / CH2） | PA0 / `ENC1_A`、PA1 / `ENC1_B` | PA6 / `ENC2_A`、PA7 / `ENC2_B` |
| GPIO 电气属性 | 复用输入、`GPIO_NOPULL` | 复用输入、`GPIO_NOPULL` |

说明：Encoder Mode TI1 and TI2 对 TI1、TI2 的边沿计数，即正交编码器每周期 4 个计数（4 倍频）；PSC=0 表示不再对计数时钟分频，ARR=65535 为 16 位满量程回绕值。该模式不使用内部时钟做定时，因此第 6.1 节的 `f_update` 公式不用于计算编码器计数率；计数由外部 A/B 相边沿驱动。

### 6.3 TIM4：CH3 / CH4 双路 PWM

| 参数 | 值 |
|---|---|
| Clock Source | Internal Clock（TIM4 属 APB1 定时器，时钟 72 MHz） |
| Counter Mode | Up（`TIM_COUNTERMODE_UP`） |
| PSC | `0` |
| ARR（Counter Period） | `3599` |
| Auto-reload preload | `TIM_AUTORELOAD_PRELOAD_ENABLE` |
| 通道 | CH3 = PB8 / `MOTOR_PWMA`；CH4 = PB9 / `MOTOR_PWMB` |
| OCMode | `TIM_OCMODE_PWM1`（PWM mode 1） |
| Pulse（CCR 初值） | `0`（CH3、CH4 均为 0） |
| CH Polarity | `TIM_OCPOLARITY_HIGH` |
| Output compare preload | Enable（见下方说明） |
| OCFastMode | `TIM_OCFAST_DISABLE`（未启用快速模式） |
| 引脚复用/速度 | AF 推挽、无上下拉、`Low` |

- 频率：`f_PWM = 72,000,000 / ((0 + 1) × (3599 + 1)) = 72,000,000 / 3600 = 20,000 Hz = 20 kHz`，周期 50 µs。
- 占空比：PWM mode 1 且高极性有效时，`Duty = Pulse / (3599 + 1) × 100%`。初始 `Pulse=0` 对应 0% 占空比；例如 `Pulse=1800` 为 50%，`Pulse=3599` 为 99.97%（一般最大可写至 ARR）。需要改频率时保持 `(PSC+1)(ARR+1) = 3600` 即可维持 20 kHz（在 72 MHz 时钟下），例如 PSC=0/ARR=3599 或 PSC=1/ARR=1799。
- **Output compare preload 说明**：STM32F1 的 `TIM_OC_InitTypeDef` 没有单独的 `OCPreload` 字段，`tim.c` 中不会出现 `sConfigOC.OCPreload = ...` 赋值；但 `HAL_TIM_PWM_ConfigChannel()` 对 PWM 模式会无条件置位 `TIM_CCMR2_OC3PE` 和 `TIM_CCMR2_OC4PE`（见 `Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_tim.c` 的 `HAL_TIM_PWM_ConfigChannel`，约 4278 / 4295 行）。因此实际寄存器预装载已启用；CubeMX 的 `OC3Preload_PWM/OC4Preload_PWM` 默认值即 `ENABLE`。
- `tim.c` 中 `HAL_TIM_PWM_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_3)` 与 `TIM_CHANNEL_4` 分别配置两个通道。

### 6.4 TIM1：5 ms / 200 Hz 时基

| 参数 | 值 |
|---|---|
| Clock Source | Internal Clock（TIM1 属 APB2 定时器，时钟 72 MHz） |
| Counter Mode | Up（`TIM_COUNTERMODE_UP`） |
| PSC | `71` |
| ARR（Counter Period） | `4999` |
| Repetition Counter（RCR） | `0` |
| Clock Division | `TIM_CLOCKDIVISION_DIV1` |
| Auto-reload preload | `TIM_AUTORELOAD_PRELOAD_ENABLE` |
| 通道 | 无输出通道；仅作为内部时基 |
| NVIC | `TIM1_UP_IRQn` 已使能（优先级 0） |

- 频率：`f_update = 72,000,000 / ((71 + 1) × (4999 + 1) × (0 + 1)) = 72,000,000 / 360,000 = 200 Hz`。
- 周期：`T_update = 1 / 200 Hz = 0.005 s = 5 ms`。
- 计数器时钟：`72 MHz / (71+1) = 1 MHz`；每 5000 个计数产生一次更新事件。
- 生成代码只配置了 TIM1 与 NVIC，**没有调用 `HAL_TIM_Base_Start_IT(&htim1)`**；需要时在用户代码中启动（见第 7 节）。

### 6.5 ADC1：PB0 / IN8 电池电压采样

| 参数 | 值 |
|---|---|
| Instance / Channel | `ADC1`，`ADC_CHANNEL_8`（PB0 / `VBAT_ADC`） |
| Scan Conversion Mode | `ADC_SCAN_DISABLE`（Disabled） |
| Continuous Conversion Mode | `DISABLE` |
| Discontinuous Conversion Mode | `DISABLE` |
| Number Of Conversion | `1` |
| External Trigger | `ADC_SOFTWARE_START`（软件触发） |
| Data Alignment | `ADC_DATAALIGN_RIGHT`（右对齐） |
| Rank 1 | `ADC_REGULAR_RANK_1`，Channel 8 |
| Sampling Time | `ADC_SAMPLETIME_239CYCLES_5`（239.5 周期） |
| ADC Clock | 12 MHz（PCLK2 72 MHz /6） |

- 生成代码中的关键行：`hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE`、`ContinuousConvMode = DISABLE`、`DiscontinuousConvMode = DISABLE`、`ExternalTrigConv = ADC_SOFTWARE_START`、`DataAlign = ADC_DATAALIGN_RIGHT`、`NbrOfConversion = 1`；通道 `Channel = ADC_CHANNEL_8`、`Rank = ADC_REGULAR_RANK_1`、`SamplingTime = ADC_SAMPLETIME_239CYCLES_5`。
- STM32F1 ADC 的转换时间公式（12 位逐次逼近）：`T_conv = (SamplingTime + 12.5) / f_ADC`。当前 `(239.5 + 12.5) / 12 MHz = 252 / 12 MHz = 21 µs`。若改变 ADCCLK 或采样时间，按此式重新计算；同时应保证 ADCCLK 不超过 F1 的 14 MHz 上限。
- 生成代码未调用 ADC 校准或转换启动函数；上电校准和启动需由用户代码完成（见第 7 节）。

### 6.6 I2C1 / I2C2：OLED 与传感器总线

| 参数 | I2C1 | I2C2 |
|---|---|---|
| Pins | PB6 = SCL / `OLED_SCL`，PB7 = SDA / `OLED_SDA` | PB10 = SCL / `SENS_SCL`，PB11 = SDA / `SENS_SDA` |
| 模式 | I2C；`.ioc`：`I2C_Mode=I2C_Fast` | 同左 |
| Clock Speed | `400000` Hz（400 kHz，Fast Mode） | `400000` Hz |
| Fast Mode Duty Cycle | `I2C_DUTYCYCLE_2`（Tlow/Thigh = 2） | 同左 |
| Addressing Mode | `I2C_ADDRESSINGMODE_7BIT`（7-bit） | 同左 |
| Clock No Stretch Mode | `I2C_NOSTRETCH_DISABLE`（Disabled） | 同左 |
| Dual Address Mode | `I2C_DUALADDRESS_DISABLE` | 同左 |
| General Call Mode | `I2C_GENERALCALL_DISABLE` | 同左 |
| OwnAddress1 / OwnAddress2 | `0` / `0` | `0` / `0` |
| GPIO | AF 开漏、无内部上下拉、`High` 速度 | 同左 |

- 生成代码中 `hi2c1/hi2c2.Init.ClockSpeed = 400000`、`DutyCycle = I2C_DUTYCYCLE_2`、`AddressingMode = I2C_ADDRESSINGMODE_7BIT`、`NoStretchMode = I2C_NOSTRETCH_DISABLE`。
- I2C 引脚为开漏复用；工程未启用内部上拉。实际总线的外部上拉电阻属于硬件设计，不在 CubeMX 配置内。
- I2C 的 SCL 时钟由 PCLK1=36 MHz 经 I2C 外设 CCR 分频产生；HAL 在 `HAL_I2C_Init()` 中按 `ClockSpeed=400000` 计算时序。

### 6.7 USART1：蓝牙串口

| 参数 | 值 |
|---|---|
| Instance | `USART1`（APB2，PCLK2=72 MHz） |
| Pins | PA9 = TX / `BT_TX`，PA10 = RX / `BT_RX` |
| Mode | Asynchronous，`UART_MODE_TX_RX`（收发） |
| Baud Rate | `115200` bits/s |
| Word Length | `UART_WORDLENGTH_8B`（8 bits） |
| Parity | `UART_PARITY_NONE`（None） |
| Stop Bits | `UART_STOPBITS_1`（1） |
| Hardware Flow Control | `UART_HWCONTROL_NONE`（无流控） |
| Over Sampling | `UART_OVERSAMPLING_16`（16 倍过采样） |
| NVIC | `USART1_IRQn` 已使能（优先级 0） |

- 生成代码中 `huart1.Init` 的上述字段与表格一致；PA9 由 MSP 配为 AF 推挽、`High` 速度，PA10 配为输入、`NOPULL`。
- 波特率公式（16 倍过采样）：`USARTDIV = f_PCLK2 / (16 × Baud)`；当前 `72,000,000 / (16 × 115200) = 39.0625`，对应 BRR 的整数部分 39、小数部分 1/16（BRR = `0x271`）。修改波特率时保证 `f_PCLK2` 与 `Baud` 满足该式，HAL 会在 `HAL_UART_Init()` 中据此计算 BRR。
- 生成代码只使能了 USART1 的 NVIC 和 MSP/初始化，未调用 `HAL_UART_Receive_IT` / `HAL_UART_Transmit_IT` 等，详见第 7 节。

## 7. 中断与启动说明

### 7.1 实际使能的 NVIC 中断

`SmartCar_F103.ioc` 的 `NVIC.PriorityGroup=NVIC_PRIORITYGROUP_4`（4 位抢占优先级、0 位子优先级）。除 Cortex-M3 系统异常（NMI、HardFault、SysTick 等）外，实际使能的外设中断如下：

| 中断源 | IRQn | 生成的中断服务函数 | 函数内调用 | 抢占/子优先级 |
|---|---|---|---|---|
| TIM1 更新中断 | `TIM1_UP_IRQn` | `TIM1_UP_IRQHandler()`（`Core/Src/stm32f1xx_it.c:219-228`） | `HAL_TIM_IRQHandler(&htim1);` | 0 / 0 |
| USART1 全局中断 | `USART1_IRQn` | `USART1_IRQHandler()`（`Core/Src/stm32f1xx_it.c:233-242`） | `HAL_UART_IRQHandler(&huart1);` | 0 / 0 |
| EXTI line[9:5] | `EXTI9_5_IRQn` | `EXTI9_5_IRQHandler()`（`Core/Src/stm32f1xx_it.c:205-214`） | `HAL_GPIO_EXTI_IRQHandler(MPU_INT_Pin);` | 0 / 0 |
| SysTick（系统时基，非外设中断） | `SysTick_IRQn` | `SysTick_Handler()`（`Core/Src/stm32f1xx_it.c:184-193`） | `HAL_IncTick();` | 15 / 0 |

- 三路外设中断的优先级与使能分别在生成代码中设置：`gpio.c` 的 `HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0)` / `HAL_NVIC_EnableIRQ(EXTI9_5_IRQn)`；`tim.c` 的 `HAL_NVIC_SetPriority(TIM1_UP_IRQn, 0, 0)` / `HAL_NVIC_EnableIRQ(TIM1_UP_IRQn)`；`usart.c` 的 `HAL_NVIC_SetPriority(USART1_IRQn, 0, 0)` / `HAL_NVIC_EnableIRQ(USART1_IRQn)`。
- **`EXTI9_5_IRQn` 是为 PB5/`MPU_INT` 额外使能的**：原始配置文档把 PB5 的 MPU6050 INT 列为可选，并在“如使用硬件中断则勾选 EXTI line[9:5]”中说明。本工程配置了 `GPIO_EXTI5` 上升沿、Pull-down 并顺带使能了它的 NVIC 中断；如只需要 TIM1/USART1 两个中断，可在 CubeMX 中取消 EXTI9_5 后重新生成。
- `HAL_GPIO_EXTI_IRQHandler()` 会调用 HAL 的弱回调 `HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)`；用户若要在 PB5 中断里执行逻辑，需要在自己的用户代码区实现该回调（并判断 `GPIO_Pin == MPU_INT_Pin`）。

### 7.2 生成工程尚未调用的启动函数

当前 `main()` 只执行：

```text
HAL_Init();
SystemClock_Config();
MX_GPIO_Init();
MX_ADC1_Init();
MX_I2C1_Init();
MX_I2C2_Init();
MX_TIM1_Init();
MX_TIM2_Init();
MX_TIM3_Init();
MX_TIM4_Init();
MX_USART1_UART_Init();
while (1) { }
```

`Core/Src/main.c` 的 `USER CODE BEGIN 2`、`USER CODE BEGIN 3`、`USER CODE BEGIN 4` 目前均为空。对 `Core/Src/*.c` 的检索确认：**没有**调用 `HAL_TIM_Base_Start_IT`、`HAL_TIM_Base_Start`、`HAL_TIM_PWM_Start`、`HAL_TIM_Encoder_Start`、`HAL_UART_Receive_IT`、`HAL_UART_Transmit_IT`、`HAL_ADC_Start`、`HAL_ADCEx_Calibration_Start` 或 `HAL_GPIO_EXTI_Callback`。因此“已初始化/已使能 NVIC”不等于外设已经在运行，用户需要在 `USER CODE BEGIN` 区间内自行启动或发起相应外设操作。

例如，需要 5 ms 控制节拍时可加在 `main.c` 的 `USER CODE BEGIN 2`（初始化函数之后）：

```c
/* USER CODE BEGIN 2 */
HAL_TIM_Base_Start_IT(&htim1);              /* 启动 TIM1 并开启更新中断 */
/* USER CODE END 2 */
```

同样，按需在其他用户区启动其余外设（以下为示意，按实际应用选用）：

```c
HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);   /* MOTOR_PWMA */
HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_4);   /* MOTOR_PWMB */
HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);
HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);
```

- **TIM1 更新中断**：`HAL_TIM_Base_Start_IT(&htim1)` 会启动计数器并使能更新中断；回调通常在 `USER CODE BEGIN 4`/用户源文件中实现 `HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)`，由 `HAL_TIM_IRQHandler()` 分发。
- **TIM4 PWM**：`MX_TIM4_Init()` 只配置，不会输出波形；需调用 `HAL_TIM_PWM_Start()` 启动对应通道。
- **TIM2/TIM3 编码器**：需调用 `HAL_TIM_Encoder_Start()` 启动编码器计数。
- **USART1**：NVIC 已使能，但需通过 `HAL_UART_Receive_IT()` / `HAL_UART_Transmit_IT()`（或阻塞式 `HAL_UART_Receive` / `Transmit`）等 HAL API 启动收发；仅初始化不会自动接收/发送。
- **ADC1**：`MX_ADC1_Init()` 只配置 ADC；建议按 F1 要求先调用 `HAL_ADCEx_Calibration_Start(&hadc1)` 做上电校准，再用 `HAL_ADC_Start()` 或 `HAL_ADC_Start_IT()` 启动单次/中断转换。生成代码目前两者均未调用。
- **PB5/MPU_INT**：NVIC 与 EXTI 已配置，所以中断已具备触发条件；用户逻辑应放在 `HAL_GPIO_EXTI_Callback()` 中。

请把上述应用代码写在 CubeMX 的 `/* USER CODE BEGIN ... */` 与 `/* USER CODE END ... */` 之间（或独立用户文件中）；`.ioc` 已设置 `KeepUserCode=true`，重新生成时这些区间会被保留，而用户区外的生成代码会被覆盖。

## 8. 烧录与调试

### 8.1 调试接口

- 调试接口为 **SWD**：`PA13 = SYS_JTMS-SWDIO`，`PA14 = SYS_JTCK-SWCLK`；CubeMX 的 SYS Debug 模式为 `Serial Wire`。
- `Core/Src/stm32f1xx_hal_msp.c` 的 `HAL_MspInit()` 调用 `__HAL_AFIO_REMAP_SWJ_NOJTAG()`，关闭 JTAG-DP、保留 SW-DP，因此 PA15/PB3/PB4 不会被 JTAG 占用。
- 工程没有额外的调试串口或虚拟串口配置；USART1（PA9/PA10）是普通的 115200 异步串口。

### 8.2 工程已有的 OpenOCD / VS Code 配置（实际内容）

`openocd.cfg` 由 STM32 for VSCode 生成，内容为：

```tcl
#OpenOCD configuration file, generated by STM32 for VSCode

# Programmer, can be changed to several interfaces
# Standard will be the STLink interface as this is the standard for STM32 dev boards
source [find interface/stlink.cfg]

# The target MCU. This should match your board
source [find target/stm32f1x.cfg]
```

即当前配置假定使用 **ST-Link** 接口和 `stm32f1x` 目标；如果使用其他调试器，需要先把 `interface/stlink.cfg` 换成对应接口配置。

`.stm32env` 中实际的两条工具路径赋值为（路径是本机实际值，换机器时需修改）：

```make
ARM_GCC_PATH = D:\ST\STM32CubeCLT_1.22.0\GNU-tools-for-STM32\bin
OPENOCD = C:\Users\Lenovo\AppData\Local\Microsoft\WinGet\Packages\xpack-dev-tools.openocd-xpack_Microsoft.Winget.Source_8wekyb3d8bbwe\xpack-openocd-0.12.0-7\bin\openocd.EXE
```

- `STM32Make.make` 是 STM32 for VSCode 扩展生成的 makefile，会 `include .stm32env`，使用其中的 `ARM_GCC_PATH` 与 `OPENOCD`；它和根目录的 CubeMX `Makefile` 相互独立。
- `.vscode/tasks.json` 定义了 `Build STM`、`Build Clean STM`、`Flash STM` 三个任务，分别调用 `${command:stm32-for-vscode.build}`、`cleanBuild`、`flash`。
- `.vscode/launch.json` 定义了 `Debug STM32` 与 `Attach STM32` 两个 Cortex-Debug 配置：`servertype: openocd`、`executable: ./build/debug/SmartCar_F103.elf`、`configFiles: ["openocd.cfg"]`、`device: stm32f103xb.s`、`preLaunchTask: Build STM`。
- `.vscode/settings.json` 指定 Cortex-Debug 使用的 `armToolchainPath`（`D:\ST\STM32CubeCLT_1.22.0\GNU-tools-for-STM32\bin`）与 `openocdPath`（与 `.stm32env` 中同一 xpack OpenOCD 路径）；`.vscode/c_cpp_properties.json` 提供 IntelliSense 的头文件路径、宏 `STM32F103xB`/`USE_HAL_DRIVER` 和编译器路径。

### 8.3 命令行烧录示例

> 以下命令是**示例**，没有连接实际目标板验证；使用前请确认 ST-Link 接线（SWDIO=PA13、SWCLK=PA14、GND 等）及目标板供电。`openocd.cfg` 已经是 ST-Link + stm32f1x 配置。

**OpenOCD**（在工程根目录；若 `openocd` 不在 `PATH`，用 `.stm32env` 中的 `OPENOCD` 完整路径替换）：

```powershell
openocd -f openocd.cfg -c "program build/SmartCar_F103.elf verify reset exit"
```

`STM32Make.make` 的 `flash` 目标同样使用 `$(OPENOCD) -f ./openocd.cfg -c "program <elf> verify reset exit"` 这一形式；`erase` 目标使用 `stm32f1x mass_erase 0`。VS Code 中则可通过 `Flash STM` 任务或 `Debug STM32` 启动。

**STM32CubeProgrammer CLI**（本机 CubeCLT 自带 `D:\ST\STM32CubeCLT_1.22.0\STM32CubeProgrammer\bin\STM32_Programmer_CLI.exe`；也可使用已加入 `PATH` 的 `STM32_Programmer_CLI`）：

```powershell
STM32_Programmer_CLI.exe -c port=SWD -d build\SmartCar_F103.elf -v -rst
# 或使用带地址信息的 HEX：
STM32_Programmer_CLI.exe -c port=SWD -d build\SmartCar_F103.hex -v -rst
```

- `.elf`/`.hex` 内含地址信息，可直接传给下载命令；`.bin` 没有地址信息，若使用 cubeProgrammer 写入 `.bin`，需显式指定 Flash 起始地址 `0x08000000`（如使用其 `-w <file> <address>` 形式）。
- 烧录前请先成功完成 `make`，确认 `build/SmartCar_F103.elf` / `.hex` 是最新版本。

## 9. 用 CubeMX CLI 重新生成

### 9.1 辅助目录与沙箱背景

本工程是在 **DSH 的 workspace-write 文件沙箱** 中、用安装目录自带的 JRE 直接调用 STM32CubeMX 6.18.1 的命令行模式生成的。默认情况下 CubeMX 会写实际的 `C:\Users\Lenovo\.stm32cubemx\` 以及 Windows 注册表 prefs；在沙箱中这些写入失败会导致插件初始化异常。实际采用的、全部位于工作区内的方案是：

1. 用 `-Duser.home=D:\Code\电赛24H\_cubemx_tools\mxhome` 把 CubeMX 的日志、缓存和插件数据重定向到工作区；
2. 使用工作区内编译的 `mxshim.MemPrefsFactory`（内存 `PreferencesFactory`）替代注册表 prefs；
3. 将固件仓库复制到工作区 `...\_cubemx_tools\mxhome\STM32Cube\Repository\STM32Cube_FW_F1_V1.8.7`（约 293 MB）。否则 `project generate` 会停在“Firmware Package ... is not available in your STM32CubeMX Repository”的对话框处；
4. 用 `-Djava.io.tmpdir=D:\Code\电赛24H\_cubemx_tools\mxtmp` 指向工作区临时目录；
5. 通过 `jre\bin\java.exe -cp "STM32CubeMX.exe;...\mxshim\classes" com.st.microxplorer.maingui.STM32CubeMX -s|-q <脚本>` 启动（`-s` 为常规脚本模式，`-q` 为无 UI 脚本模式；最终 `project generate` 用的是 `-q`）。

**`D:\Code\电赛24H\_cubemx_tools\` 是辅助目录，不是工程交付的一部分，可以删除。** 但删除后，下一次用 CubeMX CLI 重新生成前必须自行重建 CLI 环境：重做 `user.home` 重定向、重新编译/放置 `mxshim.MemPrefsFactory` 到 classpath、把 STM32Cube FW_F1 V1.8.7 固件仓库复制到重定向后的 `STM32Cube\Repository` 下，并重建/重现相应脚本。否则 CLI 可能再次因写日志/prefs 或找不到固件仓库而失败。如果只是使用或 `make` 构建工程，不需要 `_cubemx_tools`。

辅助目录内与本工程直接相关的文件：

| 文件/目录 | 用途 |
|---|---|
| `run_cli.ps1` | CubeMX CLI 启动包装：设置 `user.home`、`PreferencesFactory`、`java.io.tmpdir`、classpath，读取 `<Name>.in`，输出 `<Name>.out` / `<Name>.err`，并清理自己启动的进程。 |
| `mxshim\MemPrefsFactory.java`、`mxshim\classes\` | 工作区内 Java 源码/已编译类，提供内存 Preferences 实现，避免写 Windows 注册表。 |
| `mxhome\`、`mxtmp\` | 重定向后的 CubeMX home（日志、缓存）与临时目录；`mxhome\STM32Cube\Repository\STM32Cube_FW_F1_V1.8.7` 是固件仓库副本。 |
| `step_modes2.in` | 模式配置：SYS Serial Wire、RCC HSE、TIM1/TIM4 Internal Clock、TIM2/3 Encoder、TIM4 PWM CH3/CH4、ADC1 IN8、I2C1/2 I2C、USART1 Asynchronous；含创建工程命令。 |
| `step_gpio.in` | 引脚分配、GPIO 参数、全部 User Label。注意：该历史脚本里对 `PC13`/`PA0` 的短名 `set gpio parameters` 会返回 `KO`，`step_rcc.in` 后来用全名 `PC13-TAMPER-RTC`、`PA0-WKUP` 修正；完整按顺序执行后最终状态以 `.ioc` 为准。 |
| `step_rcc.in` | 修补 PC13/PA0 标签，配置 RCC 时钟参数（PLL 源/倍频、SYSCLK、APB1/APB2/AHB 分频、ADC 分频）并做 `clock resolution`。 |
| `step_clock_resolve.in` | 通过 `config load` → `clock resolution` → `waitclock 1` → `config save` 两轮，促使派生时钟值收敛到 72 MHz。 |
| `step_params.in` | TIM1~TIM4、ADC1、I2C1/2、USART1 的参数设置（`set ip parameters ...`）。 |
| `step_nvic2.in` | 按 IRQn 名称使能 `TIM1_UP_IRQn`、`USART1_IRQn`、`EXTI9_5_IRQn`；早期 `step_nvic.in` 用数字 IRQ 号的尝试返回 `KO`，不要使用。 |
| `step_structure2.in` | `SetStructure Advanced` + `config save`，将工程布局设为 `Core/Inc`、`Core/Src`。 |
| `step_generate4.in` | 最终生成脚本：`config load ...\SmartCar_F103.ioc` → `project generate` → `exit`。 |
| `probe_*.in` 等 | 前期探测/失败尝试记录，不属于最终生成流程；仅作取证背景。 |
| `BUILD_REPORT.md`、`validation.txt`、`step_generate4.out` 等 | 详细生成构建报告、自动验收结果和日志（辅助目录仍在时可查）。 |

### 9.2 简要流程

- **只从当前 `.ioc` 重新生成代码**（保留 `USER CODE` 区间，`.ioc` 已配置好所有外设和 Advanced 布局）：保持辅助环境完整，在 `_cubemx_tools` 目录执行：

  ```powershell
  cd D:\Code\电赛24H\_cubemx_tools
  .\run_cli.ps1 -Name step_generate4 -Mode q -TimeoutSec 240
  ```

  其中 `step_generate4.in` 的内容是：

  ```text
  config load D:\Code\电赛24H\SmartCar_F103\SmartCar_F103.ioc
  project generate
  exit
  ```

  也可以按同样格式新建自己的 `<Name>.in`（放在 `_cubemx_tools\`），用 `run_cli.ps1 -Name <Name> -Mode q` 运行。生成完成后回到工程根目录执行 `make` 验证。

- **从 MCU 空白配置复现全部设置**：历史上按以下顺序使用分阶段脚本（均为 `run_cli.ps1 -Name <脚本名去掉.in> -Mode s` 或 `q` 运行）：
  `step_modes2.in` → `step_gpio.in` → `step_rcc.in` → `step_clock_resolve.in` → `step_params.in` → `step_nvic2.in` → `step_structure2.in` → `step_generate4.in`。首次建立工程时还用到 `probe_project.in` / `probe_save.in` 创建 `.ioc`（`project name` / `project toolchain Makefile` / `project couplefilesbyip 1` / `config save`）。当前 `.ioc` 已存在时不必重做这一步。
- **CLI 使用注意**：
  - `set mode` 中含空格的模式名必须加引号（如 `set mode TIM4 "PWM Generation CH3"`、`set mode RCC "Crystal/Ceramic Resonator"`）；
  - `set gpio parameters` 的引脚名要匹配 `.ioc` 的实际名字（`PC13-TAMPER-RTC`、`PA0-WKUP`）；
  - 修改时钟后，派生频率需要 `config save` → `config load` → `clock resolution` → `config save` 才会全部刷新；
  - 更改工程布局（如从 Basic 切到 Advanced）后若增量重新生成，旧的 `.mxproject`/`Makefile`/旧 `Src`、`Inc` 可能使 `C_SOURCES` 出现重复（历史上出现过 `multiple definition of '_open'`）；建议先备份 `.ioc` 和用户代码，清理旧的生成元数据/旧目录后再从 `.ioc` 全量生成。当前工程的 `.ioc`、`.mxproject`、`Makefile` 和 Core 目录已是整理后的最终状态。
  - 辅助脚本和日志是实际执行记录；`step_gpio.in` 等历史脚本保留了当时的探测/失败命令，如需仅做最终状态重放，优先使用 `step_generate4.in` 或参考 `BUILD_REPORT.md` 的最终命令汇总。

## 10. 与原始配置文档的差异 / 注意事项

以下均按当前实际 `.ioc` 和生成代码记录：

1. **额外使能了 `EXTI9_5_IRQn`**：原始配置文档中 PB5/MPU_INT 的硬件中断是可选方案，文档说明如采用硬件中断需勾选 `EXTI line[9:5] interrupts`。本工程为 PB5 配置了 `GPIO_EXTI5`、上升沿、Pull-down，并额外使能了该 NVIC 中断，生成 `EXTI9_5_IRQHandler()`（调用 `HAL_GPIO_EXTI_IRQHandler(MPU_INT_Pin)`）。如果只需要 TIM1/USART1 两路中断，可在 CubeMX 中取消 EXTI9_5 后重新生成；不影响其余外设。
2. **TIM4 PWM 引脚速度为 `Low`**：PB8/PB9 的 `HAL_TIM_MspPostInit()` 配置为 `GPIO_MODE_AF_PP`、`GPIO_SPEED_FREQ_LOW`、无上下拉（`Core/Src/tim.c:315-318`）。这与 CubeMX 默认生成一致；若 20 kHz PWM 的边沿速度需要更高，可在 CubeMX 的 GPIO 参数中调高后重新生成。
3. **编码器输入脚无上下拉**：PA0/PA1（TIM2）和 PA6/PA7（TIM3）在 `HAL_TIM_Encoder_MspInit()` 中均为 `GPIO_MODE_INPUT`、`GPIO_NOPULL`（`Core/Src/tim.c:268-271`、`290-293`）。外部编码器若为开漏输出，需要硬件上拉或在 CubeMX 中修改 Pull 配置。
4. **`.ioc` 省略默认值，导致部分参数看不到**：CubeMX 只为非默认/必要的参数写入 `.ioc`。当前例如：
   - TIM2/TIM3 的 `Prescaler=0`、`Period=65535`、`CounterMode=UP`、ClockDivision=/1、IC1/IC2 rising/direct/no-div 均未出现在 `.ioc` 键中；`.ioc` 只记录了 `AutoReloadPreload/EncoderMode/IC1Filter/IC2Filter`。这些默认值在 `Core/Src/tim.c` 中明确生成。
   - TIM4 的 `Prescaler=0`、`CounterMode=UP`、`OCPreload`、`OCPolarity=HIGH`、`OCFastMode=DISABLE` 等同样按默认值生成，`.ioc` 只显式保存 `Period=3599`、`Pulse=0`、`OCMode=PWM1`、`AutoReloadPreload=ENABLE` 等项。
   - ADC 的 Scan/Continuous/Discontinuous Disabled、右对齐、软件触发、NbrOfConversion=1 等未全部写入 `.ioc`，但都在 `adc.c` 中生成；`.ioc` 明确保存 `Channel-0=ADC_CHANNEL_8`、`SamplingTime=ADC_SAMPLETIME_239CYCLES_5`。
   - I2C 的 `ClockSpeed=400000`、DutyCycle、7-bit、NoStretch 等是默认值，`.ioc` 只保存 `I2C_Mode=I2C_Fast`；`i2c.c` 中可见全部字段。
   - USART1 的全部基本参数均为默认值，`.ioc` 仅记录 `VirtualMode=VM_ASYNC`；`usart.c` 中可见 115200/8N1 等字段。
   因此核对参数时应以**生成代码**为准，不要只看 `.ioc` 中是否出现某个键。
5. **CubeMX 重载 `.ioc` 时的 `OptionalMessage_ERROR` 提示**：使用 CubeMX 6.18.1 CLI 重新 `config load` 该 `.ioc` 时，日志会打印以下可选导入提示：
   - `Pin32 (VP_RIF_VS_RIF1) cannot be retrieved for this MCU`
   - `IP (RCC) : Invalid parameter (FamilyName)`
   - `IP (RCC) : Parameter (MCOFreq_Value) has invalid value (72000000)`
   - `IP (RCC) : Parameter (USBFreq_Value) has invalid value (72000000)`

   其中 MCO 与 USB 均未在工程中使能；这两个派生字段不参与生成代码。`config load` 仍返回 `OK`，`project generate` 成功，生成的 `SystemClock_Config()` 和所有外设初始化已与目标配置核对一致；未手工修改生成源码。若将来启用 MCO 或 USB，需要重新在 CubeMX GUI/Clock Configuration 中检查时钟树并重新生成。
6. **TIM4 PWM 的 Output compare preload**：需求为 Enable，实际也生效，但生成文件 `tim.c` 中没有单独的 `OCPreload` 赋值行；这是 STM32F1 HAL 的 API 设计，`HAL_TIM_PWM_ConfigChannel()` 会自动置位相应通道的预装载位（`OC3PE`/`OC4PE`）。详见第 6.3 节及 HAL 源文件行 4278/4295。
7. **生成代码是初始化骨架**：`main()` 未调用 TIM1 的 `HAL_TIM_Base_Start_IT()`、TIM4 的 `HAL_TIM_PWM_Start()`、TIM2/TIM3 的 `HAL_TIM_Encoder_Start()`、USART1 的 `HAL_UART_Receive_IT()`/`HAL_UART_Transmit_IT()`、ADC 校准/启动函数，也未实现 `HAL_GPIO_EXTI_Callback()`。这些需要在 `USER CODE BEGIN/END` 中自行添加（详见第 7 节）。
8. **VS Code / OpenOCD 附加配置**：根目录的 `openocd.cfg`、`.stm32env`、`STM32Make.make`、`STM32-for-VSCode.config.yaml` 与 `.vscode/` 是 STM32 for VSCode 扩展相关文件（其中 `openocd.cfg` 配置为 ST-Link + stm32f1x）；它们与 CubeMX 根 `Makefile` 并存、互不替代。`.stm32env` 与 `.vscode/settings.json` 里的工具路径是本机路径，换机器使用 VS Code 调试/烧录时需要相应修改。

# HPM6200EVK Dual-Core Hello World

基于 HPM6280IPA2 (RISC-V RV32-IMAC, 双核, 800MHz) 的裸机 Hello World 工程.
使用纯 CMake 构建,Flash XIP 启动,支持双核独立调试.

## 硬件要求

| 项目 | 说明 |
|------|------|
| MCU | HPM6280IPA2 (RV32-IMAC, 双核) |
| 开发板 | HPM6200EVK |
| 调试器 | 板载 FT2232 (JTAG) |
| 串口 | USB (FTDI Channel B), 115200 8N1 |

## 软件依赖

| 工具 | 版本要求 | 安装方式 |
|------|----------|----------|
| CMake | >= 3.13 | `apt install cmake` |
| GCC (RISC-V) | riscv32-unknown-elf-gcc | [自编译](#1-编译-risc-v-gcc-工具链) |
| OpenOCD | >= 0.12 (含 HPM XPI flash 驱动) | [自编译](#2-编译-openocd) |
| GDB | gdb-multiarch | `apt install gdb-multiarch` |
| VS Code 扩展 | Cortex-Debug, CMake Tools | VS Code 扩展市场 |

## 快速开始

### 1. 编译 RISC-V GCC 工具链

```bash
# 安装编译依赖
apt-get install -y texinfo libmpfr-dev libmpc-dev libexpat-dev \
    libglib2.0-dev libusb-1.0-0-dev libhidapi-dev libftdi1-dev \
    libjaylink-dev bison flex autoconf automake libtool python3 \
    gcc g++ make cmake gdb-multiarch

# 克隆 HPMicro fork (含 HPM 相关 patch)
git clone https://github.com/hpmicro/riscv-gnu-toolchain.git
cd riscv-gnu-toolchain

./configure --prefix=/opt/riscv \
    --with-arch=rv32imac \
    --with-abi=ilp32 \
    --enable-multilib
make -j$(nproc) newlib
```

> 产出: `/opt/riscv/bin/riscv32-unknown-elf-gcc`
>
> 工具链 GDB 可能因 Python 3.13 兼容性编译失败,使用系统包替代:
> `apt install gdb-multiarch`

### 2. 编译 OpenOCD

```bash
git clone https://github.com/hpmicro/riscv-openocd.git
cd riscv-openocd
git submodule update --init    # jimtcl, libjaylink
./bootstrap
./configure --enable-ftdi --enable-cmsis-dap --enable-jlink \
    --enable-internal-jimtcl --disable-werror
make -j$(nproc) && make install
```

> 产出: `/usr/local/bin/openocd` (0.12.0+dev, 含 HPM XPI flash 驱动)

### 3. 克隆工程并配置环境

```bash
git clone <repo-url> hello_world
cd hello_world

# 设置工具链路径 (按实际安装路径调整)
export GNURISCV_TOOLCHAIN_PATH=/opt/riscv
```

### 4. 编译

```bash
cmake -B build
cmake --build build -j
```

构建产出:

| 文件 | 说明 |
|------|------|
| `build/output/demo.elf` | Core0 固件 (含启动代码) |
| `build/output/demo.elf.bin` | Core0 二进制 (烧录用) |
| `build/output/demo.elf.hex` | Core0 HEX |
| `build/core1_output/demo.elf` | Core1 固件 |
| `build/core1_output/demo.elf.bin` | Core1 二进制 (烧录用) |
| `build/core1_output/demo.elf.hex` | Core1 HEX |

### 5. 烧录

```bash
openocd -f openocd_flash.cfg \
    -c "init; reset halt; wait_halt 3000; init_clock; flash probe 0; \
        flash write_image erase build/output/demo.elf; \
        verify_image build/output/demo.elf; \
        flash write_image erase build/core1_output/demo.elf; \
        verify_image build/core1_output/demo.elf; \
        reset_soc; sleep 500; shutdown"
```

### 6. 验证

连接串口 (115200 8N1),复位开发板后应看到:
- Core0 每 500ms 发送字符 `A`
- Core1 每 700ms 发送字符 `B`
- Core0 上的 LED 以 300ms 间隔闪烁

## VS Code 开发环境

### 安装 VS Code 配置

```bash
cp -r .vscode-template .vscode
```

### 安装必要扩展

- **Cortex-Debug** - RISC-V/OpenOCD 调试支持
- **CMake Tools** - CMake 构建集成

### 调试方式

| 操作 | 方式 |
|------|------|
| 编译 | `Ctrl+Shift+B` (默认 Build 任务) |
| 烧录 | Tasks → "Flash (SPI Flash)" |
| Core0 调试 | 先手动启动 OpenOCD,然后在Debug页面 "Core0 Attach-Halt" |
| Core1 调试 | 当运行到Core1解锁后,在Debug页面 "Core1 Attach-Halt" |

OpenOCD 双核端口: Core0 = `3333`, Core1 = `3334`

## 工程结构

```
hello_world/
├── .vscode-template/         # VS Code 配置模板 (cp -r .vscode-template .vscode)
├── CMakeLists.txt            # 纯 CMake 构建 (双核, Flash XIP)
├── Core0/Src/main.c          # Core0: board_init + 释放 Core1 + UART 输出
├── Core1/Src/main.c          # Core1: UART 输出 + 独立运行
├── common/                   # 双核共用代码
│   ├── multicore_common.c    #   Core1 释放函数
│   └── multicore_common.h
├── Components/               # 额外组件
│   ├── debug_console/        #   UART 调试控制台
│   └── rvbacktrace/          #   RISC-V 栈回溯
├── Drivers/                  # HPM SDK 驱动 (从 SDK 提取)
│   ├── arch/                 #   RISC-V 架构相关 (L1 cache, 中断控制器)
│   ├── boards/hpm6200evk/    #   板级支持 (pinmux, clock)
│   ├── drivers/              #   外设驱动 (UART, SPI, I2C, CAN, ...)
│   ├── soc/HPM6200/HPM6280/  #   SoC 支持 (system, clock, boot)
│   ├── components/           #   SDK 组件 (debug_console)
│   └── utils/                #   工具函数 (CRC32, swap, sbrk)
├── ld/                       # 自定义链接脚本
│   └── flash_xip_core1.ld   #   Core1 Flash XIP 链接脚本
├── SVD/                      # SVD 寄存器描述文件
├── openocd.cfg               # OpenOCD 调试配置
└── openocd_flash.cfg         # OpenOCD 烧录配置
```

## 双核架构

```
┌─────────────────────────────────────────────┐
│              SPI Flash (16MB)               │
│  0x80000000: Core0 (Flash XIP)              │
│  0x80400000: Core1 (Flash XIP)              │
└─────────────────────────────────────────────┘

┌──────────────────┐   ┌──────────────────┐
│      Core0       │   │      Core1       │
│ ILM: 0x00000000  │   │ ILM: 0x00020000  │
│ DLM: 0x00080000  │   │ DLM: 0x000A0000  │
└──────────────────┘   └──────────────────┘
         │                      │
         └──── SHARE_RAM ───────┘
              0x010BC000 (16KB)
```

- Core0 启动后通过 `sysctl_release_cpu()` 释放 Core1
- Core1 入口地址设为 `0x80400000` (Flash XIP 区域)
- 双核共用 UART0 (输出会交织)

## 环境信息参考

| 项目 | 版本/路径 |
|------|-----------|
| 操作系统 | Debian |
| SDK | HPM SDK 1.11.0 |
| GCC | riscv32-unknown-elf-gcc 13.2.0 (HPMicro fork) |
| OpenOCD | 0.12.0+dev |
| GDB | gdb-multiarch 16.3 |


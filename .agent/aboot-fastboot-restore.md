# 原厂 aboot.bin Fastboot 命令修复与实现记录

> **永久最高工程纪律（所有当前与后续里程碑必须严格遵守）**：① **尽量不要我进行手动重启操作**（全程仅允许非持久化 `fastboot boot`，保持看门狗与 `900e` 软件秒级自愈，零手动物理按键重启）；② **注意进行仓库文件的管理，不要东西乱放**（所有脚本、用户态源码、内核/引导器、参考子仓、镜像与救援归档严格归口于 `scripts/`、`ios/`、`kernel/`、`boot/`、`refs/`、`artifacts/{latest,milestones,rescue}/` 与 `.agent/`，零散落杂物）。

## 1. 问题背景
原厂 Ctyon A3+ `aboot.bin`（1 MB ELF32 ARM32 PIC，入口 `0x8f600000`）在 `aboot_fastboot_register_commands`（`0x8f61fa80`）中仅注册了 `getvar:`（`0x8f620d34`）和 `download:`（`0x8f620d48`），裁剪掉了 `boot`、`flash:`、`erase:`、`reboot`、`reboot-bootloader`、`continue`、`oem device-info`、`oem reboot-edl`。

## 2. 已验证的原厂 aboot.bin 符号表
| 地址 | 符号 / 功能 | 备注 |
|---|---|---|
| `0x8f600000` | 入口 / 自重定位 | `reloc_start` @ `0x8f600064`=`0x8f600000`，`reloc_end` @ `0x8f600068`=`0x8f683e38`（补丁改为 `0x8f695000`） |
| `0x8f6005d4` / `0x8f6006e0` | `memcpy` / `memset` | |
| `0x8f6033f4` | `board_machtype()` | |
| `0x8f603d34` / `0x8f603d40` | `target_get_scratch_address()` / `max_download_size()` | 返回 `0x90100000` / `0xfa00000` |
| `0x8f607cc0` / `0x8f607d4c` / `0x8f607da4` | `partition_get_index` / `size` / `offset` | `size`/`offset` 返回 `uint64_t` |
| `0x8f60dfcc` / `0x8f60dff4` / `0x8f60e23c` | `mmc_get_device_blocksize` / `mmc_write` / `mmc_read` | |
| `0x8f615134` | `dev_tree_appended(kernel, ksz, dtb_off, tags)` | 处理 zImage 末尾追加 DTB（原厂 `boot.img` 为 `dt_size=0`） |
| `0x8f615e2c` | `dev_tree_get_entry_info(table, &dte)` | 处理 QCDT（40 字节 `dt_entry`，`offset` @ +0x20，`size` @ +0x24）；注意 `0x8f612d44` 是 5 参数 flash 读取，不是此函数 |
| `0x8f61b040` / `0x8f61b064` | `check_reboot_mode()` / `reboot_device(mode)` | `0`=正常，`1`=DLOAD/9008，`2`=FASTBOOT_MODE，`3`=alarm |
| `0x8f61d7f0` | `boot_linux(kernel, tags, cmdline, machtype, ramdisk, rsz)` | 6 参数标准 CAF LK 接口 |
| `0x8f61da6c` | `boot_linux_from_mmc()` | eMMC 启动入口（`0x8f61e8d8` 是 NAND 分支 `boot_linux_from_flash`） |
| `0x8f61fa80` | `aboot_fastboot_register_commands()` | 原调用点在 `0x8f61ffec` |
| `0x8f6200e8` | 正常开机跳转 `b 0x8f61ffcc`（`0xeaffffb7`） | 仅内存测试镜像改为 `b 0x8f61ffec`（`0xeaffffbf`）强制进 fastboot，固化镜像保持原指令 |
| `0x8f62052c` / `0x8f620684` / `0x8f620890` | `fastboot_register` / `fastboot_fail` / `fastboot_okay` | |

## 3. ELF32 补丁与代码注入方案
- **注入地址**：`0x8f694000`（位于 `.bss` 末尾 `0x8f693880` 之后，预留 4 KB 至 `0x8f695000`；**不可**使用 `0x8f6562ca` 零区，因其被 `0x8f605a28` 引用为 4 KB 缓冲区）。
- **挂钩点**：`0x8f61ffec`（文件偏移 `0x23fec`）由 `bl 0x8f61fa80`（`0xebfffea3`）改为 `bl 0x8f694000`（`0xeb01d003`），入口先调用原 `0x8f61fa80` 再注册 8 条缺失命令。
- **ELF 头与哈希段修正**：
  - 扩展 `phdr[4]`（`LOAD[1]`，`off=0x4a69c`，`va=0x8f64369c`）至 `filesz = memsz = 0x51964`，`flags = 7`（RWE）。
  - 更新 `0x8f600068`（文件偏移 `0x4068`）的 `reloc_end` 为 `0x8f695000`，确保自重定位完整拷贝补丁代码。
  - 清零 `.bss`（`0x8ae38..0x9b000`），将编译产物写入文件偏移 `0x9b000`（VA `0x8f694000`）。
  - 重新计算高通 ELF Hash Segment（`0x1028`）全部 5 组非零 SHA-256（`phdr[0,2,3,4,6]`）。

## 4. 实机测试中发现并修复的 3 个关键 Bug
1. **`dev_tree_get_entry_info` 地址错误**：初版误用 `0x8f612d44`（5 参数 flash 读取）导致 `fastboot boot lk2nd` 崩溃进 900E；修正为 `0x8f615e2c` 后 `fastboot boot artifacts/rescue/lk2nd-force-fastboot.img` 一次通过。
2. **`boot_linux_from_mmc` 地址错误**：初版误用 `0x8f61e8d8`（NAND 分支）导致 `fastboot continue` 无效；修正为 eMMC 分支 `0x8f61da6c`。
3. **Appended DTB 与 `tags_addr` 踩踏内核**：原厂 `stock-boot-31.5m.img` 为 `dt_size=0`（zImage 偏移 `0x6ecc58` 处追加了 13 个 130~150 KB 的 DTB），且头部 `tags_addr=0x80000100` 距 `kernel_addr=0x80008000` 仅 31.75 KB，直接拷贝 DTB 会覆盖内核开头引发 900E。参照原厂 `0x8f61dd48`，在 `cmd_boot` 中加入 `dev_tree_appended(0x8f615134)` 支持，并在 `kaddr - taddr < 0x100000` 时将 `tags_addr` 重定向至 `0x81e00000`（必要时 `ramdisk_addr` 重定向至 `0x82000000`）。实测 `fastboot boot artifacts/rescue/stock-boot-31.5m.img` 不再进 900E。

## 5. 源码与产物存档
- 源码与链接脚本已永久存档于：`.agent/aboot-restore/aboot_fb_restore.c`、`.agent/aboot-restore/aboot_fb_restore.ld`
- 900E 一键软复位脚本：`.agent/aboot-restore/sahara_reset_900e.py`
- 当前构建产物：`artifacts/rescue/aboot-patched-test.img`（786,432 B，RAM 强制 fastboot 测试版，附带 `lk2nd` 头与 QCDT）、`artifacts/rescue/aboot-patched-final.bin`（1 MB 固化版，v2 补丁体积 2,351 B <= 4 KB）。

## 6. 永久免手动重启准则（尽量不要我进行手动重启操作）
- 全程坚持 `fastboot boot` 内存非持久化验证、AP 看门狗 ~28s 自动回退 `lk2nd` fastboot 与 `.agent/aboot-restore/sahara_reset_900e.py` 远程软复位，严禁引发需人工长按电源键的挂死状态。

## SBL1 `05c6:f006` PM8909 LBC `90 mA` / 60-Minute `TCHG_MAX` Power-Off Mechanism
- Disassembly of `sbl1.bin` (`524,288 B`, DAL config `0x35dc4`, LBC reg table `0x35d24`) proved `boot_up_threshold = 3400 mV`, `usb_500_ilim = 500 mA`, `usb_100_ilim = 90 mA`, `TCHG_MAX = 0x1055` (~60 min).
- In `pm_lbc_driver.c` (`charger_type == 1`), after `"===== enum success ====="` (`0x229b4`), `0x22cd8 -> 0x23bda` writes `ENUM_TIMER_STOP (0x134e) = 1` without raising PM8909 `USB_CHGPTH` out of its `90 mA` (`USB100`) reset default (~48 mA net charge). If `VBATT` has not crossed `3400 mV` within ~59 minutes, `TCHG_MAX` expires into State 11 `"shut down"` (`0x22c30 -> PS_HOLD=0`), powering the phone off while PM8909 hardware linear trickle/ATC charging continues with 0 mA CPU/LCD load until a `0V -> 5V` VBUS rising edge (`PON_USB_CHG`) wakes SBL1.
- **Prevention (upholding `尽量不要我进行手动重启操作` & `不要东西乱放`)**: Never leave `dacbce4` idling in backlight-on `lk2nd fastboot` for tens of minutes between runs; complete cold-boot verification immediately upon entering `lk2nd`.
- **Host USB Port Guard (`wHubCharacteristic = 0x000a`, `No power switching`)**: `usb5-port2` (`0000:05:00.4` Port 2) has hardwired 5V VBUS (`PPC=0`). Never write `1` to `usb5-port2/disable` or unbind `xhci_hcd` while `05c6:f006` is enumerated: cutting High-Speed SOFs for `>3 ms` triggers USB 2.0 Suspend (`<=2.5 mA` limit), causing SBL1 `pm_chg_app` to execute `PS_HOLD=0` shutdown (`Port 2: 0000.0100 power`). Leave `05c6:f006` undisturbed with active SOFs so it auto-transitions to `18d1:d00d` (`dacbce4` `lk2nd fastboot`) upon crossing `3400 mV` (as observed in `dmesg` `21:33:19 -> 21:33:23`).

Advantech BSP for Qualcomm based boards
=======================================

This layer adds minimal changes on top of Qualcomm Linux BSP to support Advantech boards, with the purpose of leveraging that for easier long term maintenance.

For build pre-requisites check [README in the Qualcomm Linux releases repository](https://github.com/qualcomm-linux/meta-qcom-releases/tree/qli-2.1).

Simple build example using Qualcomm's distribution plus the Advantech layer:

```
RTAG=qli-2.1             # Or e.g., RTAG=qli-2.0
RTAG_ADV=wrynose         # E.g., using 'wrynose' branch. We'll match QC's tags, e.g. using `RTAG_ADV=$RAG`
QC_R=meta-qcom-releases
QC_M=meta-modular-bsp-qcom
QC_CI=meta-qcom/ci

git clone https://github.com/qualcomm-linux/$QC_R -b $RTAG
git clone https://github.com/Advantech-EECC/$QC_M -b $RTAG_ADV

kas checkout $QC_R/lock.yml

cp "$QC_R/lock.yml" "$QC_M/$QC_M.yml" "$QC_CI/"

IMAGE=qcom-multimedia-proprietary-image
KAS_LIST=$QC_CI/base.yml:$QC_CI/qcom-distro.yml:$QC_CI/lock.yml:$QC_CI/$QC_M.yml

KAS_MACHINE=aom2721-qcs6490-ed92 kas shell "$KAS_LIST" -c "bitbake $IMAGE"
KAS_MACHINE=aom5721-qcs6490-db6700 kas shell "$KAS_LIST" -c "bitbake $IMAGE"
```

To flash the image, AOM-2721 (UFS) on ROM-ED92 carrier, e.g.
```
# Set boot mode in SW2-1 to: ON (recovery/DL) + power cycle  (SW2-2: ON for "AT"/always-on PSU, and OFF for "ATX"/soft-power-on)
# Set storage mode to UFS, i.e. SW1 to: ON-ONboot mode in SW2-1 to: ON (recovery/DL) + power cycle
cd build/tmp/deploy/images/aom2721-qcs6490-ed92/qcom-multimedia-proprietary-image-aom2721-qcs6490-ed92.rootfs.qcomflash
qdl --storage ufs prog_firehose_ddr.elf rawprogram[0-9].xml patch[0-9].xml
# Set boot mode in SW2-1 to: OFF (normal boot) + power cycle  (SW2-2: ON for "AT"/always-on PSU, and OFF for "ATX"/soft-power-on)
```

To flash the image, AOM-5721 (UFS) on AOM-DB6700 carrier, e.g.
```
# Set boot mode in SW2 to: 100100 (recovery/DL) + power cycle
cd build/tmp/deploy/images/aom5721-qcs6490-db6700/qcom-multimedia-proprietary-image-aom5721-qcs6490-db6700.rootfs.qcomflash
qdl --storage ufs prog_firehose_ddr.elf rawprogram[0-9].xml patch[0-9].xml
# Set boot mode in SW2 to: 100000 (UFS boot) + power cycle
```

Observations:
- Preliminary support for `qli-2.0` and `qli-2.1`. Our intention is having a layer able to follow Qualcomm's uptates with minor changes.
- The `core-image-minimal` (Yocto base) has no root password
- The `qcom-multimedia-proprietary-image` root password is Qualcomm's default, i.e. `oelinux123`
- To show the desktop inmmediately after Weston is started do a mouse move or click, or wait 30-60s (minor issue, fix pending)

Advantech ACL feature-complete BSPs were used as reference:
- [scarthgap-qli.1.9.1 branch (aom2721, aom5721)](https://AIM-Linux@dev.azure.com/AIM-Linux/meta-advantech-qualcomm/_git/meta-advantech-qualcomm)
- [wrynose-qli.2.0 branch (aom2721)](https://AIM-Linux@dev.azure.com/AIM-Linux/meta-advantech-qualcomm/_git/meta-advantech-qualcomm)

Supported Boards
================

Preliminary support:

 * AOM-2721-A1-QCS6490 8GB (`aom2721-qcs6490-ed92`, OSM on ROM-ED92)
 * AOM-5721-A1-QCS6490 8GB (`aom5721-qcs6490-db6700`, SMARC 2.2 on AOM-DB6700-A1)

Supported Linux Features
========

Observation: for QCS6490-based devices soft power-on requires >= 400 ms long press (can be changed via CDT). Kept unmodified for simplicity.

AOM-2721-A1-QCS6490 (on ROM-ED92, OSM carrier board)
--------

| Device   | Status | Comment |
|----------|--------|---------|
| UFS      |  ✅ | As /dev/sda |
| SDHC     |  ✅ | As /dev/mmcblk2 |
| ETH0     |  ✅ | PCIE 1Gbps Ethernet |
| ETH1     |  ✅ | PCIE 1Gbps Ethernet |
| UART5    |  ✅ | Ext upper COM Linux Console (/dev/ttyMSM0) |
| UART6    |  ⚠️  | COM? (4-wire), not tested (/dev/ttyHS1) |
| UART10   |  ⚠️  | COM? (4-wire), not tested (/dev/ttyHS2) |
| UART11   |  ⚠️  | COM? (2-wire), not tested (/dev/ttyHS3) |
| UART13   |  ⚠️  | COM? (2-wire), not tested (/dev/ttyHS3) |
| HDMI     |  ✅ | HW accelerated desktop (Adreno) |
| DP       |  ❌ | Pending |
| LVDS     |  ❌ | Pending |
| MIPI-CSI |  ⚠️  | 2x connectors available; no camera connected |
| I2C-0    |  ⚠️  | Not tested |
| I2C-1    |  ✅ | eeprom1 (0x50) |
| I2C-3    |  ✅ | LT9611 (0x2b) |
| I2C-9    |  ✅ | eeprom2 (0x57) |
| NPU      |  ⚠️  | Work in progress - "working" by adding DSP library symlinks manually |
| PCIE     |  ✅ | Qualcomm SM8250 PCIE Root Complex |
| PCIE-M2  |  ❌ | Pending |
| RTC0     |  ✅ | RX8900 I2C RTC |
| RTC1     |  ✅ | PMK8350 built-in RTC |
| SPI-7    |  ⚠️  | Not tested (enabled for external SPI-NOR) |
| SPI-12   |  ❌ | Pending |
| SPI-14   |  ⚠️  | Not tested (enabled for external SPI-NOR) |
| TPM      |  ❌ | Pending (fTPM) |
| Watchdog |  ✅ | Built-in watchdog |

AOM-5721-A1-QCS6490 (on AOM-DB6700-A1, SMARC 2.2 carrier board)
--------

| Device   | Status | Comment |
|----------|--------|---------|
| UFS      |  ✅ | As /dev/sda |
| SDHC     |  ✅ | As /dev/mmcblk2 |
| ETH0     |  ✅ | PCIE 1Gbps Ethernet |
| ETH1     |  ✅ | PCIE 1Gbps Ethernet |
| UART5    |  ✅ | COM3 Linux Console (/dev/ttyMSM0) |
| UART6    |  ⚠️  | COM0 (4-wire), not tested (/dev/ttyHS1) |
| UART10   |  ⚠️  | COM2 (4-wire), not tested (/dev/ttyHS2) |
| UART11   |  ⚠️  | COM1 (2-wire), not tested (/dev/ttyHS3) |
| USB2-1   |  ✅ | USB 2.0 (480Mbps) |
| USB2-1   |  ✅ | USB 2.0 (480Mbps) |
| HDMI     |  ✅ | HW accelerated desktop (Adreno) |
| DP       |  ❌ | Pending |
| eDP      |  ❌ | Pending |
| LVDS     |  ❌ | Pending |
| MIPI-CSI |  ⚠️  | 2x connectors available; no camera connected |
| I2C-0    |  ⚠️  | Not tested |
| I2C-1    |  ✅ | GPIO-exp (0x27), LT9611 (0x2b), TPM (0x2e) |
| I2C-3    |  ✅ | GPIO-exp (0x27), eeprom2 (0x57) |
| NPU      |  ⚠️  | Work in progress - "working" by adding DSP library symlinks manually |
| CAN0     |  ⚠️  | Not tested |
| CAN1     |  ⚠️  | Not tested |
| PCIE     |  ✅ | Qualcomm SM8250 PCIE Root Complex |
| PCIE-M2  |  ❌ | Pending |
| GPIO     |  ✅ | 2x TCA9555 (I2C1 0x27, I2C3 0x27) |
| RTC0     |  ✅ | RX8900 I2C RTC |
| RTC1     |  ✅ | PMK8350 built-in RTC |
| SPI-7    |  ✅ | 8MB SPI-NOR as /dev/mtd0 |
| SPI-12   |  ❌ | Pending |
| TPM      |  ✅ | I2C TPM |
| Watchdog |  ✅ | Built-in watchdog |

# XDS110 programmer / XDS110 烧录器

Owner-supplied photographs, 2026-12-17. The board is marked **MUSE LAB** and **XDS110 V1.0**, with a TI TM4C129-series MCU. The owner previously referred to this tool as 110S. These photos identify the actual unit and visible connector labels. On 2026-12-17 the owner confirmed previous successful flashing used five leads, including reset. / 以下为项目所有者提供的真实烧录器照片。2026-12-17，项目所有者确认此前成功烧录使用五根线，包括复位线。

## Front / 正面

![MUSE LAB XDS110 front, USB on left](photos/programmer-front.jpg)

USB on left; connector on right. Top to bottom: 5V, 3V3, TMS/IO, TCK/CK, GND. / USB 在左、排针在右，自上而下为 5V、3V3、TMS/IO、TCK/CK、GND。

## Back / 背面

![XDS110 V1.0 rear, USB on right](photos/programmer-back.jpg)

USB on right; connector on left. Top to bottom: RST, TDI, TDO, U_TX, U_RX. / USB 在右、排针在左，自上而下为 RST、TDI、TDO、U_TX、U_RX。

Photos were cropped, rotated as needed and JPEG encoded without metadata; originals unchanged.

## Five-wire connection / 五线烧录接线

**Owner-confirmed practical configuration (2026-12-17): five leads, including reset.** The CC2640R2F supports compact JTAG (two-wire debug); the other three leads are supply, ground and reset. The table below maps the connector and target pad labels. The five-lead method is confirmed by the owner; exact electrical continuity, target voltage and a connected photograph have not been independently verified.

**项目所有者确认的实际烧录方式（2026-12-17）：五根线，包括复位线。** CC2640R2F 支持 cJTAG（两线调试接口）；另外三根为电源、地线及复位。下表依据双方丝印给出对应关系。五线方式已由所有者确认，具体连线通断、实际供电电压仍需测量，尚未提供完整连线照片。

```text
XDS110 V1.0         5601-B
3V3      ---------  VCC
TMS/IO   ---------  TMS
TCK/CK   ---------  TCK
GND      ---------  GND
RST      ---------  NRST
```

| Probe / 烧录器 | Label / 价签 | Purpose / 用途 |
|---|---|---|
| TMS/IO | TMS | Debug data / 调试数据 |
| TCK/CK | TCK | Debug clock / 调试时钟 |
| GND | GND | Common ground / 共同接地 |
| 3V3 | VCC | Only if verified as compatible 3.3 V target supply / 仅在确认输出与目标板供电兼容且取下电池时连接 |
| RST | NRST | Reset (used in owner-confirmed five-wire configuration) / 复位线（实际五线方案接入） |
| 5V | Do not connect / 不接 | Never apply 5 V to target VCC / 禁止将5V接入价签电源 |
| TDI, TDO, U_TX, U_RX | Not used in five-wire hookup / 五线方案不接 | Not required for two-wire debug signals / 非两线调试信号 |

Do not connect the probe's supply to an already powered target unless the specific circuit is designed for it. If using another verified power source, follow the probe's required voltage-reference arrangement. Remove batteries before powering from the probe; do not guess polarity or wire order. The reset wire is part of the confirmed five-wire configuration. See [target pad orientation](README.md).

不要将烧录器电源与价签现有电源直接并联。若由其他电源供电，应确认本烧录器的电压参考要求。通过烧录器供电时先取下电池。本项目采用含复位线的五线烧录方式。

## Software / 软件

The archived project workflow used SmartRF Flash Programmer 2 (固件烧录工具), selecting XDS110 and CC2640R2F. See [flashing workflow](../docs/hardware-test.md). Back up original firmware and device-specific data before erasing. No new physical flash test is inferred from these photographs.

References:
- [TI CC2640R2F product page](https://www.ti.com/product/CC2640R2F)
- [TI CC2640R2 debugging guide](https://dev.ti.com/tirex/content/simplelink_cc2640r2_sdk_2_40_00_32/docs/proprietary-rf/proprietary-rf-users-guide/proprietary-rf-guide/debugging-index.html)
- [TI XDS110 debug probe guide](https://www.ti.com/lit/ug/sprui94/sprui94.pdf) (reference for TI's probe, not proof of this third-party unit's power pin behavior).

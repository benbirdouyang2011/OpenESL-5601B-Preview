# 5601-B hardware identification / 实物硬件识别

User-supplied reference photos received 2026-12-17. These are real hardware photographs, not generated renderings. Copies were oriented/cropped and JPEG encoded for documentation; external device barcodes were obscured and image metadata omitted. The originals remain unchanged. Photos show the target board but not a connected programmer or an electrically verified signal map.

## Enclosure / 外壳

![Original label front, device barcode obscured](photos/label-front.jpg)

Original display shown with OFF; this photo is not proof of a V08 flash.

![Back of enclosure, device barcode obscured](photos/label-back.jpg)

Hanshow marking on rear enclosure. Brand marking identifies original hardware only; this community project does not claim manufacturer endorsement.

![Opened rear, device barcode obscured](photos/label-open-back.jpg)

## Board / 电路板

![Component-side photograph](photos/pcb-component-side.jpg)

![Battery-side photograph](photos/pcb-battery-side.jpg)

Board silk: **HS_EL5102_1M_56_01**. Main chip top marking reads CC2640 / R2F, consistent with TI CC2640R2F wireless MCU. Project documentation specifies 212 × 104 black/white/red display. Exact panel part number and controller are not established by these photos.

## Debug pad layout / 烧录与测试焊盘

Read with the battery side facing the viewer, the board text upright and display flex opening to the right (as in the battery-side photo).

```text
 TEST    RXD    TMS    VCC
  o       o      o      o
  o       o      o      o
 TXD     TCK    NRST   GND
```

| Visible board silk | Likely meaning; verify electrically before connecting |
|---|---|
| TEST | Test pad; specific function not verified |
| RXD / TXD | Serial receive / transmit labels; not the compact debug data/clock |
| TMS / TCK | Debug data/mode and clock labels (compact JTAG candidate) |
| NRST | Reset label; active low candidate |
| VCC / GND | Supply and ground labels; actual voltage and reference/supply wiring need verification |

The owner supplied photographs of the **MUSE LAB XDS110 V1.0** programmer (previously called 110S), confirming its visible connector labels. See [programmer photographs and five-wire connection / 烧录器照片及五线接线](programmer.md). Historical software workflow selects XDS110 in SmartRF Flash Programmer 2 with CC2640R2F as the target. On 2026-12-17 the owner confirmed previous successful flashes used five leads including reset. The connection table maps visible silk labels; exact cable continuity and target supply/reference arrangement still need electrical verification. Confirm electrically before applying power; never apply USB 5 V to target VCC or connect two supplies together. TI lists 1.8–3.8 V as the chip's normal supply range, not as a certified board supply range.

- [TI CC2640R2F product page](https://www.ti.com/product/CC2640R2F)
- [TI XDS110 debug probe guide](https://www.ti.com/lit/ug/sprui94/sprui94.pdf)
- [Physical test checklist](../docs/hardware-test.md)

## Next evidence / 仍需实测

- Connected XDS110 cable photograph, electrical continuity and target supply/reference configuration; five-lead method including reset is owner-confirmed.
- Clear display-flex part number, controller and panel revision.
- Board-specific connection/measurement verification and the new firmware physical flash test including clock, label and image modes.

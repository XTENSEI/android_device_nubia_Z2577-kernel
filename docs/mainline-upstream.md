# Z2577 mainline upstream log

Process log for moving the Nubia V80 Max (Z2577) from the vendor 5.15 kernel to
`ums9230-mainline/linux`. Terse record of what was done, why and the commands.

## 2026-12-28

### Setup

Working tree checked clean on `lineage-23.2` at `ad51aa179`.
Branch and remote added:

```sh
git branch mainline-upstream
git checkout mainline-upstream
git remote add ums9230 https://codeberg.org/ums9230-mainline/linux
git fetch ums9230 ums9230 --depth=1
```

`ums9230/ums9230` is Linux 7.1.0-rc1, HEAD `4a5b97b82`
(`WIP: arm64: dts: sprd: add device tree for Reeder S19 Max Pro S`).
No merge or rebase was done. `lineage-23.2` untouched.

### Board DTS investigation

Source: `bsp/kernel5.15/kernel5.15/arch/arm64/boot/dts/sprd/`.

Include chain for the phone:
- `zte/swgreene/ums9230-6h10-overlay.dts` is the board overlay:
  `sprd,ums9230-6h10`, board id 0x610000, includes `zte_lcd.dtsi`, the three
  `lcd/swgreene_P615F02/` panels, reserved memory, `ums9230/wcn.dtsi`.
- `zte/swgreene/ums9230-base.dts` includes `../../ums9230-base.dts` (SoC dtsi,
  sc2730 dtsi, common reserved memory, trusty, battery, thermal, sound) plus
  `sprd_base_diff.dtsi`.
- `sprd_base_diff.dtsi` includes touchscreen, audio, fingerprint, NFC, charger,
  camera dtsi.

Hardware found:
- Board `ums9230_6h10`, product `P615F02`, SoC UMS9230E.
- Panel: 720x1640, 4-lane DSI video burst. Three panel files:
  `lcd_gc7272_ctc_dzx_mipi_hdp`, `lcd_gc7272_boe_dzx_mipi_hdp`,
  `lcd_td4160_boe_token_mipi_hdp`. Bias ti65132b on i2c5 0x3e, reset AP GPIO 50,
  avdd GPIO 112, avee GPIO 113, PWM backlight channel 2.
- Touch: SPI3 `zte-ts@0`, `gcore,touchscreen` + `omnivision,tcm-spi`, reset
  AP GPIO 145, irq EIC async 16, panel-max 719x1639.
- PMIC: SC2730 on SPI.
- Charger: `sc,cx25890_chg` at i2c4 0x6a, SC2730 fchg and PD, 6000 mAh battery.
- Storage: eMMC 5.1 on `sdio3` `mmc@201d0000` (8-bit, non-removable, hs400es),
  microSD on `sdio0` `mmc@201a0000`, cd EIC sync 35.
- WiFi/BT: UWE5622 (`unisoc,integrate_marlin`), WLAN `sprd,sc2355-sipc-wifi`,
  SDIO wifi on `sdio1` `mmc@201b0000`, enable GPIO 118, reset GPIO 117.
- UART: console `uart1` `serial@0x200b0000`, GIC_SPI 3, ttyS1. Extra UARTs at
  0x200a0000 and 0x200c0000.
- Keys: power EIC 1, vol up EIC 4, vol down AP 124, AI AP 126.

Stock boot facts (from the device tree repo notes, verified 2026-08 to 2026-11):
- Header v4, `boot.img` kernel only, `init_boot` generic ramdisk, `vendor_boot`
  100 MiB with ramdisk + dtb + recovery, `dtbo` 8 MiB, A/B slots.
- `fastboot boot` does not work for vendor_boot on this SoC.
- Stock images for restore are in `/home/andrei/Downloads/univ_emmc_loader/backup`.

### Comparison with the ums9230 fork

```
git ls-tree --name-only ums9230/ums9230:arch/arm64/boot/dts/sprd/
git show ums9230/ums9230:arch/arm64/boot/dts/sprd/ums9230-reeder-s19mps.dts
```

The fork has one board, `ums9230-reeder-s19mps.dts` (Reeder S19 Max Pro S /
Jolla C2), plus SoC `ums9230.dtsi`, `sc2730.dtsi` and `ums9620` boards. The
Reeder board uses UFS, ICNL9916 panel, I2C touch and BQ25601 charger. Same SoC,
PMIC and GPU family; use it as the template. Fork driver presence: sprd clk,
serial, sdhci-r11, musb, sc2731 charger, sc27xx fuel gauge, unisoc sc23xx wifi,
`btsprdsipc` bluetooth, chipone icnl9916 touchscreen, panfrost Mali-G57.

### Boot approach of reference ports

- Teclast P30 (`xb-557/p30-linux-build`): boots mainline from `boot_b`, keeps
  `boot_a` Android, never writes vbmeta/super/firmware.
- Jumper EZpad M10 (`xiaofami/ezpad-m10-linux`, UMS512): `misc` selects slot B,
  mainline kernel plus own DTB plus initrd in `boot_b`, rootfs on microSD p3.
- Realme C51 (`CodeVortax/kernel-port`): builds `Image` + dtb on the same fork;
  boot container and chainload U-Boot work, not yet booted on the phone.
- Earlier DSU attempts on this Z2577 hung at the boot logo; no partition was
  written. DSU is not the preferred path.

### Result

Worked: branch, remote fetch, DTS and boot investigation, docs written.
Not done yet: merge of the fork, board DTS, kernel build, any device write.
No failures. No flash or partition write.

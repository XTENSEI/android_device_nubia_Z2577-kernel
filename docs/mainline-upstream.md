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

### Open questions answered from local artifacts

- **Panel fitted: `lcd_gc7272_boe_dzx_mipi_hdp_galaxycore` (GalaxyCore GC7272, BOE
  DZX module, 720x1640, 4 lane, phy clock 1382000 kbps, init code version
  `20251023_hdr_v1`).** `backup/prodnv.bin` holds one calibration file,
  `lcd_gc7272_boe_dzx_mipi_hdp_galaxycore_cms.xml`. No other panel name appears in
  prodnv. `dtbo_a.bin` and `dtbo_b.bin` carry all three panel nodes, so the dtbo
  alone does not select one; prodnv does. `sprd_dsi_panel.c:958-978` selects the
  panel node by `lcd_name=` from the bootloader cmdline, which the bootloader
  fills from the fitted panel.
- **Boot path: slot B.** `boot_b` + `vendor_boot_b` on the inactive slot, slot A
  untouched. This matches the P30 (`boot_b` only) and EZpad M10 (misc selects B,
  kernel + own DTB + initrd in `boot_b`) ports. Z2577 state from
  `romtools/Z2577-ref/bootdump-20261112`: `boot_a`, `init_boot_a/b` are stock,
  `boot_b` is KernelSU patched, `vendor_boot_a/b` are OrangeFox, verification is
  off. Stock `boot_a` and `vendor_boot_a/b` are in `backup/`.
- **DTB handoff:** stock `boot.img` is kernel only. The base DT is the DTBO-wrapped
  image in the `vendor_boot` dtb field (`prebuilt/dtb.img`, 157501 B, magic
  `d7b7ab1e`, FDT at 0x40, `Spreadtrum UMS9230 1H10 SoC`), and the board overlay
  is the `dtbo` partition (`prebuilt/dtbo.img`, 31840 B, swgreene panel nodes).
  `dtb_a.bin` in the backup is empty (all zero), so the bootloader does not use
  the `dtb` partition here. Mainline must therefore pack its own DTBO-wrapped DTB
  into `vendor_boot_b` next to the kernel-only `boot_b` (the Realme C51 port did
  exactly this with v4 headers). Slot B needs its own `vendor_boot_b`; the stock
  `dtbo_b` overlay targets the stock base DT and must not be assumed to apply.
- **Slot selection:** `fastboot set_active b` as the last command (P30), or write
  `misc` (EZpad M10). Unisoc LK retries a failed boot and falls back to slot A on
  the P30; not yet proven on Z2577 LK.
- **UART:** `serial1` is `uart1@0x200b0000`, ttyS1, 115200 in the stock
  `vendor_boot` cmdline. No physical UART pads are known on Z2577. Debug path for
  first boot is ramoops/pstore (`/sys/fs/pstore` exists on stock, `ramoops` and
  `pstore` loaded), a `simple-framebuffer` console, and USB gadget serial
  (`ttyGS0`) from the initramfs.
- **WiFi/BT firmware:** `wcnmodem.bin` is at
  `vendor_nubia_Z2577_lineage/proprietary/odm/firmware/wcnmodem.bin`; stock
  `wcn.dtsi` also names the `wcnmodem` by-name partition and `/vendor/firmware/`.
  Mainline `sprd,sc2355-sipc-wifi` and `btsprdsipc` need the firmware in the
  initramfs `/lib/firmware` path.
- **Charger:** `sc,cx25890_chg` at i2c4 0x6a. The vendor kernel binds it in
  `drivers/vendor/common/sqc_sprd/sqc_bq25890.c` alongside `ti,bq25890_chg`. The
  mainline fork has `bq25890_charger.c` with the TI compatibles only; CX25890
  needs a compatible entry and a probe check, not a new driver.
- **Touch:** vendor kernel has `omnivision_tcm` and `gcore_gc7272_spi` under
  `drivers/vendor/common/touchscreen_v2`. The fork has neither; SPI3 touch needs
  a ported omnivision/gcore driver. Meanwhile touch stays off in the DTS.

### Import of the mainline tree

```sh
git read-tree -u --reset ums9230/ums9230
```

Working tree is now the 7.1.0-rc1 fork tree. `lineage-23.2` still holds the
vendor drop. `CLAUDE.md` and `PLAN.md` stay untracked (excluded).

## 2026-12-29

### Board DTS

Added `arch/arm64/boot/dts/sprd/ums9230-z2577.dts` and its Makefile entry.
Nodes: aliases (uart0/1, mmc0=sdio3 eMMC, mmc1=sdio0 SD, i2c0-7), chosen
stdout serial1, simple-framebuffer 720x1640 at the stock logo buffer
`0x9caa8000`, ramoops, CMA 128 MiB, PWM backlight with the stock level table,
6000 mAh simple-battery from stock `bat0_0`, gpio-keys (power EIC1, vol up EIC4,
vol down AP 124, AI AP 126), eMMC sdio3, SD sdio0, uart1, USB peripheral, vddusb33
always-on, GPU with vddgpu, WCN.

DTB build command:

```sh
make O=/home/andrei/z2577-build abs_srctree=/tmp/z2577-src defconfig
make O=/home/andrei/z2577-build abs_srctree=/tmp/z2577-src sprd/ums9230-z2577.dtb
```

The `abs_srctree=/tmp/z2577-src` override is needed because the repo path has
parentheses and the kernel Makefile does not quote it. The symlink path is safe
for the DTB build.

Result: DTB built clean, 46625 bytes. No errors.

Config note: arm64 `defconfig` has `ARCH_SPRD=y` but not the board drivers
(`SERIAL_SPRD`, `MMC_SDHCI_SPRD`, `PINCTRL_SPRD_UMS9230`, SC27XX MFD and
regulator are unset). Added `arch/arm64/configs/z2577.config` with those.

### Local Image build stopped

Full `defconfig` Image build on this host ran about 20 minutes at `-j4` and was
stopped at the user's request because the machine is slow. No Image was
produced locally. Moved the build to GitHub Actions:
`.github/workflows/mainline-build.yml`, arm64 defconfig + `z2577.config` merge,
`Image` and `sprd/ums9230-z2577.dtb` artifacts, workflow_dispatch and push on
`mainline-upstream`.

No flash, no partition write.

### GitHub Actions build

Pushed `mainline-upstream` (replace of the failed push attempt; old ignored
`bsp/` prebuilt binaries were removed from the import tree first). Run
52423288193 finished with success. Artifacts (`z2577-mainline`):

- `arch/arm64/boot/Image`, 43448832 bytes, sha256
  `b610625732ee5eae810606c88912ff6ad4f8b7de586e5575fe62a3866a20d028`
- `arch/arm64/boot/dts/sprd/ums9230-z2577.dtb`, 46625 bytes, sha256
  `14b6213fc3401f6f5286bc18842e591939ba14c10eefac2014c00d48ec659dfc`

### Recovery: OrangeFox

User uses `OrangeFox-R12.0-Unofficial-Z2577.img` (100 MiB). It is a
`vendor_boot` v4 image: page 4096, ramdisk load address `0x05400000`, dtb
address `0x1f00000`, dtb size 157645 (stock base DT wrapped), vendor ramdisk
3388407 type 0x1 plus 62406719 type 0x2 name `recovery`, cmdline
`console=ttyS1,115200n8 bootconfig`, bootconfig 34 bytes. Same format as stock
`vendor_boot_a.bin` (v4, one 37636752 byte ramdisk, dtb 157501).

OrangeFox currently sits on both `vendor_boot_a` and `vendor_boot_b`. Writing
our own `vendor_boot_b` removes recovery from slot B; slot A keeps OrangeFox.
No flash yet.

### Boot images for slot B

Packed in `/home/andrei/Downloads/z2577-boot-images` from the CI artifacts:

- `boot_b.img` (43454464), header v4, kernel only, empty ramdisk, sha256
  `f0125380be311985e83f5bc849b6dd5c09e25f8a0103bb34a88c599b0e5f6ee6`
- `vendor_boot_b.img` (4923392), header v4, 4096 page, load addrs as stock
  (kernel `0x8000`, ramdisk `0x5400000`, tags `0x100`, dtb `0x1f00000`),
  ramdisk 4865194 gzip, dtb 46689 (DTBO wrapped, magic `d7b7ab1e`, entry
  offset 64), cmdline
  `console=tty0 console=ttyS1,115200n8 loglevel=7 ignore_loglevel bootconfig`,
  sha256 `aab7f006763de4bc6e448f061fe8a06d0584bef2aca99902ee2db7ead725995b`

Initramfs: Alpine 3.20 aarch64 minirootfs, 520 files, custom `/init` (mounts
proc/sys/devtmpfs/tmpfs/devpts/debugfs/pstore, saves dmesg to `/tmp/dmesg.txt`,
shells on tty1, ttyS1, ttyGS0). Includes `/lib/firmware/wcnmodem.bin`.

DTB wrap: 32 byte `dt_table_header` plus one 32 byte `dt_table_entry`, then the
FDT, same as stock `prebuilt/dtb.img`.

Both images verified with `unpack_bootimg`: ANDROID!/VNDRBOOT magic, header 4,
kernel `ARMd` at 0x38, FDT `d00dfeed` at offset 64 in the dtb field.

No flash yet.

### Padding and init fix

`/init` no longer writes 0 to `/sys/class/vtconsole/vtcon1/bind`, so the
framebuffer console stays on. `vendor_boot_b.img` was repacked.

Images padded with zeros to the partition sizes, like the stock dumps:
`boot_b.img` 67108864 sha256
`397de1d7fc706ec6af3c47ba1c666982141ace6c449d83f17bf948ced342c106`,
`vendor_boot_b.img` 104857600 sha256
`470ece5b39cda64c7e94126b3563a41eac1c92c35f53d93670fbc754c1125bf1`.
Unpadded copies kept as `boot_b-unpadded.img` and `vendor_boot_b-unpadded.img`.
Unpack still reads correct kernel 43448832, ramdisk 4865162, dtb 46689.

### First flash attempt: bootloop

2026-12-29. The padded `boot_b.img` and `vendor_boot_b.img` were flashed to
slot B. The phone went into a bootloop. It did not appear on `fastboot devices`
or `adb devices`; the user forced power off, entered fastboot and reflashed the
stock images from `/home/andrei/Downloads/univ_emmc_loader/backup`. Phone works
again. No log was captured, so the cause is unknown. Candidates: DTB handoff
(bootloader refuses or ignores our DTBO-wrapped DTB), missing bootconfig or
cmdline that the UniSoc bootloader expects, or an early kernel failure.

## Panel driver and debug boot image

2026-12-30. The GC7272 BOE DZX panel driver is in
`drivers/gpu/drm/panel/panel-galaxycore-gc7272.c`. It was generated from the
vendor dtsi `lcd_gc7272_boe_dzx_mipi_hdp.dtsi` on `lineage-23.2`: 300 init
commands (0x39 to DCS write, 0x23/0x13 to generic write), sleep-in/2/out,
reset sequence on `ap_gpio 50` active high, mode 720x1640 at 192 MHz, 4 lanes,
hs rate 1382000000, lp rate 20000000, video burst. The DTS now enables `&disp`,
`&dpu` and `&dsi`, adds `panel@0` with the `backlight` phandle, and disables
simple-framebuffer. The config adds DRM_SPRD, DRM_PANEL_GALAXY_GC7272,
DRM_FBDEV_EMULATION, BACKLIGHT_PWM, SPRD_IOMMU and SERIAL_EARLYCON.

Commits: `c6b74b8c2` (panel driver), `6cf886d40` (board enable). CI run
52647041965 passed. Artifacts: `Image` 44374528 sha256
`adea0cce9e1896e163fd0d38d94883eb19e183a6f52d68248f50914c7aca548a`, dtb 46939
sha256 `f9aa3cb770bbc710bc80bde5491f2e816cad96f5e1c0e3b6390bc2a835f36698`.

Debug vendor_boot for slot B: bootconfig is the stock
`androidboot.hardware=ums9230_6h10`, and cmdline adds
`earlycon=sprd_serial,0x200b0000,115200n8`:
`console=tty0 console=ttyS1,115200n8 earlycon=sprd_serial,0x200b0000,115200n8 loglevel=7 ignore_loglevel bootconfig`.
Padded images rebuilt in `/home/andrei/Downloads/z2577-boot-images`:
- `boot_b.img` 67108864 sha256
  `ff10c207decff5e30f887ec9b25c86dba517e6df83f175fc6f58d665d68a8070`
- `vendor_boot_b.img` 104857600 sha256
  `051dc11a82c789e6f23605ffb6fb2c14fc0abf70f4fc896645d2b6d5c67c2e5f`

Old bootloop images kept as `boot_b-old-bootloop.img` and
`vendor_boot_b-old-bootloop.img`. Not flashed.

## Ramoops dump in initramfs and panel command review

2026-12-30. `/init` in the initramfs now copies `/sys/fs/pstore/*` to
`/tmp/pstore`, writes the dump to `/tmp/pstore.txt` and prints it to the
console, tty1 and ttyS1 with clear begin and end markers. The config enables
`CONFIG_PSTORE_CONSOLE=y` and `CONFIG_PSTORE_PMSG=y`. The DTB ramoops node
matches the stock node (`0xfff80000`, size `0x40000`, console, record and pmsg
`0x8000` each). The stock node has no `no-map` either.

Panel driver review against the vendor dtsi:
- initial-command: all 300 commands and the two delays match the vendor array
  in order and value (checked by script).
- unprepare had a bug: it sent sleep-in, then sleep-in2, then sleep-out, so it
  turned the panel back on. Fixed in `90a70b098`: unprepare now sends only
  sleep-in-command. sleep-in2 and sleep-out are not used.
- reset off now follows the vendor `reset-off-sequence <1 20>`: reset GPIO high
  for 20 ms, also on the prepare error path.

CI run 52650384321 passed (`ee16246a7`). New artifacts: `Image` 44397056 sha256
`27ca09fae74c5bbd2b86576e3467c436e7c218036c1eac1698fdf6432021239d`, dtb
unchanged `f9aa3cb770bbc710bc80bde5491f2e816cad96f5e1c0e3b6390bc2a835f36698`.
Repacked padded slot B images (not flashed):
- `boot_b.img` 67108864 sha256
  `e00ffb450de7cde2f0f9b665ea0d405dad9263f134053d119f809d4e0d94eb19`
- `vendor_boot_b.img` 104857600 sha256
  `747c2a2d2f43a9f38406df914a70ab552c4aa2d31c7db72ce0533b0589b0c5ce`

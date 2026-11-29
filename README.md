# Damselette Kernel B2Q

Custom Linux 5.4.274 kernel for **Samsung Galaxy Z Flip3 5G (`SM-F711B` / `b2q`)** running **Stock Android 15 (One UI 7.0)**, built with **KernelSU-Next (`v3.4.0-legacy`, UAPI 5, manual hooks)** and **SuSFS `v2.4.0`**.

## Target Firmware
- **Device:** Galaxy Z Flip3 5G (`SM-F711B`, `b2q`, Qualcomm `sm8350`)
- **OS:** Android 15 / One UI 7.0 (`AP3A.240905.015.A2.F711BTBSIJZF2`)
- **Kernel release string:** `5.4.274-qgki-30959342-abF711BTBSIJZF2` (matches stock `vendor_boot` module `vermagic`)
- **Base source:** Samsung Open Source `SM-F711B_15_Opensource.zip`

## Integrated Features
- **KernelSU-Next (`legacy` @ `465490a2`):** UAPI version `5`, `CONFIG_KSU_MANUAL_HOOK=y` (no kprobes / syscall table patching)
- **SuSFS `v2.4.0`:** `SUS_PATH`, `SUS_MOUNT`, `SUS_KSTAT`, `SPOOF_UNAME`, `ENABLE_LOG`, `HIDE_KSU_SUSFS_SYMBOLS`, `SPOOF_CMDLINE_OR_BOOTCONFIG`, `OPEN_REDIRECT`, `SUS_MAP`, `PRIORITY_UID_FILTER`

## Required Userspace Apps / Modules
1. **Manager APK:** [`KernelSU_Next_v3.4.2_33355-release.apk`](https://github.com/KernelSU-Next/KernelSU-Next/releases/tag/v3.4.2) (matches UAPI 5).
2. **SuSFS Module:** `susfs4ksu-module` compatible with SuSFS `v2.4.0` (`v2.x`).

## Flashing Notes
> **Warning:** Unlocking the bootloader wipes userdata and permanently trips **Knox (`0x1`)** (Samsung Wallet/Pay, Secure Folder, and Knox-reliant apps will stop working). Always back up your stock `boot.img` before flashing.

- **Via TWRP:** Flash `Damselette_Kernel_B2Q-*.zip` (AnyKernel3 replaces only the kernel image in `/dev/block/by-name/boot` without modifying stock ramdisk).
- **Via Odin (without custom recovery):** Extract `boot.img` from your stock `AP_*.tar.md5`, replace its `kernel` with `Image` using `magiskboot` (`magiskboot unpack boot.img`, replace `kernel`, `magiskboot repack boot.img`), pack into a `.tar` archive, and flash via Odin `AP` slot.

## Automated Build
Compiled automatically via GitHub Actions (`.github/workflows/build.yml`) using AOSP Clang `r383902b1` (11.0.2) and AOSP GCC 4.9.

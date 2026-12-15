# Beelink SER5 MAX (Ryzen 7 6800H, Radeon 680M): macOS Sequoia bare metal

Notes from getting macOS Sequoia 15.8.4 running on a Beelink SER5 MAX (Radeon 680M, PCI 1002:1681 rev 02) with graphics acceleration, on the internal NVMe, booting straight into macOS.

The graphics driver is **RembrandtGfx** by caoshiyuan0211-blip ([winmax2-2022-6800u-hackintosh](https://github.com/caoshiyuan0211-blip/winmax2-2022-6800u-hackintosh), commit `87a01b5`, the bare-metal repo). All the hard work is theirs. This repo only documents what was needed on this desktop mini PC with HDMI monitors.

This repo has no Apple software, no AMD firmware, no VBIOS and no serial numbers. Build or dump those yourself.

## What works

| Item | Status |
|---|---|
| Metal acceleration | ✅ |
| HDMI 1080p (portable monitor) | ✅ clean picture |
| HDMI 4K60 (Gigabyte MO32U) | ✅ clean picture, 1440p and 4K native and HiDPI modes, survives reboot |
| Wi-Fi (MT7920, AirportMtkWlan 2.4.5) | ✅ 802.11ax 5 GHz |
| Ethernet (RTL8125, LucyRTL8125) | ✅ |
| Bluetooth Classic (AirPods 4) | ✅ (sometimes needs a forced connect, see `tools/btconn.m`) |
| Bluetooth LE (Logitech MX keyboard and mouse) | ❌ never discovered. The BT USB ID 13d3:3621 is not in AirportMtkBtPatcher's table, and the controller shows as THIRD_PARTY_DONGLE. A Logi Bolt receiver works instead. |
| HDMI audio | ❌ see below |
| Sleep | not used (`pmset sleep 0`) |

## The key findings

1. **BIOS UMA (frame buffer) = 16G, and the augmented VBIOS `vram_info` must match it.**
   - With UMA 4G and a 4G ROM, the HDMI picture was coloured noise. The noise was yellow, blue or pink, and changed between boots.
   - With UMA 16G and a 16G ROM, the picture was clean.
   - A green background in the verbose boot console is the MPCC background colour on a YCbCr HDMI stream. It means the display pipe fetched nothing from memory, so it is a memory/aperture problem and not a cable or PHY problem.
2. **Do NOT use `-rmbhdmi6g`.** It is not needed for 1080p or 4K60 and did not help.
3. **Do NOT boot with `-rmbverbose` when you need logs.** The "dal watermark" lines flood the message buffer and push out the early display init lines.
4. **Use the bare-metal repo's kext, not the VM repo's.**
   - The `macos-kvm-680m` VM kext with the PCI-ID hooks ported over made the NVMe disappear on bare metal (APFS error 6).
5. **The AMI BIOS deletes custom UEFI boot entries** created with `efibootmgr`.
   - Workaround: copy the OpenCore bootstrap (`BOOTx64.efi`) over a loader path the firmware already has an entry for. Here that was the old distro's `\EFI\fedora\shimx64.efi`, plus `\EFI\BOOT\BOOTX64.EFI`.
   - `bless --setBoot` fails under SIP, with error `0xe00002e2`.
6. **To boot straight into macOS with no picker,** use `Misc.Boot.ShowPicker = false` and `ScanPolicy = 0x10F0103`.
   - Without the ScanPolicy change, the ESP showed up as a "NO NAME" entry and became the default.
7. **APFS containers only grow forward.** Space freed *before* the macOS partition cannot be added to it.

### boot-args that work

```
keepsyms=1 ipc_control_port_options=0 agdpmod=pikera -rmbnomode2 -lilubetaall msgbuf=4194304 rtcfx_exclude=58-59,80-AB,B0-B7 -v debug=0x100 alcid=11 bt_pcie_srs=1 bt-transport-override=0
```

### DeviceProperties for the GPU (`PciRoot(0x0)/Pci(0x8,0x1)/Pci(0x0,0x0)`)

`device-id = ff730000`, `ATY,bin_image = <your augmented VBIOS>`, `AAPL,iokit-ignore-ndrv = 1`, `CFG_NO_BOOT_PWDN = 1`, `CFG_USE_AGDC = 0`.

The sanitized full config is in [`efi/config.plist.example`](efi/config.plist.example). Its serials are placeholders and the VBIOS is left empty.

## HDMI audio (not working, notes only)

The HDMI audio function is `1002:1640`. Two things were tried, and neither gave a working output:
- spoofing `device-id = 28ab0000` (Navi 23 HDMI audio) with `hda-gfx = onboard-1`;
- [`kexts/RmbHDAU.kext`](kexts/RmbHDAU.kext), a codeless kext that matches `0x16401002` to `AppleGFXHDAEGController`.

`AppleGFXHDAEGController` never instantiated. It probably needs framebuffer audio support from the display driver.

## Tools

- `tools/setmode.c`: list display modes or set one, from SSH, through CoreGraphics.
  - Build: `clang -arch x86_64 -framework CoreGraphics setmode.c -o setmode`.
  - Run it in the user session: `launchctl asuser $(id -u) ./setmode 3840 2160 1920`.
- `tools/btconn.m`: force a Bluetooth Classic device to connect.
- `tools/btscan.m`: run a Bluetooth inquiry scan.

## Credits

- caoshiyuan0211-blip: RembrandtGfx and the winmax2 bare-metal repo
- youngminz/m8-hackintosh and wzh4869: Rembrandt work on Sequoia and Tahoe
- Arxusion/AirportMtkWlan
- acidanthera: OpenCore, Lilu
- AMD-OSX: AMD_Vanilla

## License

The files in this repo are under the MIT license. The upstream projects keep their own licenses.

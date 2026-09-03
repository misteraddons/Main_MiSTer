# System Profile

`system_profile.txt` provides hardware-specific defaults without requiring the
user to edit `MiSTer.ini`. It is read from the SD-card root after `MiSTer.ini`
and only applied when both USB identity fields match an attached device.

```ini
[MiSTer]
system_vid=0x16d0
system_pid=0x14f7

direct_video=2
hdmi_cec=1
hdmi_cec_wake=1
hdmi_cec_sleep=1
```

The file accepts ordinary `[MiSTer]` settings. Core-specific and video-mode
sections are intentionally ignored: this overlay describes the system, not a
game or display preset. `system_profile=0` in `MiSTer.ini` disables discovery.

On a future combined Nova branch, the same file can also set
`mister_serial=16d0_14f7`. The profile mechanism itself has no serial, shutdown,
or Bluetooth dependency.

# System Profile

`system_profile.txt` provides hardware-specific defaults without requiring the
user to edit `MiSTer.ini`. It is read from the SD-card root after `MiSTer.ini`
and only applied when the USB device named by a section header (or legacy
identity fields) is currently attached.

## Vendor-Specific `[vid:pid]` Sections

Use `[vid:pid]` sections (with optional `0x` prefixes) to scope settings to a
specific attached USB device. Multiple vendor sections can live in the same
file; each block applies only if its `vid:pid` is present under
`/sys/bus/usb/devices`, and sections may share settings using MiSTer's `+`
include-section syntax (`+16d0:1460]`).

```ini
[16d0:14f7]
direct_video=2
hdmi_cec=1
hdmi_cec_wake=1
hdmi_cec_sleep=1

[1209:abcd]
forced_scandoubler=1
```

Unmatched `[vid:pid]` sections, core-specific sections, and video-mode
sections are intentionally ignored: this overlay describes attached hardware,
not a game or display preset. `system_profile=0` in `MiSTer.ini` disables
discovery.

## Legacy `[MiSTer]` Identity Fields

For backward compatibility, a `[MiSTer]` section with explicit `system_vid` and
`system_pid` keys is also supported and applied only when both match an attached
USB device:

```ini
[MiSTer]
system_vid=0x16d0
system_pid=0x14f7

direct_video=2
hdmi_cec=1
```

On a future combined Nova branch, the same file can also set
`mister_serial=16d0_14f7`. The profile mechanism itself has no serial, shutdown,
or Bluetooth dependency.

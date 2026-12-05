# Wild OS Windows mode: Windows draws app windows at up to 60 frames a
# second instead of 30.
#
# Windows caps every Remote Desktop session at 30 frames a second, and
# Windows mode's app windows reach the screen through one. Scrolling and
# dragging inside an app looked sticky next to Wild OS's own windows. The
# cap only matters while something moves: a still window sends nothing.
#
# Sessions pick this up when they start, so it reaches the open session at
# Windows' next restart.
#
# Run by the host in every Windows mode, new or set up before this existed.

$ErrorActionPreference = 'Stop'

$version = '1'
$key = 'HKLM:\SYSTEM\CurrentControlSet\Control\Terminal Server\WinStations'

# Windows reads this as about 60 frames a second (Microsoft's figure).
if ((Get-ItemProperty -Path $key -Name DWMFRAMEINTERVAL -ErrorAction SilentlyContinue).DWMFRAMEINTERVAL -eq 15) {
    'already 60 frames a second'
} else {
    New-ItemProperty -Path $key -Name DWMFRAMEINTERVAL -Value 15 -PropertyType DWord -Force | Out-Null
    '60 frames a second'
}

# Wild OS Windows mode: Remote Desktop settings for app windows.
#
# Windows caps every Remote Desktop session at 30 frames a second, and
# Windows mode's app windows reach the screen through one. Scrolling and
# dragging inside an app looked sticky next to Wild OS's own windows. The
# cap only matters while something moves: a still window sends nothing.
#
# The PC's printers, microphone and camera reach Windows apps through the
# same connection when Settings allows them; Windows is told to take them,
# whatever its edition's default.
#
# Sessions pick this up when they start, so it reaches the open session at
# Windows' next restart.
#
# Run by the host in every Windows mode, new or set up before this existed.

$ErrorActionPreference = 'Stop'

$version = '2'
$key = 'HKLM:\SYSTEM\CurrentControlSet\Control\Terminal Server\WinStations'
$tsp = 'HKLM:\SOFTWARE\Policies\Microsoft\Windows NT\Terminal Services'

# Windows reads this as about 60 frames a second (Microsoft's figure).
New-ItemProperty -Path $key -Name DWMFRAMEINTERVAL -Value 15 -PropertyType DWord -Force | Out-Null

New-Item -Path $tsp -Force | Out-Null
foreach ($n in 'fDisableCpm', 'fDisableAudioCapture', 'fDisableCameraRedir') {
    New-ItemProperty -Path $tsp -Name $n -Value 0 -PropertyType DWord -Force | Out-Null
}
Set-Service -Name Spooler -StartupType Automatic -ErrorAction SilentlyContinue
Start-Service -Name Spooler -ErrorAction SilentlyContinue

'60 frames a second; printers, microphone and camera allowed'

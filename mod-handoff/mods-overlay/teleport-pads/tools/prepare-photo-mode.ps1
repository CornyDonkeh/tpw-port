param(
    [Parameter(Mandatory=$true)][string]$DataFolder,
    [Parameter(Mandatory=$true)][string]$PhotoFolder
)
$ErrorActionPreference = 'Stop'
$photoNormal = [IO.Path]::GetFullPath($DataFolder)
$photoData = [IO.Path]::GetFullPath($PhotoFolder)
if ($photoNormal.TrimEnd('\') -eq $photoData.TrimEnd('\') -or $photoData.StartsWith($photoNormal.TrimEnd('\') + '\', [StringComparison]::OrdinalIgnoreCase)) { throw 'Use a separate photo folder outside the normal data folder.' }
New-Item -ItemType Directory -Force -Path (Join-Path $photoData 'assets') | Out-Null
# Share read-only game assets; keep photo content, configuration and saves separate.
Get-ChildItem -LiteralPath (Join-Path $photoNormal 'assets') -Directory | Where-Object { $_.Name -ne 'teleport-pads' } | ForEach-Object {
    $photoLink = Join-Path $photoData ('assets\' + $_.Name)
    if (-not (Test-Path -LiteralPath $photoLink)) { New-Item -ItemType Junction -Path $photoLink -Value $_.FullName | Out-Null }
}
$photoRides = Join-Path $photoData 'assets\teleport-pads\data\levels\space\rides'
New-Item -ItemType Directory -Force -Path $photoRides | Out-Null
foreach ($photoEntry in @(@('space','telport'),@('jungle','tpjgold'),@('hallow','tphgate'),@('fantasy','tpfcard'))) {
    $photoSource = Join-Path $photoNormal ('assets\teleport-pads\data\levels\' + $photoEntry[0] + '\rides\' + $photoEntry[1])
    $photoTarget = Join-Path $photoRides $photoEntry[1]
    if (-not (Test-Path -LiteralPath $photoTarget)) { Copy-Item -LiteralPath $photoSource -Destination $photoTarget -Recurse }
}
$photoProfile = Join-Path $photoData 'saves\us'
New-Item -ItemType Directory -Force -Path $photoProfile | Out-Null
if (-not (Test-Path -LiteralPath (Join-Path $photoProfile 'save'))) {
    Copy-Item -LiteralPath (Join-Path $photoNormal 'saves\us\save') -Destination (Join-Path $photoProfile 'save') -Recurse
}
$photoConfig = Join-Path $photoData 'launcher.ini'
if (-not (Test-Path -LiteralPath $photoConfig)) {
    $photoSettings = Get-Content -LiteralPath (Join-Path $photoNormal 'launcher.ini') -Raw
    $photoSettings.Replace($photoNormal,$photoData) | Set-Content -LiteralPath $photoConfig
}
Write-Host 'Photo mode ready: all four teleporters are under Rides in a Space park. Saves are separate.'

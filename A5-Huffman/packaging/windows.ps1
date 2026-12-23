# Run in PowerShell 7 from the repository root after building the MSVC x64 Release target.
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true
$qt = $env:QT_ROOT_DIR
$folder = 'A5-Huffman-Windows-x64'
$work = (New-Item -ItemType Directory -Path (Join-Path ([IO.Path]::GetTempPath()) ([guid]::NewGuid()))).FullName
$app = (New-Item -ItemType Directory -Path "$work\$folder").FullName
$out = (New-Item -ItemType Directory -Path dist -Force).FullName
$zip = "$out\$folder.zip"
Copy-Item build-gui/gui/Release/a5_gui.exe $app
Copy-Item "$PSScriptRoot/README.txt" $app

# Fusion uses the Windows platform plugin. Keep the Qt installation off the search path.
& "$qt\bin\windeployqt.exe" --release --no-compiler-runtime --no-translations --no-plugins --no-opengl-sw --no-system-d3d-compiler "$app\a5_gui.exe"
New-Item -ItemType Directory "$app\platforms" | Out-Null
Copy-Item "$qt\plugins\platforms\qwindows.dll" "$app\platforms"
Set-Content -Path "$app\qt.conf" -Encoding ascii -Value '[Paths]', 'Prefix=.', 'Plugins=.'

# App-local MSVC runtime from the Visual Studio redistributable directory.
$vswhere = Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = & $vswhere -latest -products '*' -version '[17.0,18.0)' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
$crt = Get-Item "$vs\VC\Redist\MSVC\14.*\x64\Microsoft.VC143.CRT" | Sort-Object FullName -Descending | Select-Object -First 1
if (!$crt) { throw 'MSVC x64 redistributable directory not found' }
Copy-Item "$($crt.FullName)\*.dll" $app

# Keep the two original Qt source archives available separately from the application.
$hashes = @{
    qtbase = '56001b905601bb9023d399f3ba780d7fa940f3e4861e496a7c490331f49e0b80'
    qtsvg = '35eb516460f00f264eb504baa253432384351cf23fb9980a5857190e8deef438'
}
foreach ($module in $hashes.Keys) {
    $name = "$module-everywhere-src-6.8.3.tar.xz"
    curl.exe --fail --location --retry 3 --max-time 180 "https://download.qt.io/archive/qt/6.8/6.8.3/submodules/$name" -o "$out\$name"
    if ((Get-FileHash "$out\$name" -Algorithm SHA256).Hash -ne $hashes[$module]) { throw "Invalid $name" }
    $licenses = New-Item -ItemType Directory -Path "$app\licenses\$module" -Force
    @'
import pathlib, sys, tarfile
destination = pathlib.Path(sys.argv[2])
with tarfile.open(sys.argv[1]) as archive:
    for item in archive:
        if item.isfile() and '/LICENSES/' in item.name:
            (destination / pathlib.Path(item.name).name).write_bytes(archive.extractfile(item).read())
'@ | python - "$out\$name" "$($licenses.FullName)"
}
foreach ($file in 'Qt6Core.dll','Qt6Gui.dll','Qt6Widgets.dll','Qt6Svg.dll','platforms\qwindows.dll','msvcp140.dll','vcruntime140.dll','licenses\qtbase\LGPL-3.0-only.txt','licenses\qtbase\GPL-3.0-only.txt') {
    if (!(Test-Path "$app\$file")) { throw "Missing $file" }
}

Compress-Archive -Path $app -DestinationPath $zip -CompressionLevel Optimal
Expand-Archive -Path $zip -DestinationPath "$work\中文 测试"
$copy = "$work\中文 测试\$folder"
$env:PATH = "$env:SystemRoot\System32;$env:SystemRoot"
Remove-Item Env:QT_PLUGIN_PATH, Env:QT_QPA_PLATFORM_PLUGIN_PATH, Env:QT_QPA_PLATFORM -ErrorAction SilentlyContinue
$process = Start-Process -FilePath "$copy\a5_gui.exe" -WorkingDirectory $copy -PassThru
try {
    for ($i = 0; $i -lt 80; $i++) {
        Start-Sleep -Milliseconds 250
        $process.Refresh()
        if ($process.HasExited) { throw "Early exit $($process.ExitCode)" }
        if ($process.MainWindowTitle -eq '哈夫曼编码') { break }
    }
    if ($process.MainWindowTitle -ne '哈夫曼编码') { throw 'GUI window did not open' }
    $modules = $process.Modules.FileName
    foreach ($dll in 'Qt6Core.dll','Qt6Gui.dll','Qt6Widgets.dll','Qt6Svg.dll','platforms\qwindows.dll') {
        if ($modules -notcontains "$copy\$dll") { throw "Did not load local $dll" }
    }
    if (!$process.CloseMainWindow() -or !$process.WaitForExit(10000) -or $process.ExitCode -ne 0) {
        throw 'GUI did not close normally'
    }
    Write-Host 'Windows GUI opened and closed successfully from the extracted ZIP.'
} finally {
    if (!$process.HasExited) { $process.Kill() }
}
Get-FileHash $zip -Algorithm SHA256

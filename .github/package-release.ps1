param(
    [Parameter(Mandatory)]
    [ValidateSet('default', 'macos', 'win32', 'x11')]
    [string]$Preset,
    [Parameter(Mandatory)]
    [string]$OutputDirectory
)

$ErrorActionPreference = 'Stop'
$source = Get-Item -LiteralPath (Join-Path $PSScriptRoot '..')
$build = Join-Path $source.Parent.FullName "build-$($source.Name)-$Preset"
$output = New-Item -ItemType Directory -Path $OutputDirectory
cpack --config (Join-Path $build 'CPackConfig.cmake') -C Release -B $output.FullName
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

$extensions = if ($IsWindows) { '.zip', '.msi' } else { '.tar.gz' }
$launcher = if ($IsWindows) { 'grass5.exe' } else { 'grass5' }
$python = if ($IsWindows) { 'python' } else { 'python3' }
$smoke = Join-Path $source.FullName 'tests/installed/smoke.py'

foreach ($extension in $extensions) {
    $packages = @(Get-ChildItem -LiteralPath $output.FullName -File -Filter "grass-*$extension")
    if ($packages.Count -ne 1) {
        throw "Expected one GRASS $extension package, found $($packages.Count)"
    }

    $package = $packages[0]
    if ($env:RUNNER_OS -and $env:RUNNER_ARCH) {
        $arch = $env:RUNNER_ARCH.ToLowerInvariant()
        $expectedName = "grass-$env:RUNNER_OS-$arch$extension"
        if ($package.Name -cne $expectedName) {
            throw "Expected $expectedName, found $($package.Name)"
        }
    }

    $extracted = New-Item -ItemType Directory -Path (Join-Path $output.FullName "check$extension")
    if ($extension -eq '.msi') {
        $log = Join-Path $extracted.FullName 'msiexec.log'
        $arguments = '/a', ('"{0}"' -f $package.FullName), '/qn', '/norestart',
            ('TARGETDIR="{0}"' -f $extracted.FullName), '/l*v', ('"{0}"' -f $log)
        $installer = Start-Process msiexec.exe -ArgumentList $arguments -WindowStyle Hidden -PassThru
        if (!$installer.WaitForExit(180000)) {
            $installer.Kill()
            throw "MSI extraction timed out. See $log"
        }
        if ($installer.ExitCode -ne 0) {
            if (Test-Path -LiteralPath $log) {
                Get-Content -LiteralPath $log -Tail 35
            }
            throw "MSI extraction failed with exit code $($installer.ExitCode)"
        }
    } else {
        Push-Location -LiteralPath $extracted.FullName
        try {
            cmake -E tar xf $package.FullName
            if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
        } finally {
            Pop-Location
        }
    }

    $launchers = @(Get-ChildItem -LiteralPath $extracted.FullName -Recurse -File -Filter $launcher |
        Where-Object { $_.Directory.Name -eq 'bin' })
    if ($launchers.Count -ne 1) {
        throw "Expected one installed launcher in $($package.Name)"
    }
    $prefix = $launchers[0].Directory.Parent.FullName
    if (!(Test-Path -LiteralPath (Join-Path $prefix 'COPYING') -PathType Leaf)) {
        throw "Missing COPYING in $($package.Name)"
    }
    Write-Host "Smoke testing $($package.Name)"
    & $python $smoke $prefix headless
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

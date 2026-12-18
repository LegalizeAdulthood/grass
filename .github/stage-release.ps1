param(
    [Parameter(Mandatory)]
    [ValidateSet('default', 'macos', 'win32', 'x11')]
    [string]$Preset,
    [Parameter(Mandatory)]
    [string]$Prefix
)

$ErrorActionPreference = 'Stop'
$source = Get-Item -LiteralPath (Join-Path $PSScriptRoot '..')
$build = Join-Path $source.Parent.FullName "build-$($source.Name)-$Preset"
if (Test-Path -LiteralPath $Prefix) {
    throw "Install prefix already exists: $Prefix"
}

cmake --install $build --config Release --prefix $Prefix
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

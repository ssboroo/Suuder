[CmdletBinding()]
param(
    [switch]$GenerateMap,
    [switch]$Package
)

$ErrorActionPreference = "Stop"
$ProjectRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
$ProjectFile = Join-Path $ProjectRoot "Suuder.uproject"
$EngineRoot = $env:UE_ROOT

if (-not $EngineRoot) {
    throw "UE_ROOT is not set. Point it to the Unreal Engine 5.6 installation directory."
}
$BuildBat = Join-Path $EngineRoot "Engine\Build\BatchFiles\Build.bat"
$RunUAT = Join-Path $EngineRoot "Engine\Build\BatchFiles\RunUAT.bat"
$EditorCmd = Join-Path $EngineRoot "Engine\Binaries\Win64\UnrealEditor-Cmd.exe"

foreach ($Required in @($ProjectFile, $BuildBat, $RunUAT, $EditorCmd)) {
    if (-not (Test-Path $Required)) { throw "Required Unreal file not found: $Required" }
}

Push-Location $ProjectRoot
try {
    Write-Host "==> Compiling SuuderEditor (Win64 Development)"
    & $BuildBat "SuuderEditor" "Win64" "Development" "-Project=$ProjectFile" "-WaitMutex" "-NoHotReloadFromIDE"
    if ($LASTEXITCODE -ne 0) { throw "Unreal Editor target compilation failed: $LASTEXITCODE" }

    if ($GenerateMap) {
        Write-Host "==> Generating L_SnowRoad with the Unreal Python plugin"
        $PythonScript = Join-Path $ProjectRoot "Content\Python\create_vertical_slice_map.py"
        & $EditorCmd $ProjectFile "-run=pythonscript" "-script=$PythonScript" "-unattended" "-nop4" "-nosplash" "-NullRHI" "-ScriptErrorsAreFatal" "-stdout" "-FullStdOutLogOutput" "-log"
        if ($LASTEXITCODE -ne 0) { throw "Greybox map generation failed: $LASTEXITCODE" }
    }

    if ($Package) {
        $Archive = Join-Path $ProjectRoot "Build\WindowsDemo"
        New-Item -ItemType Directory -Force -Path $Archive | Out-Null
        Write-Host "==> Building, cooking and staging Win64 demo"
        & $RunUAT "BuildCookRun" "-project=$ProjectFile" "-noP4" "-platform=Win64" "-clientconfig=Development" "-build" "-cook" "-stage" "-pak" "-archive" "-archivedirectory=$Archive" "-map=/Game/Maps/L_SnowRoad" "-utf8output"
        if ($LASTEXITCODE -ne 0) { throw "Windows demo packaging failed: $LASTEXITCODE" }
    }
}
finally {
    Pop-Location
}

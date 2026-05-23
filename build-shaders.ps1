param(
    # Optional path to glslc; default assumes it's on PATH
    [string]$Glslc = "glslc"
)

$ErrorActionPreference = "Stop"

$shaderDir = "Shaders"

Write-Host "Using glslc at: $Glslc"
Write-Host "Shader directory: $shaderDir"
Write-Host ""

& $Glslc "$shaderDir\mandelbrot.comp"  -O -o "$shaderDir\mandelbrot.spv"
Write-Host "Built mandelbrot.spv"

& $Glslc "$shaderDir\julia.comp"       -O -o "$shaderDir\julia.spv"
Write-Host "Built julia.spv"

& $Glslc "$shaderDir\BurningShip.comp" -O -o "$shaderDir\BurningShip.spv"
Write-Host "Built BurningShip.spv"

Write-Host ""
Write-Host "All shaders built successfully."
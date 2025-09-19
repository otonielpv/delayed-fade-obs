# Script de instalación para OBS Delayed Fade Plugin
# Ejecutar como Administrador

param(
    [string]$ObsPath = "C:\Program Files\obs-studio"
)

Write-Host "=== Instalador OBS Delayed Fade Plugin ===" -ForegroundColor Cyan
Write-Host "Ruta de OBS: $ObsPath" -ForegroundColor Yellow

# Verificar que OBS existe
if (-not (Test-Path $ObsPath)) {
    Write-Host "ERROR: No se encontró OBS Studio en $ObsPath" -ForegroundColor Red
    Write-Host "Especifica la ruta correcta con: .\install.ps1 -ObsPath 'C:\ruta\a\obs'" -ForegroundColor Yellow
    exit 1
}

# Rutas de destino
$PluginDllPath = "$ObsPath\obs-plugins\64bit"
$PluginDataPath = "$ObsPath\data\obs-plugins\delayed-fade-plugin"

Write-Host "Instalando archivos..." -ForegroundColor Green

try {
    # 1. Copiar el DLL principal
    Write-Host "• Copiando plugin DLL..." -ForegroundColor White
    if (-not (Test-Path $PluginDllPath)) {
        New-Item -Path $PluginDllPath -ItemType Directory -Force | Out-Null
    }
    Copy-Item ".\build_x64\RelWithDebInfo\delayed-fade-plugin.dll" -Destination $PluginDllPath -Force
    
    # 2. Crear carpeta de datos del plugin
    Write-Host "• Creando carpetas de datos..." -ForegroundColor White
    if (-not (Test-Path $PluginDataPath)) {
        New-Item -Path $PluginDataPath -ItemType Directory -Force | Out-Null
    }
    
    # 3. Copiar el shader effect
    Write-Host "• Copiando shader effect..." -ForegroundColor White
    Copy-Item ".\data\delayed_fade.effect" -Destination $PluginDataPath -Force
    
    # 4. Copiar archivos de localización
    Write-Host "• Copiando traducciones..." -ForegroundColor White
    $LocalePath = "$PluginDataPath\locale"
    if (-not (Test-Path $LocalePath)) {
        New-Item -Path $LocalePath -ItemType Directory -Force | Out-Null
    }
    
    Copy-Item ".\data\locale\en-US.ini" -Destination $LocalePath -Force
    Copy-Item ".\data\locale\es.ini" -Destination $LocalePath -Force
    Copy-Item ".\data\locale\es-ES.ini" -Destination $LocalePath -Force
    
    Write-Host "=== INSTALACIÓN COMPLETADA ===" -ForegroundColor Green
    Write-Host ""
    Write-Host "Archivos instalados:" -ForegroundColor Cyan
    Write-Host "✓ Plugin DLL: $PluginDllPath\delayed-fade-plugin.dll" -ForegroundColor White
    Write-Host "✓ Shader: $PluginDataPath\delayed_fade.effect" -ForegroundColor White
    Write-Host "✓ Traducciones: $LocalePath\*.ini" -ForegroundColor White
    Write-Host ""
    Write-Host "SIGUIENTE PASO: Reinicia OBS Studio para usar el plugin" -ForegroundColor Yellow
    
} catch {
    Write-Host "ERROR durante la instalación: $($_.Exception.Message)" -ForegroundColor Red
    Write-Host "Asegúrate de ejecutar PowerShell como Administrador" -ForegroundColor Yellow
    exit 1
}
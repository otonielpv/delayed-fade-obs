# Script para crear paquete de distribución
# Crea una carpeta con todos los archivos necesarios para instalar en otro ordenador

$PackageName = "delayed-fade-plugin"
$PackageDir = ".\$PackageName"

Write-Host "=== Creando paquete de distribución ===" -ForegroundColor Cyan

# Crear carpeta del paquete
if (Test-Path $PackageDir) {
    Remove-Item $PackageDir -Recurse -Force
}
New-Item -Path $PackageDir -ItemType Directory | Out-Null

# Crear subcarpetas
New-Item -Path "$PackageDir\plugin" -ItemType Directory | Out-Null
New-Item -Path "$PackageDir\data" -ItemType Directory | Out-Null
New-Item -Path "$PackageDir\data\locale" -ItemType Directory | Out-Null

Write-Host "• Copiando archivos del plugin..." -ForegroundColor Green

# Copiar DLL
Copy-Item ".\build_x64\RelWithDebInfo\delayed-fade-plugin.dll" -Destination "$PackageDir\plugin\" -Force

# Copiar effect
Copy-Item ".\data\delayed_fade.effect" -Destination "$PackageDir\data\" -Force

# Copiar traducciones
Copy-Item ".\data\locale\*.ini" -Destination "$PackageDir\data\locale\" -Force

# Copiar documentación
Copy-Item ".\README.md" -Destination "$PackageDir\" -Force
Copy-Item ".\INSTALACION.md" -Destination "$PackageDir\" -Force

# Copiar script de instalación
Copy-Item ".\install.ps1" -Destination "$PackageDir\" -Force

# Crear un archivo de versión
$VersionInfo = @"
OBS Delayed Fade Plugin
Versión: 1.0
Fecha: $(Get-Date -Format "yyyy-MM-dd HH:mm")
Compatibilidad: OBS Studio 31.1.2+

Archivos incluidos:
✓ plugin/delayed-fade-plugin.dll (Plugin principal)
✓ data/delayed_fade.effect (Shader)
✓ data/locale/en-US.ini (Inglés)
✓ data/locale/es.ini (Español)
✓ data/locale/es-ES.ini (Español España)
✓ install.ps1 (Script de instalación automática)
✓ README.md (Documentación completa)
✓ INSTALACION.md (Guía de instalación)

Para instalar:
1. Abre PowerShell como Administrador
2. Ejecuta: .\install.ps1
"@

$VersionInfo | Out-File -FilePath "$PackageDir\VERSION.txt" -Encoding utf8

Write-Host "=== PAQUETE CREADO ===" -ForegroundColor Green
Write-Host "Carpeta: $PackageDir" -ForegroundColor Yellow
Write-Host ""
Write-Host "Contenido del paquete:" -ForegroundColor Cyan
Get-ChildItem $PackageDir -Recurse | ForEach-Object {
    $relativePath = $_.FullName.Replace((Get-Item $PackageDir).FullName, "")
    Write-Host "  $relativePath" -ForegroundColor White
}

Write-Host ""
Write-Host "Para distribuir: Comprime la carpeta '$PackageName' en un ZIP" -ForegroundColor Yellow
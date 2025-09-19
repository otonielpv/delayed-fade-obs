# Manual de Instalación para Otro Ordenador

## Archivos que necesitas

Para instalar el plugin en otro ordenador, necesitas estos archivos:

### 1. Plugin principal (DLL)
```
build_x64\RelWithDebInfo\delayed-fade-plugin.dll
```

### 2. Shader (Effect)
```
data\delayed_fade.effect
```

### 3. Traducciones
```
data\locale\en-US.ini
data\locale\es.ini
data\locale\es-ES.ini
```

### 4. Script de instalación (opcional)
```
install.ps1
```

## Opción 1: Instalación Automática (Recomendada)

1. **Copia todos los archivos** a una carpeta en el ordenador destino
2. **Abre PowerShell como Administrador**
3. **Navega** a la carpeta donde copiaste los archivos
4. **Ejecuta el script**:
   ```powershell
   .\install.ps1
   ```
5. **Si OBS está en otra ubicación**:
   ```powershell
   .\install.ps1 -ObsPath "C:\ruta\personalizada\obs-studio"
   ```

## Opción 2: Instalación Manual

### Para OBS instalado normalmente:

1. **Plugin DLL** → Copiar a:
   ```
   C:\Program Files\obs-studio\obs-plugins\64bit\
   ```

2. **Crear carpeta de datos**:
   ```
   C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\
   ```

3. **Copiar shader** → A la carpeta creada:
   ```
   C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\delayed_fade.effect
   ```

4. **Crear carpeta de idiomas**:
   ```
   C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\
   ```

5. **Copiar traducciones** → A la carpeta locale:
   ```
   en-US.ini
   es.ini
   es-ES.ini
   ```

### Para OBS Portable:

Reemplaza `C:\Program Files\obs-studio\` con la ruta de tu instalación portable.

## Comandos PowerShell Manual

Si prefieres hacerlo paso a paso con comandos:

```powershell
# 1. Copiar DLL
Copy-Item "delayed-fade-plugin.dll" -Destination "C:\Program Files\obs-studio\obs-plugins\64bit\" -Force

# 2. Crear carpetas
New-Item -Path "C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale" -ItemType Directory -Force

# 3. Copiar effect
Copy-Item "delayed_fade.effect" -Destination "C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\" -Force

# 4. Copiar traducciones
Copy-Item "en-US.ini" -Destination "C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\" -Force
Copy-Item "es.ini" -Destination "C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\" -Force
Copy-Item "es-ES.ini" -Destination "C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\" -Force
```

## Verificación

Después de la instalación, verifica que existen estos archivos:

```
✓ C:\Program Files\obs-studio\obs-plugins\64bit\delayed-fade-plugin.dll
✓ C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\delayed_fade.effect
✓ C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\en-US.ini
✓ C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\es.ini
✓ C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\es-ES.ini
```

## Solución de Problemas

- **El plugin no aparece**: Verifica que copiaste el DLL y que OBS está cerrado
- **Textos en inglés**: Verifica que los archivos .ini están en la carpeta locale
- **Error de shader**: Verifica que delayed_fade.effect está en la carpeta correcta
- **Permisos**: Asegúrate de ejecutar como Administrador si OBS está en Program Files
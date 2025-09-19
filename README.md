# OBS Delayed Fade Transition Plugin

Plugin de transición para OBS Studio que añade un **fade con retraso configurable**. Permite crear transiciones donde hay una pausa inicial antes de que comience el desvanecimiento gradual entre escenas.

## 🎯 ¿Qué hace este plugin?

El plugin **Delayed Fade** funciona como la transición "Fade" nativa de OBS, pero con una diferencia clave: puedes configurar un **tiempo de espera** antes de que comience el desvanecimiento.

### Comportamiento:
1. **Período de Delay**: Durante este tiempo, se mantiene visible únicamente la escena origen
2. **Período de Fade**: Después del delay, se realiza un desvanecimiento suave hacia la escena destino

### Configuración predictiva:
- **Delay Time 500ms**: Usa 10% del tiempo total para delay
- **Delay Time 1000ms**: Usa 20% del tiempo total para delay  
- **Delay Time 1500ms**: Usa 30% del tiempo total para delay
- **Delay Time 2000ms**: Usa 40% del tiempo total para delay
- **Delay Time 3000ms**: Usa 50% del tiempo total para delay
- **Delay Time 3000ms+**: Usa 60% del tiempo total para delay

### Ejemplo práctico:
- **Delay Time**: 1000ms (configurado en plugin)
- **Duración OBS**: 5000ms (configurada en OBS)
- **Resultado**: 1000ms (20% de 5000ms) de pausa + 4000ms de fade suave

## ⚙️ Configuración

El plugin tiene **un solo parámetro**:

- **Delay Time**: Tiempo de espera en milisegundos (0-5000ms) antes de que comience el fade
- **Duración total**: Se configura en OBS como cualquier otra transición

### Cómo calcular la duración en OBS:

Para obtener el efecto deseado, configura en OBS una duración que permita el delay más el fade:

1. **Decide cuánto delay quieres**: Ej. 1000ms
2. **Decide cuánto fade quieres**: Ej. 4000ms  
3. **Configura en OBS una duración que sea apropiada**: Ej. 5000ms

El plugin automáticamente calculará qué porcentaje usar para delay basándose en la tabla anterior.

## 📦 Instalación

### 🚀 Instalación Automática (Recomendada para otro ordenador)

Si vas a instalar en **otro ordenador**, necesitas estos archivos:
- `delayed-fade-plugin.dll` (plugin principal)
- `delayed_fade.effect` (shader)
- `en-US.ini`, `es.ini`, `es-ES.ini` (traducciones)
- `install.ps1` (script de instalación)

**Pasos:**
1. **Copia todos los archivos** del plugin a una carpeta en el ordenador destino
2. **Abre PowerShell como Administrador**
3. **Ejecuta**:
   ```powershell
   .\install.ps1
   ```
4. **Reinicia OBS Studio**

### 📋 Instalación Manual

#### Para instalación local:

1. **Plugin DLL**:
   ```powershell
   Copy-Item "build_x64\RelWithDebInfo\delayed-fade-plugin.dll" -Destination "C:\Program Files\obs-studio\obs-plugins\64bit\" -Force
   ```

2. **Crear carpetas y copiar archivos de datos**:
   ```powershell
   New-Item -Path "C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale" -ItemType Directory -Force
   
   Copy-Item "data\delayed_fade.effect" -Destination "C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\" -Force
   
   Copy-Item "data\locale\*.ini" -Destination "C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\" -Force
   ```

3. **Reinicia OBS Studio**

#### Para OBS Portable:
Reemplaza `C:\Program Files\obs-studio\` con la ruta de tu instalación portable.

### ✅ Verificación de Instalación

Después de instalar, verifica que existen estos archivos:
```
✓ C:\Program Files\obs-studio\obs-plugins\64bit\delayed-fade-plugin.dll
✓ C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\delayed_fade.effect
✓ C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\en-US.ini
✓ C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\es.ini
✓ C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\es-ES.ini
```

## 🚀 Uso del Plugin

1. **Abrir OBS Studio**
2. **Ir a Configuración de Transiciones**:
   - En el panel "Transiciones de Escena"
   - Hacer clic en el botón **"+"**
   - Seleccionar **"Delayed Fade"**

3. **Configurar la transición**:
   - **Duración**: Configurar en OBS la duración total deseada
   - **Propiedades del Delayed Fade**: Clic derecho → Propiedades
   - **Delay Time**: Establecer el tiempo de espera deseado

4. **Aplicar la transición** entre escenas

### Ejemplos de configuración:

| Delay Time | Duración OBS | Delay Real | Fade Real |
|------------|--------------|------------|-----------|
| 500ms      | 5000ms       | 500ms      | 4500ms    |
| 1000ms     | 5000ms       | 1000ms     | 4000ms    |
| 1500ms     | 5000ms       | 1500ms     | 3500ms    |
| 2000ms     | 5000ms       | 2000ms     | 3000ms    |

## 🛠️ Compilación desde Código Fuente

### Requisitos:
- **CMake 3.16+**
- **Visual Studio 2022** (con herramientas C++)
- **OBS Studio 31.1.2+** (instalado)

### Pasos:

1. **Clonar el repositorio**:
   ```bash
   git clone <url-del-repositorio>
   cd delayed-fade
   ```

2. **Configurar el proyecto**:
   ```bash
   cmake --preset windows-x64
   ```

3. **Compilar**:
   ```bash
   cmake --build --preset windows-x64
   ```

4. **El DLL compilado estará en**:
   ```
   build_x64\RelWithDebInfo\delayed-fade-plugin.dll
   ```

## 📋 Requisitos del Sistema

- **OBS Studio**: Versión 31.1.2 o superior
- **Sistema Operativo**: Windows 10/11 (64-bit)
- **Arquitectura**: x64

## 🔧 Solución de Problemas

### El plugin no aparece en OBS:
1. Verificar que **todos los archivos** estén copiados (DLL + effect + traducciones)
2. Asegurarse de que OBS esté completamente cerrado antes de copiar archivos
3. Verificar que la versión de OBS sea compatible (31.1.2+)
4. Comprobar que no falte el archivo `delayed_fade.effect`

### La transición no funciona como esperado:
1. Verificar que la duración total de la transición en OBS sea suficiente
2. Consultar la tabla de mapeo para entender cómo se distribuye el tiempo
3. Probar con diferentes valores de Delay Time
4. Asegurarse de que el shader esté en la carpeta correcta

### Textos aparecen en inglés:
- Verificar que los archivos `.ini` están en la carpeta `locale`
- Asegurarse de que el archivo para tu idioma existe (`es.ini` para español)

## 📝 Notas Técnicas

- **Audio y Video**: El delay se aplica tanto al audio como al video de manera sincronizada
- **Renderizado**: Utiliza el mismo sistema de shaders que el fade nativo de OBS
- **Rendimiento**: Impacto mínimo en el rendimiento, similar al fade original
- **Mapeo Automático**: El plugin calcula automáticamente qué porcentaje del tiempo usar para delay

## 🤝 Contribución

Este plugin está basado en el template oficial de OBS y utiliza la misma estructura de fade que las transiciones nativas.

## 📄 Licencia

Este proyecto está bajo la misma licencia que OBS Studio.

---

**¿Problemas o sugerencias?** Abre un issue en el repositorio del proyecto.

Successful builds on GitHub Actions will produce build artifacts that can be downloaded for testing. These artifacts are commonly simple archives and will not contain package installers or installation programs.

### Building a Release

To create a release, an appropriately named tag needs to be pushed to the `main`/`master` branch using semantic versioning (e.g., `12.3.4`, `23.4.5-beta2`). A draft release will be created on the associated repository with generated installer packages or installation programs attached as release artifacts.

## Signing and Notarizing on macOS

Basic concepts of codesigning and notarization on macOS are explained in the correspodning [Wiki article](https://github.com/obsproject/obs-plugintemplate/wiki/Codesigning-On-macOS) which has a specific section for the [GitHub Actions setup](https://github.com/obsproject/obs-plugintemplate/wiki/Codesigning-On-macOS#setting-up-code-signing-for-github-actions).

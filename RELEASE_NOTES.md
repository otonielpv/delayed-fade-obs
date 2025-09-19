# Release Notes v1.0.0

## 🎉 OBS Delayed Fade Transition Plugin

Plugin de transición para OBS Studio que añade un **fade con retraso configurable**. Permite crear transiciones donde hay una pausa inicial antes de que comience el desvanecimiento gradual entre escenas.

### ✨ Características

- **⏱️ Delay Configurable**: Tiempo de espera de 0 a 5000ms antes del fade
- **🎯 Timing Preciso**: Mapeo automático para delays exactos
- **🌍 Multiidioma**: Soporte para Español e Inglés
- **🔊 Sincronización**: Audio y video perfectamente sincronizados
- **📦 Instalación Fácil**: Scripts automáticos incluidos
- **⚡ Rendimiento**: Impacto mínimo, basado en shaders nativos de OBS

### 📋 Compatibilidad

- **OBS Studio**: 31.1.2 o superior
- **Sistema**: Windows 10/11 (64-bit)
- **Arquitectura**: x64

### 📊 Configuraciones Recomendadas

| Delay Deseado | Duración en OBS | Resultado |
|---------------|-----------------|-----------|
| 500ms         | 5000ms          | 500ms pausa + 4500ms fade |
| 1000ms        | 6000ms          | 1000ms pausa + 5000ms fade |
| 1500ms        | 7500ms          | 1500ms pausa + 6000ms fade |
| 2000ms        | 8000ms          | 2000ms pausa + 6000ms fade |

### 🚀 Instalación Rápida

1. **Descarga** `delayed-fade-plugin-v1.0.0.zip`
2. **Extrae** los archivos
3. **Ejecuta como Administrador**: `install.ps1`
4. **Reinicia** OBS Studio

### 📝 Instalación Manual

```powershell
# 1. Copiar plugin
Copy-Item "delayed-fade-plugin.dll" -Destination "C:\Program Files\obs-studio\obs-plugins\64bit\" -Force

# 2. Crear carpetas y copiar datos
New-Item -Path "C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale" -ItemType Directory -Force
Copy-Item "delayed_fade.effect" -Destination "C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\" -Force
Copy-Item "*.ini" -Destination "C:\Program Files\obs-studio\data\obs-plugins\delayed-fade-plugin\locale\" -Force
```

### 🛠️ Uso

1. **Añadir Transición**: En OBS, clic en "+" en Transiciones → "Delayed Fade"
2. **Configurar Duración**: En OBS, establecer duración total deseada
3. **Configurar Delay**: Clic derecho en la transición → Propiedades → Delay Time
4. **¡Listo!**: Aplicar entre escenas

### 🔧 Compilación desde Código

```bash
# Clonar repositorio
git clone https://github.com/otonielpv/delayed-fade-obs.git
cd delayed-fade-obs

# Configurar y compilar
cmake --preset windows-x64
cmake --build --preset windows-x64
```

### 🐛 Problemas Conocidos

- Ninguno reportado en esta versión

### 📞 Soporte

- **Issues**: [GitHub Issues](https://github.com/otonielpv/delayed-fade-obs/issues)
- **Documentación**: Ver README.md e INSTALACION.md en el repositorio

### 📄 Licencia

Este proyecto está bajo la misma licencia que OBS Studio.

---

**¿Te gusta el plugin?** ⭐ ¡Dale una estrella al repositorio!
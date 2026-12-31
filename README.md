# FLUX - Multi-Instrument VST (v0.1.0, Etapa 1)
Dj. Nelson "El Niño"

## Compilar en Windows 10/11
Opcion A, en tu PC:
1. Instala Visual Studio 2022 Community ("Desarrollo para el escritorio con C++"), CMake y Git.
2. Doble clic en `compilar_windows.bat` (la primera vez descarga JUCE).

Opcion B, sin instalar nada: sube el CONTENIDO de esta carpeta (incluida `.github`) a un
repositorio de GitHub, abre Actions > FLUX Windows y descarga el artefacto `FLUX-VST3-Windows`.

## Instalar
Copia la carpeta `FLUX.vst3` a `C:\Program Files\Common Files\VST3` y vuelve a escanear
plugins (FL Studio: Options > Manage plugins > Find installed plugins).

## Que funciona
- Interfaz principal escalable y pestañas Play, Libreria, Piano Roll, Edit, Store
- Diez categorias seleccionables
- Teclado con raton y MIDI, teclas iluminadas, octavas, velocidad, polifonia, sustain, acorde mayor
- Pitch bend (+/-2 semitonos) y pedal de sustain
- Volumen, pan, medidores, voces y CPU
- Esfera que analiza por FFT el audio real de salida
- Guardado del estado con el proyecto

## Que NO esta hecho
- Instrumentos y muestras: suena un unico oscilador de prueba en todas las categorias (Etapa 3)
- Presets (0 instalados), buscador, favoritos (Etapas 2-3)
- Fotos de las categorias distintas de Guitar (Etapa 2)
- Efectos, amp, cabinet, mic, modulacion, Edit (Etapa 4)
- Piano Roll (5), Slide y automatizacion (6), WAV y arrastre (7)
- Sincronizacion de tempo/transporte, mod wheel, aftertouch, otros MIDI CC
- Instalador (9)

## Verificacion
Compilado y probado solo en Linux (`Tests/FluxTest.cpp`). NO probado en Windows ni en
FL Studio, Cubase o Ableton.

## Antes de vender
- "Fender Twin" es marca registrada: usa un nombre propio o consigue licencia.
- Las fotos son recortes de tu imagen de referencia, en baja resolucion. Sustituyelas en
  `Assets/` por fotos sobre las que tengas derechos.
- JUCE requiere cumplir su licencia (https://juce.com/get-juce).

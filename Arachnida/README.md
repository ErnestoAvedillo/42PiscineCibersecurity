# Arachnida

Proyecto introductorio de **web scraping** y **metadatos** (Cybersecurity Piscine).

Consta de dos programas:

| Programa   | Qué hace |
|------------|----------|
| `spider`   | Descarga las imágenes de una web, opcionalmente de forma recursiva. |
| `scorpion` | Analiza ficheros de imagen y muestra sus metadatos (atributos básicos, EXIF y ubicación GPS). |

Extensiones soportadas por ambos: `.jpg`, `.jpeg`, `.png`, `.gif`, `.bmp`.

---

## Requisitos

- [`uv`](https://docs.astral.sh/uv/) (recomendado) o Python 3.14 con `pip`
- Librerías: [`requests`](https://pypi.org/project/requests/) y [`Pillow`](https://pypi.org/project/pillow/)

Las dependencias y la versión de Python están declaradas en `pyproject.toml`; `uv.lock` fija las versiones exactas.

## Instalación

```bash
git clone <url-del-repositorio> arachnida
cd arachnida

# Los dos programas deben ser ejecutables
chmod +x spider scorpion
```

### Opción A: con uv (recomendada)

```bash
# Crea .venv, descarga Python 3.14 si hace falta e instala requests y Pillow
uv sync

# Activa el entorno para usar ./spider y ./scorpion directamente
source .venv/bin/activate
```

Sin activar el entorno, también se pueden ejecutar con `uv run`:

```bash
uv run ./spider https://example.com
uv run ./scorpion data/*
```

### Opción B: con pip

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install requests Pillow
```

Los scripts usan `uv` en su primera línea (`#!/usr/bin/env -S uv run --script`), así que sin uv hay que ejecutarlos con el intérprete de forma explícita:

```bash
python3 spider https://example.com
python3 scorpion data/*
```

---

## Spider

```
./spider [-r] [-l N] [-p PATH] URL
```

### Opciones

| Opción    | Descripción | Por defecto |
|-----------|-------------|-------------|
| `-r`      | Descarga recursiva: sigue los enlaces de la página y descarga también sus imágenes. | desactivado |
| `-l N`    | Profundidad máxima de la descarga recursiva. Requiere `-r`. | `5` |
| `-p PATH` | Directorio donde se guardan las imágenes. Se crea si no existe. | `./data/` |
| `URL`     | Página inicial. Debe empezar por `http://` o `https://`. | — |
| `-h`      | Muestra la ayuda. | — |

### Ejemplos

```bash
# Solo las imágenes de la página indicada (sin recursión)
./spider https://example.com

# Recursivo con la profundidad por defecto (5)
./spider -r https://example.com

# Recursivo hasta profundidad 2, guardando en ./imagenes
./spider -r -l 2 -p ./imagenes https://example.com

# Las opciones se pueden agrupar
./spider -rl 2 https://example.com
```

### Funcionamiento

- **Profundidad:** la página inicial es el nivel 0. Sin `-r` solo se analiza el nivel 0; con `-r` se visitan los enlaces hasta el nivel `N` (recorrido en anchura).
- **Imágenes detectadas:** el atributo `src` de las etiquetas `<img>` y los enlaces `<a href>` que apuntan a un fichero con extensión de imagen.
- **Mismo dominio:** solo se siguen enlaces del mismo dominio que la URL inicial, para no recorrer internet entero. Las imágenes sí se descargan aunque estén en otro dominio (por ejemplo, un CDN).
- **Sin duplicados:** cada página se visita una sola vez y cada URL de imagen se descarga una sola vez.
- **Nombres repetidos:** si ya existe un fichero con el mismo nombre, se guarda como `nombre_1.jpg`, `nombre_2.jpg`…
- **Redirecciones:** los enlaces relativos se resuelven contra la URL final tras las redirecciones.

### Límites de seguridad

| Límite | Valor |
|--------|-------|
| Tiempo de espera por petición | 10 s |
| Tamaño máximo por imagen | 10 MB |
| Tamaño máximo por página HTML | 10 MB |

- Los enlaces que no son HTML (PDF, ZIP, vídeos…) se descartan al leer las cabeceras, sin descargar el contenido.
- El nombre del fichero se limpia de rutas (`../`) para que nunca se escriba fuera del directorio de destino.
- Un enlace roto, un error de red o una imagen demasiado grande se notifican y el programa continúa.

---

## Scorpion

```
./scorpion FILE1 [FILE2 ...]
```

Recibe uno o varios ficheros de imagen y muestra sus metadatos por pantalla.

### Ejemplos

```bash
# Un fichero
./scorpion foto.jpg

# Varios ficheros
./scorpion foto.jpg logo.png animacion.gif

# Todas las imágenes descargadas por spider
./scorpion data/*
```

### Información mostrada

1. **Atributos básicos**
   - Fechas del fichero: creación (si el sistema la proporciona), última modificación y último acceso
   - Formato, dimensiones, modo de color y número de fotogramas (GIF animados)
2. **Metadatos del formato:** información propia de cada formato (DPI, versión de GIF, chunks de texto PNG…).
3. **Datos EXIF:** marca y modelo de la cámara, software, fecha en que se tomó la foto (`DateTimeOriginal`), exposición, ISO, flash…
4. **Ubicación GPS:** si la imagen la contiene, se muestran las coordenadas en grados decimales y un enlace a Google Maps.

Los valores binarios que no son texto (por ejemplo `MakerNote`) se muestran como `<binary data, N bytes>`.

### Ejemplo de salida

```
Verified image: data/foto.jpg
Basic image information:
  Created   :not available on this system
  Modified  :2017-04-27 12:30:30
  Accessed  :2026-11-28 17:16:24
  Format    :JPEG
  Dimensions:3264 x 1836 px
  Color mode:RGB
  Frames    :1
Printing metadata for data/foto.jpg...
  dpi: (72, 72)
...
EXIF data:
  Make: SAMSUNG
  Model: SM-G531F
  DateTimeOriginal: 2017:04:27 12:30:29
  MakerNote: <binary data, 110 bytes>
GPS data:
  Location: not available
=====END OF FILE DETAILS=====
```

### Gestión de errores

Cada fichero se procesa de forma independiente; un error en uno no detiene el resto.

| Caso | Mensaje |
|------|---------|
| Sin argumentos | `Usage: scorpion FILE1 [FILE2 ...]` |
| El fichero no existe | `File does not exist: ...` |
| Extensión no soportada | `Unsupported file type: ...` |
| No es una imagen válida (aunque tenga extensión de imagen) | `Failed to verify image: ...` |
| La imagen no tiene EXIF | `No EXIF data found` |

### Notas

- **Fecha de creación:** en Linux el sistema de ficheros no guarda la fecha de creación (`st_ctime` es la fecha del último cambio de metadatos del fichero, no de creación). Además, la fecha del fichero corresponde al momento en que se descargó. La fecha real en que se tomó la foto es la etiqueta EXIF `DateTimeOriginal`.
- **EXIF y formatos:** normalmente solo los JPEG contienen EXIF. En PNG, GIF y BMP es habitual que solo aparezcan los atributos básicos.
- **GPS:** muchas webs y redes sociales eliminan el EXIF (y la ubicación) al subir una imagen. Para probarlo, usa una foto de móvil con la ubicación activada, transferida como fichero, o imágenes de prueba públicas como las de [`ianare/exif-samples`](https://github.com/ianare/exif-samples).

---

## Estructura del proyecto

```
.
├── spider          # Programa 1: descarga de imágenes
├── request_url.py  # Petición HTTP de páginas HTML (con límites)
├── get_links.py    # Separa enlaces en imágenes y páginas
├── my_parser.py    # Parser HTML que extrae <img src> y <a href>
├── scorpion        # Programa 2: análisis de metadatos
├── pyproject.toml  # Dependencias y versión de Python (uv)
├── uv.lock         # Versiones exactas de las dependencias
└── README.md
```

## Uso responsable

Usa `spider` únicamente en webs propias o con autorización, y respeta los términos de uso de cada sitio. Los metadatos pueden revelar información personal (ubicación, dispositivo, fechas): trátalos con cuidado.

# Diseño de interfaz: Sistema Residentes (ITR)

Propuesta visual para `app/` (Qt 6 Widgets), adaptada al plan de trabajo. Diseño aprobado el 28 de noviembre de 2026; la maqueta de referencia de Inicio y Seguimiento está en [`vista-previa.html`](vista-previa.html). Toma la estructura de tres referencias (dashboard de facturas con master-detail, buscador de vuelos con tarjetas horizontales y dashboard educativo con sidebar flotante) y la ajusta a lo que el sistema realmente hace: una sola PC, operada por la coordinación, sobre `sr/api.h`.

## Principios de adaptación

1. **La coordinación es la usuaria principal.** Según el plan, los alumnos no usan la PC; la coordinación carga sus documentos. Por eso el inicio y los flujos se diseñan para la Coordinadora. Administrador y Asesor reusan las mismas pantallas con menos módulos (RF-18). El Alumno no tiene pantalla en v1.
2. **Todo debe poder hacerse en Qt Widgets.** QSS para colores, radios, bordes y pestañas; `QPainter` solo para 4 widgets propios (ver abajo). Nada de blur ni sombras grandes.
3. **Solo se muestra lo que el contrato tiene.** No hay fotos en el modelo de datos: se usan iniciales en círculo. Las etapas (RF-07) son texto libre mientras no exista la lista oficial, así que el timeline agrupa por estado de documentos, no por nombre de etapa.
4. **Un solo acento.** El color vivo solo marca estado, acción primaria y progreso. Todo lo demás es neutro o azul marino.

## Identidad visual

| Token | Claro | Oscuro | Uso |
| --- | --- | --- | --- |
| `fondo` | `#F4F7FA` | `#0F1626` | Fondo de la ventana |
| `superficie` | `#FFFFFF` | `#18223A` | Tarjetas |
| `borde` | `#E3E8EF` | `#26324D` | Borde de 1 px en tarjetas y campos |
| `marino` | `#1B2A4A` | `#22335A` | Contenedores de jerarquía: sidebar, lista master, tarjeta OpenKM |
| `marino-2` | `#24365E` | `#2B3F6B` | Fila seleccionada y hover dentro de lo marino |
| `texto` | `#141B2B` | `#E9EEF6` | Texto principal |
| `texto-2` | `#6B7689` | `#93A0B8` | Etiquetas y texto secundario |
| `acento` | `#D4F24A` | `#D4F24A` | Botón primario, pestaña activa, progreso; el texto encima siempre es `#141B2B` |
| `aviso` | `#F2A93B` | `#F2A93B` | En revisión o próximo a vencer |
| `error` | `#E5484D` | `#FF6369` | Con observaciones o atrasado |

- Tipografía: **Fira Sans** para la interfaz y **Fira Code** para datos (matrículas, claves, versiones, fechas del historial). Las dos TTF se incluyen en el instalador, con Segoe UI y Consolas como respaldo. Títulos de pantalla en 28 px peso 500, cifras KPI en 30 px, cuerpo en 14 px y nada por debajo de 12 px.
- Radios: 20 px en contenedores grandes, 14 px en tarjetas internas, 6 px en etiquetas de estado. Solo los botones, las pestañas y los filtros son píldoras redondas.
- Estados: etiqueta con relleno sólido y texto (`En revisión` en ámbar con texto oscuro, `Con observaciones` en rojo con texto blanco, `Aprobado` en acento). **Sin** puntos de color a la izquierda ni barras o bordes de acento en tarjetas o en el ítem activo del menú, que se marca con relleno claro sobre el marino.
- Iconos: una sola familia de línea (Lucide en SVG, licencia ISC), 18 px.
- Modo claro y oscuro: dos hojas QSS (`claro.qss`, `oscuro.qss`) generadas desde los mismos tokens; el interruptor está en la barra superior y la elección se guarda en `QSettings`.
- Sin emojis ni puntos de color sueltos como indicador de estado: el estado siempre es una píldora con texto.

## Estructura de la ventana

```text
┌──────────┬───────────────────────────────────────────────────────┐
│ Sidebar  │ Barra superior: título · búsqueda global (RF-14) ·    │
│ flotante │ claro/oscuro · usuario                                │
│ (marino) ├───────────────────────────────────────────────────────┤
│          │                                                       │
│ perfil   │                 Pantalla del módulo                   │
│ + rol    │                 (QStackedWidget)                      │
│          │                                                       │
│ módulos  │                                                       │
│ por rol  │                                                       │
│          │                                                       │
│ [OpenKM] │                                                       │
└──────────┴───────────────────────────────────────────────────────┘
```

**Sidebar flotante (del mockup 3).** Contenedor marino separado 16 px del borde y con radio de 20 px. Arriba van las iniciales, el nombre y una píldora con el rol (Coordinadora, Asesor interno, Asesor externo, Administrador). Debajo, los módulos que `sr::permitido(rol, accion)` autoriza; el activo lleva fondo claro con texto marino. Abajo va la tarjeta fija **Formatos oficiales · OpenKM** (RF-08), que abre un menú con los `tipo_documento` y su `url_openkm` y los abre con `QDesktopServices::openUrl`. Así reemplaza al "Help center" del mockup.

**Barra superior (del mockup 1).** Título de la pantalla a la izquierda. Búsqueda global (RF-14) en un campo píldora que abre los resultados agrupados por alumnos, proyectos, asesores y documentos. A la derecha, el interruptor claro/oscuro y el menú de usuario (cambiar contraseña, cerrar sesión).

## Módulos por rol (RF-18)

| Módulo | Coordinadora | Asesor | Administrador |
| --- | --- | --- | --- |
| Inicio | Sí | Sí (solo sus residentes) | Sí |
| Seguimiento | Sí | Solo consulta y evaluar | No |
| Estudiantes (RF-03) | Sí | No | No |
| Banco de proyectos (RF-04, 15) | Sí | Consulta | No |
| Asesores (RF-05) | Sí | No | No |
| Fechas (RF-06) | Sí | Consulta | No |
| Reportes (RF-17) | Sí | No | No |
| Usuarios (RF-02) | No | No | Sí |

La tabla se ajusta cuando se confirmen los roles (decisión abierta en el plan).

## Pantallas

### 1. Inicio de la Coordinadora (mockup 3 + franja del mockup 1)

- **Fila de KPI**, cuatro tarjetas blancas: Residentes activos, Documentos por revisar, Con observaciones y Evaluaciones en los próximos 7 días. Cada una se puede pulsar y lleva a Seguimiento con ese filtro.
- **Franja del periodo** (mockup 1): una barra por mes del periodo activo (Ago–Dic o Ene–Jun). Cada mes muestra una barra con la proporción de residentes al corriente (acento rayado), en revisión (aviso) y atrasados (error), las tres cifras escritas debajo (sin leyenda de cuadritos) y las iniciales apiladas de los atrasados debajo (máximo 4 y "+N"). Al pulsar un mes se abre Seguimiento filtrado por ese mes. Se calcula con `fecha_actividad` y el estado de `entrega_documento` (RF-07, RF-11).
- **Columna derecha:** mini calendario del mes con los días que tienen `fecha_actividad` marcados, y debajo la lista "Próximas fechas" (RF-06).
- **Columna izquierda inferior:** "Por revisar", los 5 documentos más antiguos en estado *Entregado*, con un botón Revisar que abre el expediente en Seguimiento.

**Variante para el Asesor:** la misma pantalla limitada a sus residentes. Los KPI cambian a Mis residentes, Evaluaciones pendientes y Próxima evaluación, y los **anillos de progreso de 1ª, 2ª y 3ª evaluación** (que la propuesta original ponía en el Alumno) se muestran por cada residente suyo (RF-12).

### 2. Seguimiento: documentos y evaluaciones (mockup 1, master-detail)

Es el bloque central y reemplaza las tablas grises del primer prototipo.

- **Arriba:** pestañas píldora con contador, Todos · Pendientes · En revisión · Con observaciones · Completados (RF-11, RF-13). La activa lleva el acento. A su lado van los filtros píldora: Carrera (Industrial / TIC), Periodo y Asesor.
- **Contenedor marino**, con dos columnas:
  - **Izquierda (master):** lista de residentes. Cada fila muestra iniciales, nombre, matrícula, carrera y una píldora de estado; la seleccionada se resalta con `marino-2`. Es un `QListView` con delegate propio, paginado con el backend.
  - **Derecha (detalle):** panel claro que cambia sin navegar.
    1. Encabezado: nombre, matrícula, carrera, proyecto (clave y título), empresa, asesor interno y externo, y la etapa actual (RF-07).
    2. Tres tarjetas internas: **1ª, 2ª y 3ª evaluación**, con calificación, fecha y quién evaluó, o "Sin capturar" (RF-12).
    3. Documentos de la residencia: una fila por `tipo_documento` obligatorio con versión, fecha y estado (RF-09, RF-11).
    4. Al seleccionar un documento, su historial de versiones y de cambios de estado con observaciones (RF-19).
    5. Barra de acciones inferior: **Cargar documento** (RF-09, RF-10), **Aprobar** (acento), **Pedir correcciones**, que pide observaciones obligatorias (RF-13), y **Capturar calificación**, visible solo para el asesor asignado (RF-16).

### 3. Banco de proyectos F31 (mockup 2)

- **Barra de búsqueda blanca** con campo de texto y píldoras: Carrera (Industrial / TIC / Ambas), Periodo y Disponibilidad (Libre / Asignado). Botón primario **Registrar proyecto** (RF-04).
- **Resultados** con contador ("Resultados (25)") y tarjetas horizontales: clave, título, empresa, carrera requerida, asesor, estado y los botones Ver detalle y **Asignar residente** (acento) (RF-15).
- **Panel derecho marino** (como el mapa del mockup 2, sin mapa): resumen del periodo, con proyectos libres frente a asignados y el reparto por carrera.

### 4. Asesores (mockup 2)

La misma barra de búsqueda, con píldoras Interno / Externo y Departamento. Cada tarjeta horizontal muestra nombre, número de empleado o empresa, tipo, cuántos residentes tiene asignados y los botones Ver perfil y Asignar (RF-05).

### 5. Pantallas de formulario (Estudiantes, Usuarios, Fechas)

Lista en una tarjeta blanca con búsqueda y paginación. El formulario se abre en un panel lateral derecho de 420 px, en lugar del esquema de formulario arriba y tabla abajo. Los errores se validan en línea bajo cada campo (RNF-01) y el mensaje del `Result` va en un aviso superior.

### 6. Reportes (RF-17)

Tarjetas de reporte con nombre, descripción y periodo. Al abrir una, se ve la tabla con el botón **Exportar CSV**.

### 7. Inicio de sesión (RF-01)

Pantalla dividida: a la izquierda un panel marino con el nombre del sistema y del instituto, y a la derecha el formulario sobre blanco. Después de 5 intentos fallidos se muestra el mensaje de bloqueo del backend.

## Widgets propios (`app/widgets/`)

| Widget | Se dibuja con | Se usa en |
| --- | --- | --- |
| `AnilloProgreso` | `QPainter::drawArc` | Evaluaciones del Asesor y tarjetas de evaluación |
| `FranjaPeriodo` | `QPainter`, rectángulos con rayado | Inicio de la Coordinadora |
| `Iniciales` (y grupo apilado) | `QPainter::drawEllipse` + texto | Sidebar, listas, franja |
| `PildoraEstado` | `QLabel` con QSS por propiedad `estado` | Todas las listas |
| `DelegadoResidente` | `QStyledItemDelegate` | Lista master de Seguimiento |

El resto (tarjetas, pestañas píldora, botones y campos) es QSS sobre widgets estándar.

## Qué queda fuera de v1

- La pantalla del Alumno (anillos propios, "mis pendientes" y calendario personal) queda documentada para la futura versión web, porque en v1 los alumnos no usan la PC.
- Las fotos de perfil, porque no están en el modelo de datos.
- La franja por nombre de etapa espera la lista oficial de etapas (RF-07).

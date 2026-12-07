# Plan de QA: Sistema Residentes

Plan de pruebas por fases, sin fechas, como `plan-de-trabajo.md`. Nace del reporte del cliente sobre la versión 1.0.1: un proyecto asignado a dos alumnas seguía como "Libre" en *Propuestas libres*, y una alumna entraba y no veía ningún proyecto. Las dos cosas son de funcionamiento básico, así que antes de agregar pruebas se explica por qué las que había no las vieron.

## Por qué se pasaron

Antes de este plan había 126 pruebas de backend y 130 comprobaciones de la interfaz (`--prueba`), todas en verde. Ninguna podía ver estos errores, por tres huecos de enfoque:

1. **Se probaba cada servicio por separado, no el camino de un rol a otro.** Las pruebas de `residencias->guardar` revisaban que la residencia se guardara, pero no qué pasaba después con el proyecto en el banco. Las de `usuarios->guardar` revisaban que la cuenta se creara, pero nadie entraba después con esa cuenta para ver qué le aparecía. Cada pieza estaba bien; el error estaba entre dos piezas.
2. **Los datos de ejemplo ya venían "bien armados".** Las pruebas de la interfaz entraban con `21580123`, una cuenta que ya era el número de control de una alumna con residencia. Nunca se creó una alumna desde cero por las pantallas, que es justo lo que hizo el cliente. Con datos de ejemplo correctos, una regla que falta no se nota.
3. **Se revisaba que los formularios abrieran y cerraran, no que guardaran.** Por ejemplo, la prueba del formulario de asesores comprobaba que ya no pedía el número de empleado, pero no lo enviaba; si lo hubiera enviado habría visto que el backend lo seguía exigiendo (otro error de la 1.0.1, ver H-01).

Además, las pruebas solo entraban con la cuenta de coordinación o de administrador en la mayoría de los flujos. Lo que ve un alumno o un asesor casi no se probó, y ahí estuvo la mayoría de lo que encontró este QA.

## Principios

- **Punta a punta entre roles.** Cada requerimiento se prueba con el rol que captura y con el rol que debe ver el resultado, cada uno con su propia cuenta.
- **Desde cero.** Los escenarios crean sus propios datos (estudiantes, cuentas, asesores, proyectos) como lo haría el administrador, en vez de apoyarse en los datos de ejemplo.
- **Por las pantallas.** Lo que el usuario captura en un formulario se envía de verdad y se revisa lo que guarda.
- **Los dos backends.** Los escenarios del backend son los mismos para el simulado y para MySQL (`tests/escenario_*.h`), así no pueden diferir.
- **Lo que no puede pasar también se prueba.** Un alumno no debe ver lo de otro alumno, ni un asesor lo de residentes que no son suyos.
- **Cada error encontrado deja una prueba** que falla antes de la corrección y pasa después.

## Fases

### Fase 0: entorno

En Linux (Claude Code en la nube o la PC de Caleb): MySQL 8, backend con `linux-core` y la interfaz con Qt 6.4 (bajando a 6.4 el `find_package` solo en local) y `QT_QPA_PLATFORM=offscreen`.

- Las pruebas de MySQL usan una cuenta propia para `sr_test`; la de instalación (`InstalacionPrueba`) cambia la contraseña de `sr_app` en cada corrida, así que no deben compartir cuenta.
- Las pruebas de MySQL comparten la base `sr_test`: se corren en serie (`sr_tests` directo, o `ctest -j1`). Con `ctest -j4` chocan entre sí y fallan o se saltan.

### Fase 1: matriz requerimiento × rol

Cada requerimiento funcional contra los cinco roles. ✔ = puede, ✘ = no debe poder, "suyo" = solo lo de sus residencias. La última columna dice dónde queda probado.

| RF | Qué | Admin | Coordinación | Asesor (int./ext.) | Alumno | Prueba |
| --- | --- | --- | --- | --- | --- | --- |
| RF-01 | Iniciar sesión, bloqueo a los 5 intentos, desactivada, contraseña propia | ✔ | ✔ | ✔ | ✔ (usuario = número de control) | `probarCuentas`, `--prueba` 1-2 y 8 |
| RF-02 | Crear, editar, desactivar, restablecer cuentas | ✔ | ✘ | ✘ | ✘ | `probarCuentas`, `--prueba` 5b y 8 |
| RF-03 | Registrar y editar estudiantes | ✔ | ✔ | ver | sus propios datos | `probarCicloCompleto`, `--prueba` 5 y 8 |
| RF-04, RF-15 | Proyectos y banco: registrar, consultar, Libre / En curso | ✔ | ✔ | ver | ver | `probarProyectoCompartido`, `--prueba` 8 |
| RF-05 | Asesores y su cuenta; asignar a la residencia | ✔ | ✔ (sin ligar cuentas) | ver | sus asesores | `probarCicloCompleto`, `probarCuentas`, `--prueba` 8 |
| RF-06 | Fechas generales y propias | ✔ | ✔ | ver | ver (las suyas) | `probarCicloCompleto`, `probarAislamiento` |
| RF-07 | Etapa de cada residencia | ✔ | ✔ | ver suyo | ver suyo | `probarCicloCompleto` |
| RF-08 | Formatos en OpenKM | ✔ | ✔ | ✔ | ✔ | `--prueba` 6 (navegación) |
| RF-09, RF-10 | Cargar documento ligado a residencia y formato | ✔ | ✔ | ✘ | suyo | `probarCicloCompleto`, `probarAislamiento`, `--prueba` 8 |
| RF-11 | Entregados y pendientes | ✔ | ✔ | suyo | suyo | `probarCicloCompleto`, `probarAislamiento` |
| RF-12, RF-16 | Calificar la 1.ª, 2.ª y 3.ª evaluación | ✔ (por el asesor) | ✘ | suyo, a su nombre | ver suyo | `probarCicloCompleto`, `probarAislamiento` |
| RF-13 | Estados: Entregado → En revisión → Con correcciones / Completado | ✔ | ✔ | ✘ | ve el estado | `probarCicloCompleto`, `--prueba` 3 y 8 |
| RF-14 | Búsqueda | ✔ | ✔ | documentos solo suyos | documentos solo suyos | `probarAislamiento`, `--prueba` 6 |
| RF-17 | Reportes | ✔ | ✔ | ✘ | ✘ | `probarCicloCompleto` |
| RF-18 | Permisos por rol y por residencia | — | — | — | — | `probarAislamiento`, `test_permisos.cpp` |
| RF-19 | Historial y versiones | ✔ | ✔ | suyo | suyo | `probarCicloCompleto`, `probarAislamiento` |

### Fase 2: flujos cruzados en el backend

`tests/escenario_ciclo_completo.h`, en los dos backends (`EscenarioMock.*` y `EscenarioMySql.*`):

- **Ciclo completo** (`probarCicloCompleto`): el administrador da de alta cuentas, asesores sin número de empleado, estudiantes, propuesta y asignación; la alumna entra y ve su residencia, proyecto, fechas y pendientes; los asesores ven solo a sus residentes; la alumna entrega; coordinación lo ve por revisar, pide correcciones; la alumna lo ve y sube la versión 2; coordinación completa; los asesores califican a su nombre y nadie más puede; reportes y búsqueda incluyen lo capturado.
- **Aislamiento** (`probarAislamientoEntreRoles`): otro alumno y un asesor que no es el suyo no pueden leer ni escribir nada de una residencia ajena por ningún método (residencia, fechas propias, entregas, pendientes, versiones, historial, archivo, calificaciones, búsqueda, carga de documentos).
- **Cuentas** (`probarCuentas`): cuenta de asesor sin ligar, cambio de la cuenta ligada, cambio de contraseña, desactivar, bloqueo y desbloqueo, y que otros roles no administren.
- **Proyecto compartido** (`probarProyectoCompartido`, de PR 39): el reporte del cliente.

### Fase 3: flujos por la interfaz

`--prueba`, sección 8 ("Punta a punta entre roles"), con el backend simulado: todo se captura por los formularios.

1. El administrador registra una estudiante, intenta registrar otra con el mismo número de control, crea la cuenta de la alumna (y comprueba que una cuenta que no es su número de control se rechaza), crea la cuenta de una asesora interna, registra a la asesora sin número de empleado ligada a su cuenta, registra la propuesta y la asigna.
2. La propuesta deja de salir en *Propuestas libres*.
3. La alumna entra con su número de control: cae en *Mi residencia*, ve su nombre, su proyecto y a su asesora, y el siguiente paso le habla a ella.
4. La alumna sube su documento desde el siguiente paso; coordinación lo ve por revisar y pide correcciones; la alumna ve que debe corregir.
5. La asesora entra y ve a su residente, y solo a ella.

Sección 9 ("Listas largas"): 230 estudiantes; la lista los muestra todos.

### Fase 4: bordes y datos

Probado:

- Número de control repetido al registrar (H-06).
- Más de 200 registros en una lista (H-07).
- Cuenta de alumno que no es su número de control, o de un número no registrado (PR 39).
- Formato completado que no acepta otra versión; versión vieja que ya no cambia de estado.
- Usuario con espacios alrededor al iniciar sesión.

Por probar en la siguiente vuelta:

- Acentos y ñ en nombres de archivo y rutas de documentos en Windows (hay prueba en Linux con "ñ"; falta en NTFS con la ruta real de `ProgramData`).
- Un asesor que cambia de interno a externo cuando ya tiene residentes asignados como interno: hoy se permite y la residencia queda con un "interno" que es externo.
- Reasignar una residencia a otro proyecto: el proyecto anterior se queda "En curso" aunque ya no tenga residentes.
- Respaldo y restauración con documentos cargados por alumnos (no solo por coordinación).

### Fase 5: Windows e instalador (la corre Said)

Lo que no se puede correr en la nube:

- `ctest --preset windows-debug` con `sr_test` creada, para que `MySqlPrueba.*` y `EscenarioMySql.*` corran en MSVC en vez de saltarse.
- `SistemaResidentes.exe --prueba` en Windows (la CI ya lo corre con el backend simulado; falla si alguna comprobación falla).
- Instalador en la VM limpia (`installer/README.md`): instalar la versión nueva encima de la 1.0.1 y comprobar que `sr_base migrar` aplica las migraciones nuevas sin error.
- En la VM, con `modo=mysql`, repetir a mano la sección 8 de `--prueba`: registrar estudiante, cuenta, asesora, propuesta, asignar, entrar como la alumna, subir un PDF con acentos en el nombre, revisarlo como coordinación, entrar como la asesora.

### Fase 6: antes de cada release

1. Linux: `sr_tests` en serie con MySQL, instalación y respaldo; todo en verde y nada saltado.
2. Linux: `--prueba` con 0 fallas.
3. CI de Windows en verde (incluye `--prueba` y el instalador).
4. Fase 5 en la VM si el release toca `db/migraciones`, `installer/` o el arranque de la app.
5. Si el cliente reporta un error, primero una prueba que lo reproduzca en un escenario punta a punta y luego la corrección.

## Hallazgos de esta vuelta

| Id | Qué pasaba | Gravedad | Corrección |
| --- | --- | --- | --- |
| H-00 | Proyecto asignado seguía "Libre"; alumna sin proyecto (reporte del cliente) | Alta | PR 39 |
| H-01 | Registrar un asesor interno desde la pantalla fallaba con "Escribe el número de empleado": el formulario ya no lo pide pero el backend y la base lo seguían exigiendo | Alta | PR 40 (el PR 38 de Said, renumerado a la migración 004 porque chocaba con la 003 de PR 39) |
| H-02 | Un alumno podía leer la residencia, documentos, historial, archivos y calificaciones de otro alumno, y cargar documentos en su residencia, si conocía el id; un asesor podía leer los de residentes que no eran suyos; la búsqueda mostraba documentos de todos (RF-18, RNF-10) | Alta | PR 41 |
| H-03 | El expediente del alumno salía sin su nombre ni sus asesores ("?" y "—"): el backend no le dejaba leer sus propios datos | Alta | PR 41 |
| H-04 | El siguiente paso del alumno decía "Revisa el F37 que subió la coordinación", "Le pediste cambios a…" o "Contacta a…", como si fuera coordinación | Alta | PR 42 |
| H-05 | El alumno entraba al tablero de coordinación ("documentos esperando tu revisión", "Contáctalos esta semana"); el asesor veía "Esperan que los revises y apruebes" aunque no aprueba | Media | PR 42 |
| H-06 | "Registrar estudiante" con un número de control que ya existía reemplazaba en silencio los datos del otro estudiante | Media | PR 43 |
| H-07 | Las listas pedían 500 registros pero el backend entrega máximo 200 por página: con más de 200 estudiantes, proyectos, asesores, usuarios o residencias, los demás no salían (ni para asignarlos) | Media | PR 44 |
| H-08 | PR 38 y PR 39 traían cada uno una migración 003 con el mismo número en la tabla `migracion`: con los dos, `sr_base migrar` fallaba | Alta (solo si se fusionaban así) | PR 40 |
| H-09 | El proyecto solo guardaba el asesor interno: no había dónde capturar al asesor externo (de la empresa) al registrar o editar una propuesta (reporte de Caleb, 1.0.2) | Alta | PR 47 (contrato v4), PR de backend (migración 005) y PR de interfaz |
| H-10 | Con una base sin todas las migraciones, la app abría y algunas reglas fallaban con "Algún dato no es válido o es demasiado largo", sin decir por qué (así se ve un asesor interno sin número de empleado si falta la 004). Ahora la app avisa al abrir y dice que corran `sr_base migrar` | Media | PR de backend |

## Cómo correr todo

```sh
# Backend y escenarios (MySQL en serie; cuenta propia para sr_test)
cmake --preset linux-core && cmake --build --preset linux-core
SR_TEST_MYSQL_USUARIO=sr_prueba SR_TEST_MYSQL_CONTRASENA=... \
SR_TEST_MYSQL_ADMIN_USUARIO=... SR_TEST_MYSQL_ADMIN_CONTRASENA=... \
  ./build/linux-core/tests/sr_tests

# Interfaz
QT_QPA_PLATFORM=offscreen ./build/<preset con la app>/app/SistemaResidentes --prueba
```

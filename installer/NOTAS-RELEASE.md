Prototipo del sistema de seguimiento de Residencias Profesionales del Instituto Tecnológico de Reynosa, para una sola PC con Windows 10/11 (x64).

## Instalación

1. Instala **MySQL Server 8.4 LTS** con el instalador oficial (MSI), como servicio de Windows.
2. Corre `SistemaResidentes-Setup-v*.exe` como administrador. El asistente crea la base, el usuario `sr_app`, el administrador inicial, `C:\ProgramData\SistemaResidentes\config.ini` y la tarea de respaldo diario.
3. Entra con el usuario `admin` y la contraseña que pusiste en el asistente (también pide la de root de MySQL).

## Qué incluye

- Los 19 requerimientos funcionales: usuarios y roles, alumnos, proyectos y Banco de Proyectos, asesores, fechas y etapas, carga de documentos con SHA-256, versiones, estados e historial, evaluaciones, búsqueda global, reportes con exportación a CSV, y las pantallas de Inicio y Seguimiento.
- `sr_base` para instalar, migrar, respaldar y restaurar la base (ver `docs/manual-tecnico.md`).

## Cambios en 1.0.3

- **Banco de proyectos**: al registrar o editar un proyecto ya se puede elegir su asesor externo (de la empresa), además del interno. La lista muestra los dos, y "Asignar residente" los propone para la residencia. Los proyectos que ya tenían residente toman el asesor externo de su residencia al actualizar.
- **Reporte de proyectos**: columnas "Asesor interno" y "Asesor externo".
- **Base de datos al día**: si a la base le falta alguna actualización, la app lo dice al abrir y explica cómo correr `sr_base migrar`, en vez de fallar después con "Algún dato no es válido".

**Al actualizar desde 1.0.2**: corre el instalador nuevo encima; aplica la migración 005 (`sr_base migrar`) sin borrar datos.

## Cambios en 1.0.2

Correcciones del reporte del cliente y del QA de punta a punta (ver `docs/plan-de-qa.md`):

- **Banco de proyectos**: al asignar un residente, el proyecto deja de estar "Libre" y sale de Propuestas libres. Los proyectos ya asignados se corrigen solos al actualizar.
- **Cuentas de alumno**: el nombre de usuario debe ser su número de control y el estudiante debe estar registrado; así la alumna ve su proyecto al entrar. Las cuentas de alumno creadas con otro nombre hay que volver a crearlas con el número de control.
- **Asesores**: ya se puede registrar un asesor interno sin número de empleado.
- **Seguridad**: cada alumno solo ve y carga documentos en su propia residencia, y cada asesor solo ve a sus residentes, en todas las pantallas y en la búsqueda.
- **Vista del alumno**: entra directo a "Mi residencia", con su nombre, su proyecto y sus asesores, y "Tu siguiente paso" le dice qué entregar o corregir.
- **Estudiantes**: registrar un número de control que ya existe avisa en vez de reemplazar los datos del otro estudiante.
- **Listas**: con más de 200 estudiantes, proyectos, asesores o usuarios, ahora salen todos.

**Al actualizar desde 1.0.1**: corre el instalador nuevo encima; aplica las migraciones 003 y 004 (`sr_base migrar`) sin borrar datos.

## Cambios en 1.0.1

- El asesor ve y abre los documentos que sube la coordinación: botón **Abrir** en cada documento y en cada versión del historial, y "Tu siguiente paso" le indica revisar el archivo y capturar la evaluación.
- Asesores: se quitó el campo "Número de empleado".
- Se usa "Número de control" en lugar de "Matrícula" en todas las pantallas.
- La ventana se ve bien maximizada y en pantallas de 768 px de alto; si el menú lateral no cabe, se desplaza.

## Documentación

- Manual de usuario: `docs/manual-usuario.md` (también en PDF).
- Manual técnico, para quien continúe el proyecto: `docs/manual-tecnico.md`.

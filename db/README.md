# Base de datos

- Cada sentencia termina con `;` al final de su línea, sin comentarios después: las pruebas aplican los archivos partiéndolos así.
- `migraciones/`: esquema en archivos numerados (`001_esquema.sql`, `002_...sql`). Se aplican en orden y nunca se editan una vez en `main`. La tabla `migracion` registra cuáles ya se aplicaron.
- `semillas/`: datos iniciales. Se pueden volver a correr sin duplicar nada.
  - `001_catalogos.sql`: formatos oficiales (`tipo_documento`). Va también en la instalación.
  - `9xx_*.sql`: **solo desarrollo y pruebas** (p. ej. `admin`/`admin2026`). El instalador nunca las aplica.

El modelo de datos (10 tablas) está descrito en `docs/plan-de-trabajo.md`, sección "Modelo de datos en MySQL".

## Base local para desarrollo

Requiere MySQL 8.4 (funciona desde 8.0.19). Los comandos usan `source`, así que sirven igual en PowerShell y en Linux. Corre todo desde la raíz del repositorio.

```sql
-- 1. Como root (mysql -u root -p): las dos bases y el usuario de la app.
CREATE DATABASE sistema_residentes CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci;
CREATE DATABASE sr_test            CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci;
CREATE USER 'sr_app'@'localhost' IDENTIFIED BY 'elige-una-contraseña';
GRANT SELECT, INSERT, UPDATE, DELETE ON sistema_residentes.* TO 'sr_app'@'localhost';
GRANT ALL PRIVILEGES ON sr_test.* TO 'sr_app'@'localhost';  -- las pruebas recrean tablas
```

```sh
# 2. Esquema y semillas, en orden, en cada base (aquí sistema_residentes).
mysql -u root -p sistema_residentes -e "source db/migraciones/001_esquema.sql"
mysql -u root -p sistema_residentes -e "source db/migraciones/002_fechas_ligadas.sql"
mysql -u root -p sistema_residentes -e "source db/semillas/001_catalogos.sql"
mysql -u root -p sistema_residentes -e "source db/semillas/900_desarrollo.sql"
```

La contraseña de `sr_app` va en tu `config.ini` (nunca en el repositorio). La app nunca usa `root` (RNF-10).

Para empezar de cero: `DROP DATABASE sistema_residentes;` y repetir los pasos.

### Datos de demostración (opcional)

`db/demostracion/datos.sql` llena la base con los mismos datos del backend simulado: usuarios de
prueba por rol, 8 alumnos, 4 asesores, 5 proyectos, 3 residencias de AGO-DIC 2026 con fechas,
entregas en varios estados, historial y evaluaciones. Sirve para presentar o tomar capturas con
`modo=mysql` y que se vea igual que con `modo=mock`.

```sh
mysql -u root -p sistema_residentes -e "source db/demostracion/datos.sql"
```

- Va después de las migraciones y de las semillas 001 y 900. Se puede volver a correr.
- Las entregas no tienen archivo en disco: abrir uno responde `archivo`, igual que en el mock.
- Nunca en la PC de la universidad: `sr_base` no lo aplica y las pruebas solo lo cargan en
  `DemostracionPrueba`, que compara MySQL contra el mock respuesta por respuesta. Si cambias los
  datos del mock (`core/src/mock/`), cambia este archivo en el mismo PR.

## Instalación en la PC de la universidad (`sr_base`)

`sr_base` (se compila junto con el backend, en `core/herramienta/`) hace todo lo anterior de una vez, sin la semilla de desarrollo. Lo llama el instalador; también se puede correr a mano:

```sh
# Contraseñas por variable de entorno (o las pide en la terminal):
#   SR_MYSQL_CONTRASENA = la de root de MySQL;  SR_ADMIN_CONTRASENA = la del administrador inicial
sr_base instalar --db db --config C:\ProgramData\SistemaResidentes\config.ini ^
                 --documentos C:\ProgramData\SistemaResidentes\documentos --admin admin
sr_base migrar --db db    # al actualizar la app: solo aplica las migraciones nuevas
```

`instalar`:
1. Crea la base (`utf8mb4_0900_ai_ci`) y el usuario `sr_app@localhost` con una contraseña aleatoria y permisos solo de datos (RNF-10).
2. Aplica las migraciones que no estén en la tabla `migracion` y las semillas menores a 900.
3. Crea el administrador inicial si la base no tiene ninguno.
4. Escribe `config.ini` con `modo=mysql`.

Se puede volver a correr sin perder datos, pero **cada corrida cambia la contraseña de `sr_app`** y reescribe `config.ini`. No lo apuntes a tu `sr_app` de desarrollo: usa `--base` y un `config.ini` aparte.

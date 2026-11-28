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
mysql -u root -p sistema_residentes -e "source db/semillas/001_catalogos.sql"
mysql -u root -p sistema_residentes -e "source db/semillas/900_desarrollo.sql"
```

La contraseña de `sr_app` va en tu `config.ini` (nunca en el repositorio). La app nunca usa `root` (RNF-10).

Para empezar de cero: `DROP DATABASE sistema_residentes;` y repetir los pasos.

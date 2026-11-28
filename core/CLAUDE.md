# core/ (backend, Caleb)

- C++20 estándar. Prohibido incluir Qt o `<windows.h>`: este código también compila en Linux.
- Cada servicio de `sr/api.h` tiene dos implementaciones:
  - `src/mock/` en memoria, con datos de ejemplo realistas; la usa la interfaz mientras no hay MySQL.
  - `src/mysql/` real, con MySQL Connector/C++ (API clásica `jdbc`).
- Toda función pública valida el permiso con `permitido(sesion.rol, Accion::...)` antes de tocar datos
  y regresa `codigo::kNoAutorizado` si no lo tiene.
- Las excepciones del conector se atrapan dentro del servicio y se convierten en `Result::error`
  con un mensaje en español para el usuario.

## Migraciones
- Archivo nuevo por cambio: `db/migraciones/NNN_descripcion.sql` (número siguiente, tres dígitos).
- Nunca edites una migración que ya está en `main`; crea otra.
- Tablas InnoDB, `utf8mb4`, llaves foráneas explícitas.

## Pruebas
- Cada servicio nuevo llega con su prueba en `tests/` (GoogleTest).
- Las pruebas del mock no necesitan MySQL; las de `MySql*` usan la base `sr_test`
  y se saltan (`GTEST_SKIP`) si no hay conexión.

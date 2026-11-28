# Sistema Residentes (ITR)

Prototipo de escritorio para una PC con Windows: C++20 + Qt 6 Widgets + MySQL 8.4.
Automatiza el seguimiento de Residencias Profesionales del Instituto Tecnológico de Reynosa.
El plan completo (requerimientos, fases, división de tareas) está en `docs/plan-de-trabajo.md`.

## Capas
- `core/` = backend nativo (Caleb). Nunca incluye Qt.
- `app/`  = interfaz Qt (Said). Nunca escribe SQL; solo usa `sr/api.h`.
- `core/include/sr/api.h` es el contrato: no lo cambies sin que te lo pidan;
  si hace falta, propón el cambio y para. Un cambio al contrato va en su propio PR
  (rama `contrato/...`) y actualiza el mock en el mismo PR.

## Comandos
- Windows (necesita Visual Studio 2022, Qt 6 y la variable `VCPKG_ROOT`):
  - Configurar: `cmake --preset windows-debug`
  - Compilar:   `cmake --build --preset windows-debug`
  - Pruebas:    `ctest --preset windows-debug`
- Linux, solo backend y pruebas: `cmake --preset linux-core && cmake --build --preset linux-core && ctest --preset linux-core`
- Base local: aplicar `db/migraciones/*.sql` en orden y luego `db/semillas/*.sql` con `mysql`.

## Reglas
- Mensajes al usuario en español. Errores como `Result`, sin excepciones hacia `app/`.
- SQL solo con consultas preparadas. Nada de contraseñas en el repo (`config.ini` está en `.gitignore`).
- Ramas `back/`, `front/`, `contrato/`, `db/`, `fix/`. Un PR por función, revisado por el otro.
- Commits en español con prefijo: `feat(alumnos): ...`, `fix(login): ...`, `db: ...`, `docs: ...`.
- Nombres de dominio en español (`Alumno`, `Residencia`), términos técnicos en inglés (`Result`, `Service`).
- Si descubres algo que el otro necesita saber (una regla de negocio, un comando), agrégalo a este archivo en el mismo PR.

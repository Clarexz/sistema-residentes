# Base de datos

- `migraciones/`: esquema en archivos numerados (`001_esquema.sql`, `002_...sql`). Se aplican en orden y nunca se editan una vez en `main`.
- `semillas/`: catálogos (tipos de documento, etapas) y el usuario administrador inicial.

El modelo de datos (10 tablas) está descrito en `docs/plan-de-trabajo.md`, sección "Modelo de datos en MySQL". La migración `001` es tarea de la fase 0.

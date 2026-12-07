-- Migración 003 (v1.0.2): un proyecto con residente asignado ya no es una propuesta libre.
-- Hasta la v1.0.1, asignar un residente no sacaba el proyecto del banco, y seguía saliendo
-- como "Libre" en Propuestas libres. Desde ahora lo hace residencias->guardar; esto arregla
-- los proyectos que ya se asignaron.
--   sr_base migrar   (o: mysql -u root -p sistema_residentes < db/migraciones/003_...sql)

UPDATE proyecto p
SET p.en_banco = 0
WHERE p.en_banco = 1 AND EXISTS (SELECT 1 FROM residencia r WHERE r.proyecto_id = p.id);

INSERT INTO migracion (numero, descripcion) VALUES (3, 'Proyectos asignados fuera del banco');

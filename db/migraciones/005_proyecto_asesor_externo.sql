-- Migración 005 (v1.0.3): el proyecto guarda también su asesor externo (de la empresa).
-- Hasta la v1.0.2 solo tenía el asesor interno sugerido (asesor_id). A los proyectos que ya
-- tienen residentes se les pone el asesor externo de su residencia, si tienen uno.
--   sr_base migrar   (o: mysql -u root -p sistema_residentes < db/migraciones/005_...sql)

ALTER TABLE proyecto ADD COLUMN asesor_externo_id BIGINT NULL AFTER asesor_id, ADD CONSTRAINT fk_proyecto_asesor_externo FOREIGN KEY (asesor_externo_id) REFERENCES asesor (id) ON DELETE SET NULL;

UPDATE proyecto p SET p.asesor_externo_id = (SELECT MIN(r.asesor_externo_id) FROM residencia r WHERE r.proyecto_id = p.id) WHERE p.asesor_externo_id IS NULL;

INSERT INTO migracion (numero, descripcion) VALUES (5, 'Asesor externo del proyecto');

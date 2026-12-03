-- Migración 003: el número de empleado ya no es obligatorio para los asesores internos
-- (la interfaz dejó de pedirlo). Sigue siendo único cuando se captura.
--   mysql -u root -p sistema_residentes < db/migraciones/003_asesor_sin_num_empleado.sql

ALTER TABLE asesor DROP CHECK ck_asesor_interno_con_empleado;

INSERT INTO migracion (numero, descripcion) VALUES (3, 'Asesor interno sin número de empleado obligatorio');

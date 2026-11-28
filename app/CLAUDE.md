# app/ (interfaz Qt 6, Said)

- Qt 6 Widgets. Prohibido escribir SQL o incluir el conector de MySQL: todo dato pasa por `sr/api.h`.
- Las pantallas del documento `Primer_Prototipo` son referencia visual (menú lateral oscuro,
  formularios arriba y tabla abajo), no código a reutilizar.
- `Conversion.h` es el único lugar que convierte entre tipos del contrato y de Qt
  (`QString::fromStdString`, `toStdString()`, modelos de tabla).

## Pantalla nueva
1. Formulario en `ui/<Modulo><Pantalla>.ui` con Qt Designer.
2. Clase en `pantallas/<modulo>/` que recibe el `sr::Backend` y la `sr::Sesion`.
3. Registrar la pantalla en el menú lateral, visible solo si `sr::permitido(rol, accion)` lo autoriza.
4. Mostrar `Result::mensaje` cuando `ok == false`; nunca mostrar texto técnico al usuario.
5. Probarla con el backend simulado (`modo=mock`) con 0, 1 y muchos registros.

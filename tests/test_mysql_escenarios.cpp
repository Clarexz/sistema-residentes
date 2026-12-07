// Escenarios de punta a punta entre roles contra MySQL (ver escenario_ciclo_completo.h).
#include "escenario_asesor_externo.h"
#include "escenario_ciclo_completo.h"
#include "mysql_prueba.h"

using namespace sr;

namespace {
class EscenarioMySql : public prueba::MySqlPrueba {};
}  // namespace

TEST_F(EscenarioMySql, CicloCompletoEntreRoles) { prueba::probarCicloCompleto(*b, admin()); }
TEST_F(EscenarioMySql, AislamientoEntreRoles) { prueba::probarAislamientoEntreRoles(*b, admin()); }
TEST_F(EscenarioMySql, Cuentas) { prueba::probarCuentas(*b, admin()); }
TEST_F(EscenarioMySql, AsesorExternoEnProyectoYResidencia) { prueba::probarAsesorExterno(*b, admin()); }

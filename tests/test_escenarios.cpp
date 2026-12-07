// Escenarios de punta a punta entre roles con el backend simulado (ver escenario_ciclo_completo.h).
#include <gtest/gtest.h>

#include "escenario_asesor_externo.h"
#include "escenario_ciclo_completo.h"

using namespace sr;

namespace {

class EscenarioMock : public ::testing::Test {
protected:
    void SetUp() override {
        auto r = crearBackend(Config{});
        ASSERT_TRUE(r.ok) << r.mensaje;
        b = r.valor;
    }
    Sesion admin() { return b->auth->iniciarSesion("admin", "admin2026").valor; }
    std::shared_ptr<Backend> b;
};

}  // namespace

TEST_F(EscenarioMock, CicloCompletoEntreRoles) { prueba::probarCicloCompleto(*b, admin()); }
TEST_F(EscenarioMock, AislamientoEntreRoles) { prueba::probarAislamientoEntreRoles(*b, admin()); }
TEST_F(EscenarioMock, Cuentas) { prueba::probarCuentas(*b, admin()); }
TEST_F(EscenarioMock, AsesorExternoEnProyectoYResidencia) { prueba::probarAsesorExterno(*b, admin()); }

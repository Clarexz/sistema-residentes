#include <gtest/gtest.h>

#include "sr/api.h"

TEST(Contrato, ResultExitoNoTraeError) {
    auto r = sr::Result<int64_t>::exito(42);
    EXPECT_TRUE(r.ok);
    EXPECT_EQ(r.valor, 42);
    EXPECT_TRUE(r.codigo.empty());
}

TEST(Contrato, ResultErrorTraeCodigoYMensaje) {
    auto r = sr::Result<sr::Alumno>::error(sr::codigo::kNoEncontrado, "No existe la matrícula.");
    EXPECT_FALSE(r.ok);
    EXPECT_EQ(r.codigo, "no_encontrado");
    EXPECT_EQ(r.mensaje, "No existe la matrícula.");
}

TEST(Contrato, CrearBackendNoLanzaExcepciones) {
    sr::Config config;
    EXPECT_NO_THROW({
        auto r = sr::crearBackend(config);
        // Mientras no exista el mock, debe responder con un error, no con un puntero nulo "exitoso".
        if (r.ok) {
            EXPECT_NE(r.valor, nullptr);
        } else {
            EXPECT_FALSE(r.mensaje.empty());
        }
    });
}

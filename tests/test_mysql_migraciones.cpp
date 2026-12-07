// Migraciones: que la app reconozca una base vieja y que la 005 llene el asesor externo de los
// proyectos que ya tenían residentes.
#include <regex>

#include "mysql_prueba.h"

using namespace sr;

namespace {

class MigracionesPrueba : public prueba::MySqlPrueba {
protected:
    void ejecutar(const std::string& sentencia) {
        mysql::Conexion c(config);
        std::unique_ptr<sql::Statement> st(c.obtener().createStatement());
        st->execute(sentencia);
    }
    int64_t numero(const std::string& consulta) {
        mysql::Conexion c(config);
        std::unique_ptr<sql::Statement> st(c.obtener().createStatement());
        std::unique_ptr<sql::ResultSet> rs(st->executeQuery(consulta));
        return rs->next() ? rs->getInt64(1) : -1;
    }
};

}  // namespace

// No necesita servidor: la constante de la app sigue a los archivos de db/migraciones.
TEST(MigracionesArchivos, LaAppPideLaUltimaMigracion) {
    int ultima = 0;
    const std::regex nombre(R"((\d{3})_.*\.sql)");
    for (const auto& e : std::filesystem::directory_iterator(
             std::filesystem::path(SR_RAIZ_REPO) / "db" / "migraciones")) {
        std::smatch m;
        const std::string archivo = e.path().filename().string();
        if (std::regex_match(archivo, m, nombre)) ultima = std::max(ultima, std::stoi(m[1]));
    }
    EXPECT_EQ(ultima, mysql::kUltimaMigracion)
        << "sube kUltimaMigracion (core/src/mysql/conexion.h) con cada migración nueva";
}

TEST_F(MigracionesPrueba, BaseConMigracionesPendientesAvisaAlAbrir) {
    ASSERT_TRUE(crearBackend(config).ok);
    ejecutar("DELETE FROM migracion WHERE numero = " + std::to_string(mysql::kUltimaMigracion));
    auto r = crearBackend(config);
    ASSERT_FALSE(r.ok);
    EXPECT_EQ(r.codigo, codigo::kBaseDesactualizada);
    EXPECT_NE(r.mensaje.find("sr_base migrar"), std::string::npos) << r.mensaje;
}

TEST_F(MigracionesPrueba, Migracion005PoneElAsesorExternoDeLaResidencia) {
    // Como una base de la 1.0.2: sin la columna, con un proyecto ya asignado.
    ejecutar("ALTER TABLE proyecto DROP FOREIGN KEY fk_proyecto_asesor_externo");
    ejecutar("ALTER TABLE proyecto DROP COLUMN asesor_externo_id");
    ejecutar("DELETE FROM migracion WHERE numero = 5");
    ejecutar("INSERT INTO alumno (matricula, nombre, carrera) VALUES ('23580401', 'Ana', 'X')");
    ejecutar("INSERT INTO asesor (nombre, tipo, departamento) VALUES ('Ext', 'externo', 'Empresa')");
    const int64_t ext = numero("SELECT MAX(id) FROM asesor");
    ejecutar("INSERT INTO proyecto (clave, titulo, periodo) VALUES ('M5-1', 'Asignado', 'ENE-JUN 2027')");
    ejecutar("INSERT INTO proyecto (clave, titulo, periodo) VALUES ('M5-2', 'Libre', 'ENE-JUN 2027')");
    ejecutar("INSERT INTO residencia (matricula, proyecto_id, asesor_externo_id, periodo) "
             "SELECT '23580401', id, " + std::to_string(ext) + ", 'ENE-JUN 2027' FROM proyecto "
             "WHERE clave = 'M5-1'");

    {
        mysql::Conexion c(config);
        mysql::aplicarArchivo(c.obtener(),
                              comun::rutaAUtf8(std::filesystem::path(SR_RAIZ_REPO) / "db" /
                                               "migraciones" / "005_proyecto_asesor_externo.sql"));
    }
    EXPECT_EQ(numero("SELECT asesor_externo_id FROM proyecto WHERE clave = 'M5-1'"), ext);
    EXPECT_EQ(numero("SELECT COUNT(*) FROM proyecto WHERE clave = 'M5-2' AND asesor_externo_id IS NULL"), 1);
    EXPECT_TRUE(crearBackend(config).ok);
}

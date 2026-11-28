// Implementaciones reales del contrato sobre MySQL. Todas comparten una Conexion.
#pragma once

#include <memory>

#include "mysql/conexion.h"
#include "sr/api.h"

namespace sr::mysql {

class BaseMySql {
public:
    explicit BaseMySql(std::shared_ptr<Conexion> c) : c_(std::move(c)) {}

protected:
    std::shared_ptr<Conexion> c_;
};

class MySqlAuth : public IAuthService, BaseMySql {  // RF-01
public:
    using BaseMySql::BaseMySql;
    Result<Sesion> iniciarSesion(const std::string& usuario,
                                 const std::string& contrasena) override;
    Result<Vacio> cambiarContrasena(const Sesion& s, const std::string& actual,
                                    const std::string& nueva) override;
};

class MySqlUsuarios : public IUsuarioService, BaseMySql {  // RF-02
public:
    using BaseMySql::BaseMySql;
    Result<Pagina<Usuario>> buscar(const Sesion& s, const Filtro& f) override;
    Result<int64_t> guardar(const Sesion& s, const Usuario& u,
                            const std::string& contrasenaInicial) override;
    Result<Vacio> desactivar(const Sesion& s, int64_t usuarioId) override;
    Result<Vacio> restablecerContrasena(const Sesion& s, int64_t usuarioId,
                                        const std::string& nueva) override;
};

// Rol del contrato <-> valor del ENUM usuario.rol.
const char* rolABase(Rol r);
Rol rolDeBase(const std::string& s);

// Arma el Backend real. Los servicios que aún no existen responden `no_implementado`.
std::shared_ptr<Backend> crearBackendMySql(std::shared_ptr<Conexion> c);

}  // namespace sr::mysql

#include "CuentaFactory.h"

#include "../Model/Admin.h"
#include "../Model/ModelHydrator.h"
#include "../Model/Operador.h"

std::unique_ptr<modelo::CuentaPersonal> CuentaFactory::crearDesdeBD(
    int idCuenta,
    const std::string& rol,
    const std::string& usuario,
    const std::string& contrasenaHash,
    const std::string& estadoTexto,
    const std::string& nombre,
    const std::string& apellido,
    const std::string& correo,
    const std::string& telefono,
    const std::string& nivelAcceso,
    const std::string& turno) {

    std::unique_ptr<modelo::CuentaPersonal> cuenta;
    if (rol == "Admin") {
        cuenta = std::make_unique<modelo::Admin>(
            usuario, nombre, apellido, correo, telefono, nivelAcceso);
    } else if (rol == "Operador") {
        cuenta = std::make_unique<modelo::Operador>(
            usuario, nombre, apellido, correo, telefono, turno);
    } else {
        return nullptr;
    }

    modelo::EstadoCuenta estado = modelo::EstadoCuenta::Activo;
    modelo::desdeTexto(estadoTexto, estado);

    modelo::ModelHydrator::hidratarPerfil(*cuenta, idCuenta, estado, "");
    modelo::ModelHydrator::hidratarCuentaPersonal(*cuenta, contrasenaHash);
    return cuenta;
}

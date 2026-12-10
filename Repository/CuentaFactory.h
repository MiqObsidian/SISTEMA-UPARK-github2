#ifndef CUENTA_FACTORY_H
#define CUENTA_FACTORY_H

#include <memory>
#include <string>

#include "../Model/CuentaPersonal.h"

// Polimorfismo
class CuentaFactory {
public:
    static std::unique_ptr<modelo::CuentaPersonal> crearDesdeBD(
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
        const std::string& turno);
};

#endif

#ifndef MODELO_CUENTA_PERSONAL_H
#define MODELO_CUENTA_PERSONAL_H

#include <string>

#include "CuentaPerfil.h"
#include "Enums.h"
#include "IVerificadorHash.h"

namespace modelo {

// Abstraccion
// Herencia
class CuentaPersonal : public CuentaPerfil {
private:
    std::string usuario;
    std::string contrasenaHash;

    // Clase amiga
    friend class ModelHydrator;

protected:
    CuentaPersonal(const std::string& usuario, const std::string& nombre, const std::string& apellido,
                   const std::string& correo, const std::string& telefono);

public:
    // Getters
    const std::string& getUsuario() const { return usuario; }

    bool verificarContrasena(const IVerificadorHash& verificador, const std::string& contrasena) const;

    // Polimorfismo
    virtual bool puede(Accion accion) const = 0;
};

}  // namespace modelo

#endif

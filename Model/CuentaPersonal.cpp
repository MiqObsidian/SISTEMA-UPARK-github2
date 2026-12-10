#include "CuentaPersonal.h"
#include "Validacion.h"

namespace modelo {

CuentaPersonal::CuentaPersonal(const std::string& usuario, const std::string& nombre,
                               const std::string& apellido, const std::string& correo,
                               const std::string& telefono)
    : CuentaPerfil(nombre, apellido, correo, telefono),
      usuario(validacion::recortar(usuario)) {
}

bool CuentaPersonal::verificarContrasena(const IVerificadorHash& verificador,
                                         const std::string& contrasena) const {
    if (contrasenaHash.empty() || contrasena.empty()) {
        return false;
    }
    return verificador.verificar(contrasena, contrasenaHash);
}

}  // namespace modelo

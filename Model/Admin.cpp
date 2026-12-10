#include "Admin.h"
#include "Validacion.h"

namespace modelo {

Admin::Admin(const std::string& usuario, const std::string& nombre, const std::string& apellido,
             const std::string& correo, const std::string& telefono, const std::string& nivelAcceso)
    : CuentaPersonal(usuario, nombre, apellido, correo, telefono),
      nivelAcceso(validacion::recortar(nivelAcceso)) {
}

bool Admin::setNivelAcceso(const std::string& nivel, std::string& error) {
    const std::string limpio = validacion::recortar(nivel);
    if (limpio.empty() || limpio.size() > 30) {
        error = "El nivel de acceso debe tener entre 1 y 30 caracteres.";
        return false;
    }
    nivelAcceso = limpio;
    return true;
}

bool Admin::puede(Accion accion) const {
    switch (accion) {
        case Accion::ConsultarOperacion:
        case Accion::ConsultarBeneficiario:
        case Accion::GestionarVehiculos:
        case Accion::CambiarContrasenaPropia:
        case Accion::GestionarBeneficiarios:
        case Accion::GestionarCajones:
        case Accion::ConsultarHistorial:
        case Accion::ResolverIncidencia:
        case Accion::RestablecerContrasena:
            return true;

        // Operaciones exclusivas de caseta (Operador)
        case Accion::RegistrarEntrada:
        case Accion::ConfirmarSalida:
        case Accion::RegistrarIncidencia:
            return false;
    }
    return false;
}

}  // namespace modelo

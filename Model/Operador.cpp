#include "Operador.h"
#include "Validacion.h"

namespace modelo {

Operador::Operador(const std::string& usuario, const std::string& nombre, const std::string& apellido,
                   const std::string& correo, const std::string& telefono, const std::string& turno)
    : CuentaPersonal(usuario, nombre, apellido, correo, telefono),
      turno(validacion::recortar(turno)) {
}

bool Operador::setTurno(const std::string& nuevoTurno, std::string& error) {
    const std::string limpio = validacion::recortar(nuevoTurno);
    if (limpio.empty() || limpio.size() > 20) {
        error = "El turno debe tener entre 1 y 20 caracteres.";
        return false;
    }
    turno = limpio;
    return true;
}

bool Operador::puede(Accion accion) const {
    switch (accion) {
        case Accion::ConsultarOperacion:
        case Accion::ConsultarBeneficiario:
        case Accion::GestionarVehiculos:
        case Accion::CambiarContrasenaPropia:
        case Accion::RegistrarEntrada:
        case Accion::ConfirmarSalida:
        case Accion::RegistrarIncidencia:
            return true;

        case Accion::GestionarBeneficiarios:
        case Accion::GestionarCajones:
        case Accion::ConsultarHistorial:
        case Accion::ResolverIncidencia:
        case Accion::RestablecerContrasena:
            return false;
    }
    return false;
}

}  // namespace modelo

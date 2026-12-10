#include "Docente.h"
#include "Validacion.h"

namespace modelo {

Docente::Docente(const std::string& nombre, const std::string& apellido,
                 const std::string& correo, const std::string& telefono,
                 const PeriodoAutorizacion& periodo, int numCajon, const std::string& zona,
                 const std::string& numEmpleado)
    : Beneficiario(nombre, apellido, correo, telefono, periodo, numCajon, zona),
      numEmpleado(validacion::recortar(numEmpleado)) {
}

bool Docente::setNumEmpleado(const std::string& empleado, std::string& error) {
    const std::string limpio = validacion::recortar(empleado);
    if (limpio.empty() || limpio.size() > 20) {
        error = "El numero de empleado es obligatorio (maximo 20 caracteres).";
        return false;
    }
    numEmpleado = limpio;
    return true;
}

bool Docente::validarIdentificador(std::string& error) const {
    if (numEmpleado.empty() || numEmpleado.size() > 20) {
        error = "El numero de empleado es obligatorio (maximo 20 caracteres).";
        return false;
    }
    return true;
}

}  // namespace modelo

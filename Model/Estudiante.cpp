#include "Estudiante.h"
#include "Validacion.h"

namespace modelo {

Estudiante::Estudiante(const std::string& nombre, const std::string& apellido,
                       const std::string& correo, const std::string& telefono,
                       const PeriodoAutorizacion& periodo, int numCajon, const std::string& zona,
                       const std::string& numBoleta)
    : Beneficiario(nombre, apellido, correo, telefono, periodo, numCajon, zona),
      numBoleta(validacion::recortar(numBoleta)) {
}

bool Estudiante::setNumBoleta(const std::string& boleta, std::string& error) {
    const std::string limpia = validacion::recortar(boleta);
    if (limpia.empty() || limpia.size() > 20) {
        error = "La boleta es obligatoria (maximo 20 caracteres).";
        return false;
    }
    numBoleta = limpia;
    return true;
}

bool Estudiante::validarIdentificador(std::string& error) const {
    if (numBoleta.empty() || numBoleta.size() > 20) {
        error = "La boleta es obligatoria (maximo 20 caracteres).";
        return false;
    }
    return true;
}

}  // namespace modelo

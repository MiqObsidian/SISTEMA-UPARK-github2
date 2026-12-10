#include "Incidencia.h"
#include "Validacion.h"

namespace modelo {

Incidencia::Incidencia(const std::string& tipoIncidencia, const std::string& descripcion,
                       int idRegistro, int idOperador)
    : tipoIncidencia(validacion::recortar(tipoIncidencia)),
      descripcion(validacion::recortar(descripcion)),
      idRegistro(idRegistro),
      idOperador(idOperador) {
}

bool Incidencia::resolver(std::string& error) {
    if (estado == EstadoIncidencia::Resuelta) {
        error = "La incidencia ya esta resuelta.";
        return false;
    }
    estado = EstadoIncidencia::Resuelta;
    return true;
}

bool Incidencia::reabrir(std::string& error) {
    if (estado == EstadoIncidencia::Abierta) {
        error = "La incidencia ya esta abierta.";
        return false;
    }
    estado = EstadoIncidencia::Abierta;
    return true;
}

bool Incidencia::validar(std::string& error) const {
    if (tipoIncidencia.empty() || tipoIncidencia.size() > 200) {
        error = "El tipo de incidencia es obligatorio (maximo 200 caracteres).";
        return false;
    }
    if (descripcion.size() > 200) {
        error = "La descripcion no puede superar 200 caracteres.";
        return false;
    }
    if (idRegistro <= 0 || idOperador <= 0) {
        error = "Los ids de registro y de operador no son validos.";
        return false;
    }
    return true;
}

}  // namespace modelo

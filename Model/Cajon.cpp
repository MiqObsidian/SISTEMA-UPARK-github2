#include "Cajon.h"
#include "Validacion.h"

#include <algorithm>

namespace modelo {

using validacion::mayusculas;
using validacion::recortar;

bool Cajon::normalizarSeccion(const std::string& entrada, std::string& salida) {
    salida = mayusculas(recortar(entrada));
    if (salida.empty() || salida.size() > 10) {
        return false;
    }
    return std::all_of(salida.begin(), salida.end(), [](unsigned char c) {
        return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-';
    });
}

Cajon::Cajon(int numCajon, const std::string& zona, const std::string& seccion, int fila)
    : numCajon(numCajon),
      zona(recortar(zona)),
      seccion(mayusculas(recortar(seccion))),
      fila(fila) {
}

bool Cajon::ocupar(std::string& error) {
    if (estado == EstadoCajon::Deshabilitado) {
        error = "El cajon asignado esta deshabilitado.";
        return false;
    }
    if (estado == EstadoCajon::Ocupado) {
        error = "El cajon asignado ya se encuentra ocupado.";
        return false;
    }
    estado = EstadoCajon::Ocupado;
    return true;
}

bool Cajon::liberar(std::string& error) {
    if (estado != EstadoCajon::Ocupado) {
        error = "El cajon no esta ocupado.";
        return false;
    }
    estado = EstadoCajon::Libre;
    return true;
}

bool Cajon::deshabilitar(bool tieneVehiculoDentro, std::string& error) {
    if (estado == EstadoCajon::Deshabilitado) {
        error = "El cajon ya esta en ese estado.";
        return false;
    }
    if (estado == EstadoCajon::Ocupado || tieneVehiculoDentro) {
        error = "No se puede deshabilitar: hay un vehiculo dentro.";
        return false;
    }
    estado = EstadoCajon::Deshabilitado;
    return true;
}

bool Cajon::habilitar(bool tieneVehiculoDentro, std::string& error) {
    if (estado == EstadoCajon::Libre) {
        error = "El cajon ya esta en ese estado.";
        return false;
    }
    if (tieneVehiculoDentro) {
        error = "No se puede liberar: hay un vehiculo dentro.";
        return false;
    }
    estado = EstadoCajon::Libre;
    return true;
}

bool Cajon::cambiarUbicacion(const std::string& nuevaSeccion, int nuevaFila,
                             bool tieneVehiculoDentro, std::string& error) {
    std::string sec;
    if (!normalizarSeccion(nuevaSeccion, sec)) {
        error = "La seccion debe tener de 1 a 10 caracteres alfanumericos, guion o guion bajo.";
        return false;
    }
    if (nuevaFila <= 0) {
        error = "La fila debe ser mayor que cero.";
        return false;
    }
    if (estado == EstadoCajon::Ocupado) {
        error = "No se puede cambiar la ubicacion de un cajon ocupado.";
        return false;
    }
    if (tieneVehiculoDentro) {
        error = "No se puede cambiar la ubicacion: hay un vehiculo dentro.";
        return false;
    }
    if (seccion == sec && fila == nuevaFila) {
        error = "El cajon ya esta en esa seccion y fila.";
        return false;
    }
    seccion = sec;
    fila = nuevaFila;
    return true;
}

bool Cajon::validar(std::string& error) const {
    if (numCajon <= 0) {
        error = "El numero de cajon no es valido.";
        return false;
    }
    if (zona.empty()) {
        error = "Debe seleccionar una zona.";
        return false;
    }
    std::string sec;
    if (!normalizarSeccion(seccion, sec)) {
        error = "La seccion debe tener de 1 a 10 caracteres alfanumericos, guion o guion bajo.";
        return false;
    }
    if (fila <= 0) {
        error = "La fila debe ser mayor que cero.";
        return false;
    }
    return true;
}

}  // namespace modelo

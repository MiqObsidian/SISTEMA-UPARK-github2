#include "Vehiculo.h"
#include "Validacion.h"

namespace modelo {

using validacion::alfanumerico;
using validacion::mayusculas;
using validacion::recortar;

bool Vehiculo::placaValida(const std::string& p) {
    return p.size() >= 5 && p.size() <= 7 && alfanumerico(p);
}

bool Vehiculo::textoCampoValido(const std::string& valor) {
    return !valor.empty() && valor.size() <= 20;
}

Vehiculo::Vehiculo(const std::string& placa, const std::string& marca, const std::string& modelo,
                   const std::string& color, const std::string& tipo)
    : placa(mayusculas(recortar(placa))),
      marca(recortar(marca)),
      modelo(recortar(modelo)),
      color(recortar(color)),
      tipo(recortar(tipo)) {
}

bool Vehiculo::setPlaca(const std::string& nuevaPlaca, std::string& error) {
    const std::string normalizada = mayusculas(recortar(nuevaPlaca));
    if (!placaValida(normalizada)) {
        error = "La placa debe tener entre 5 y 7 letras o numeros.";
        return false;
    }
    placa = normalizada;
    return true;
}

bool Vehiculo::setMarca(const std::string& nuevaMarca, std::string& error) {
    const std::string limpia = recortar(nuevaMarca);
    if (!textoCampoValido(limpia)) {
        error = "La marca es obligatoria (maximo 20 caracteres).";
        return false;
    }
    marca = limpia;
    return true;
}

bool Vehiculo::setModelo(const std::string& nuevoModelo, std::string& error) {
    const std::string limpio = recortar(nuevoModelo);
    if (!textoCampoValido(limpio)) {
        error = "El modelo es obligatorio (maximo 20 caracteres).";
        return false;
    }
    modelo = limpio;
    return true;
}

bool Vehiculo::setColor(const std::string& nuevoColor, std::string& error) {
    const std::string limpio = recortar(nuevoColor);
    if (!textoCampoValido(limpio)) {
        error = "El color es obligatorio (maximo 20 caracteres).";
        return false;
    }
    color = limpio;
    return true;
}

bool Vehiculo::setTipo(const std::string& nuevoTipo, std::string& error) {
    const std::string limpio = recortar(nuevoTipo);
    if (!textoCampoValido(limpio)) {
        error = "El tipo de vehiculo es obligatorio (maximo 20 caracteres).";
        return false;
    }
    tipo = limpio;
    return true;
}

bool Vehiculo::actualizarDatos(const std::string& nuevaPlaca, const std::string& nuevaMarca,
                               const std::string& nuevoModelo, const std::string& nuevoColor,
                               const std::string& nuevoTipo, std::string& error) {
    const std::string p = mayusculas(recortar(nuevaPlaca));
    const std::string ma = recortar(nuevaMarca);
    const std::string mo = recortar(nuevoModelo);
    const std::string co = recortar(nuevoColor);
    const std::string ti = recortar(nuevoTipo);

    if (!placaValida(p)) {
        error = "La placa debe tener entre 5 y 7 letras o numeros.";
        return false;
    }
    if (!textoCampoValido(ma) || !textoCampoValido(mo) ||
        ma.size() > 20 || mo.size() > 20 || co.size() > 20 || ti.size() > 20) {
        error = "Marca y modelo son obligatorios (maximo 20 caracteres); color y tipo son opcionales.";
        return false;
    }
    placa = p;
    marca = ma;
    modelo = mo;
    color = co;
    tipo = ti;
    return true;
}

bool Vehiculo::validar(std::string& error) const {
    if (!placaValida(placa)) {
        error = "La placa debe tener entre 5 y 7 letras o numeros.";
        return false;
    }
    if (!textoCampoValido(marca) || !textoCampoValido(modelo) ||
        color.size() > 20 || tipo.size() > 20) {
        error = "Marca y modelo son obligatorios (maximo 20 caracteres); color y tipo son opcionales.";
        return false;
    }
    return true;
}

}  // namespace modelo

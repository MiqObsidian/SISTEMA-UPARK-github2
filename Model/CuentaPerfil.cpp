#include "CuentaPerfil.h"
#include "Validacion.h"

namespace modelo {

using validacion::recortar;
using validacion::soloDigitos;

CuentaPerfil::CuentaPerfil(const std::string& nombre, const std::string& apellido,
                           const std::string& correo, const std::string& telefono)
    : nombre(recortar(nombre)), apellido(recortar(apellido)),
      correo(recortar(correo)), telefono(recortar(telefono)) {
}

bool CuentaPerfil::validarDatosPersonales(const std::string& nombre, const std::string& apellido,
                                          const std::string& correo, const std::string& telefono,
                                          std::string& error) {
    if (nombre.empty() || apellido.empty()) {
        error = "El nombre y el apellido son obligatorios.";
        return false;
    }
    if (nombre.size() > 50 || apellido.size() > 50) {
        error = "El nombre y el apellido no pueden superar 50 caracteres.";
        return false;
    }
    if (!correo.empty() && (correo.size() > 50 || correo.find('@') == std::string::npos)) {
        error = "El correo no es valido (maximo 50 caracteres).";
        return false;
    }
    if (!telefono.empty() && (telefono.size() > 10 || !soloDigitos(telefono))) {
        error = "El telefono debe tener solo digitos (maximo 10).";
        return false;
    }
    return true;
}

std::string CuentaPerfil::nombreCompleto() const {
    return nombre + " " + apellido;
}

bool CuentaPerfil::setDatosPersonales(const std::string& nuevoNombre, const std::string& nuevoApellido,
                                      const std::string& nuevoCorreo, const std::string& nuevoTelefono,
                                      std::string& error) {
    const std::string n = recortar(nuevoNombre);
    const std::string a = recortar(nuevoApellido);
    const std::string c = recortar(nuevoCorreo);
    const std::string t = recortar(nuevoTelefono);

    if (!validarDatosPersonales(n, a, c, t, error)) {
        return false;
    }
    nombre = n;
    apellido = a;
    correo = c;
    telefono = t;
    return true;
}

bool CuentaPerfil::validar(std::string& error) const {
    return validarDatosPersonales(nombre, apellido, correo, telefono, error);
}

}  // namespace modelo

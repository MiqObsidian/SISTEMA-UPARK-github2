#include "Beneficiario.h"
#include "Validacion.h"

namespace modelo {

using validacion::mayusculas;
using validacion::recortar;

Beneficiario::Beneficiario(const std::string& nombre, const std::string& apellido,
                           const std::string& correo, const std::string& telefono,
                           const PeriodoAutorizacion& periodo, int numCajon, const std::string& zona)
    : CuentaPerfil(nombre, apellido, correo, telefono),
      periodo(periodo),
      numCajon(numCajon),
      zona(recortar(zona)) {
}

bool Beneficiario::periodoVigente(const std::string& fechaHoyIso) const {
    return periodo.vigenteEn(fechaHoyIso);
}

bool Beneficiario::puedeIngresar(const std::string& fechaHoyIso, std::string& error) const {
    if (!estaActiva()) {
        error = "El beneficiario no esta activo.";
        return false;
    }
    if (!periodo.vigenteEn(fechaHoyIso)) {
        error = "El periodo de autorizacion no esta vigente.";
        return false;
    }
    return true;
}

bool Beneficiario::darDeBaja(bool tieneVehiculoDentro, std::string& error) {
    if (!estaActiva()) {
        error = "El beneficiario ya esta dado de baja.";
        return false;
    }
    if (tieneVehiculoDentro) {
        error = "No se puede dar de baja: el beneficiario tiene un vehiculo dentro.";
        return false;
    }
    cambiarEstado(EstadoCuenta::Inactivo);
    return true;
}

bool Beneficiario::reactivar(std::string& error) {
    if (estaActiva()) {
        error = "El beneficiario ya esta activo.";
        return false;
    }
    cambiarEstado(EstadoCuenta::Activo);
    return true;
}

bool Beneficiario::renovarPeriodo(const PeriodoAutorizacion& nuevoPeriodo, std::string& error) {
    if (!nuevoPeriodo.validar(error)) {
        return false;
    }
    periodo = nuevoPeriodo;
    return true;
}

bool Beneficiario::asignarCajon(int nuevoNumCajon, const std::string& nuevaZona, std::string& error) {
    const std::string z = recortar(nuevaZona);
    if (nuevoNumCajon <= 0 || z.empty()) {
        error = "Debe indicar el numero de cajon y la zona.";
        return false;
    }
    numCajon = nuevoNumCajon;
    zona = z;
    return true;
}

bool Beneficiario::asociarVehiculo(Vehiculo& vehiculo, std::string& error) {
    if (!estaActiva()) {
        error = "El beneficiario no esta activo.";
        return false;
    }
    if (static_cast<int>(vehiculos.size()) >= maxVehiculos()) {
        error = "El beneficiario ya alcanzo el limite maximo de " +
                std::to_string(maxVehiculos()) + " vehiculos.";
        return false;
    }
    if (!vehiculo.validar(error)) {
        return false;
    }
    // Clase amiga
    vehiculo.idPropietario = getId();
    vehiculos.push_back(vehiculo);
    return true;
}

const Vehiculo* Beneficiario::buscarVehiculoPorPlaca(const std::string& placa) const {
    const std::string buscada = mayusculas(recortar(placa));
    for (const Vehiculo& v : vehiculos) {
        if (v.getPlaca() == buscada) {
            return &v;
        }
    }
    return nullptr;
}

Vehiculo* Beneficiario::buscarVehiculoPorId(int idVehiculo) {
    for (Vehiculo& v : vehiculos) {
        if (v.getId() == idVehiculo) {
            return &v;
        }
    }
    return nullptr;
}

bool Beneficiario::validar(std::string& error) const {
    if (!CuentaPerfil::validar(error)) {
        return false;
    }
    if (!validarIdentificador(error)) {
        return false;
    }
    const bool tienePeriodo = !periodo.getEtiqueta().empty() ||
                              !periodo.getInicio().empty() || !periodo.getFin().empty();
    if (tienePeriodo && !periodo.validar(error)) {
        return false;
    }
    const bool tieneCajon = numCajon != 0 || !zona.empty();
    if (tieneCajon && numCajon <= 0) {
        error = "El numero de cajon no es valido.";
        return false;
    }
    if (tieneCajon && zona.empty()) {
        error = "La zona del cajon es obligatoria.";
        return false;
    }
    return true;
}

}  // namespace modelo

#include "Registro.h"

namespace modelo {

Registro::Registro(int idVehiculo, int idBeneficiario, int idOperador,
                   const std::string& fechaHoraEntrada)
    : idVehiculo(idVehiculo),
      idBeneficiario(idBeneficiario),
      idOperador(idOperador),
      fechaHoraEntrada(fechaHoraEntrada) {
}

bool Registro::solicitarSalida(std::string& error) {
    if (!estaAbierto()) {
        error = "El registro ya fue cerrado.";
        return false;
    }
    if (solicitudSalida) {
        error = "Ya se envio la solicitud de salida.";
        return false;
    }
    solicitudSalida = true;
    return true;
}

bool Registro::cerrar(const std::string& fechaHora, std::string& error) {
    if (!estaAbierto()) {
        error = "El registro ya fue cerrado.";
        return false;
    }
    if (!solicitudSalida) {
        error = "El beneficiario aun no ha solicitado la salida.";
        return false;
    }
    fechaHoraSalida = fechaHora;
    return true;
}

bool Registro::validar(std::string& error) const {
    if (idVehiculo <= 0 || idBeneficiario <= 0 || idOperador <= 0) {
        error = "Los identificadores del registro no son validos.";
        return false;
    }
    if (fechaHoraEntrada.empty()) {
        error = "La fecha de entrada es obligatoria.";
        return false;
    }
    return true;
}

}  // namespace modelo

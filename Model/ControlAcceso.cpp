#include "ControlAcceso.h"

namespace modelo {

bool ControlAcceso::registrarEntrada(const Beneficiario& beneficiario,
                                     const Vehiculo& vehiculo,
                                     Cajon& cajon,
                                     int idOperador,
                                     const std::string& fechaHoyIso,
                                     const std::string& fechaHoraAhora,
                                     Registro& registroGenerado,
                                     std::string& error) {
    if (!beneficiario.puedeIngresar(fechaHoyIso, error)) {
        return false;
    }
    if (vehiculo.getIdPropietario() != beneficiario.getId()) {
        error = "El vehiculo no pertenece al beneficiario.";
        return false;
    }
    if (idOperador <= 0) {
        error = "El operador no es valido.";
        return false;
    }
    if (!cajon.ocupar(error)) {
        return false;
    }

    registroGenerado = Registro(vehiculo.getId(), beneficiario.getId(), idOperador, fechaHoraAhora);
    return true;
}

bool ControlAcceso::confirmarSalida(Registro& registro,
                                    Cajon& cajon,
                                    const std::string& fechaHoraAhora,
                                    std::string& error) {
    if (!registro.cerrar(fechaHoraAhora, error)) {
        return false;
    }
    // Si el cajon ya estaba Libre por inconsistencia previa, no bloqueamos la salida,
    // pero si esta Ocupado lo liberamos de forma atomica junto al cierre del registro.
    if (cajon.estaOcupado()) {
        if (!cajon.liberar(error)) {
            return false;
        }
    }
    return true;
}

bool ControlAcceso::confirmarSalida(Registro& registro,
                                    const std::string& fechaHoraAhora,
                                    std::string& error) {
    return registro.cerrar(fechaHoraAhora, error);
}

}  // namespace modelo

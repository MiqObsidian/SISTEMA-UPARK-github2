#ifndef MODELO_CONTROL_ACCESO_H
#define MODELO_CONTROL_ACCESO_H

#include <string>

#include "Beneficiario.h"
#include "Cajon.h"
#include "Registro.h"
#include "Vehiculo.h"

namespace modelo {

// Clase amiga
class ControlAcceso {
public:
    static bool registrarEntrada(const Beneficiario& beneficiario,
                                 const Vehiculo& vehiculo,
                                 Cajon& cajon,
                                 int idOperador,
                                 const std::string& fechaHoyIso,
                                 const std::string& fechaHoraAhora,
                                 Registro& registroGenerado,
                                 std::string& error);

    static bool confirmarSalida(Registro& registro,
                                Cajon& cajon,
                                const std::string& fechaHoraAhora,
                                std::string& error);

    static bool confirmarSalida(Registro& registro,
                                const std::string& fechaHoraAhora,
                                std::string& error);
};

}  // namespace modelo

#endif

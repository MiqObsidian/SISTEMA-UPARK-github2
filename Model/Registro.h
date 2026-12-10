#ifndef MODELO_REGISTRO_H
#define MODELO_REGISTRO_H

#include <string>
#include "Entidad.h"

namespace modelo {

class ControlAcceso;

// Herencia
class Registro : public Entidad {
private:
    int idVehiculo = 0;
    int idBeneficiario = 0;
    int idOperador = 0;
    std::string fechaHoraEntrada;
    std::string fechaHoraSalida;
    bool solicitudSalida = false;

    // Clase amiga
    friend class ControlAcceso;
    // Clase amiga
    friend class ModelHydrator;

    bool cerrar(const std::string& fechaHora, std::string& error);

public:
    Registro() = default;
    Registro(int idVehiculo, int idBeneficiario, int idOperador,
             const std::string& fechaHoraEntrada);

    // Getters
    int getIdVehiculo() const { return idVehiculo; }
    int getIdBeneficiario() const { return idBeneficiario; }
    int getIdOperador() const { return idOperador; }
    const std::string& getFechaHoraEntrada() const { return fechaHoraEntrada; }
    const std::string& getFechaHoraSalida() const { return fechaHoraSalida; }
    bool tieneSolicitudSalida() const { return solicitudSalida; }
    bool estaAbierto() const { return fechaHoraSalida.empty(); }

    // Setters
    bool solicitarSalida(std::string& error);

    // Polimorfismo
    bool validar(std::string& error) const override;
    std::string tipoEntidad() const override { return "Registro"; }
};

}  // namespace modelo

#endif

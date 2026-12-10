#ifndef MODELO_INCIDENCIA_H
#define MODELO_INCIDENCIA_H

#include <string>
#include "Entidad.h"
#include "Enums.h"

namespace modelo {

// Herencia
class Incidencia : public Entidad {
private:
    std::string tipoIncidencia;
    std::string descripcion;
    EstadoIncidencia estado = EstadoIncidencia::Abierta;
    std::string fechaCreacion;
    int idRegistro = 0;
    int idOperador = 0;

    // Clase amiga
    friend class ModelHydrator;

public:
    Incidencia() = default;
    Incidencia(const std::string& tipoIncidencia, const std::string& descripcion,
               int idRegistro, int idOperador);

    // Getters
    const std::string& getTipoIncidencia() const { return tipoIncidencia; }
    const std::string& getDescripcion() const { return descripcion; }
    EstadoIncidencia getEstado() const { return estado; }
    const std::string& getFechaCreacion() const { return fechaCreacion; }
    int getIdRegistro() const { return idRegistro; }
    int getIdOperador() const { return idOperador; }

    // Setters
    bool resolver(std::string& error);
    bool reabrir(std::string& error);

    // Polimorfismo
    bool validar(std::string& error) const override;
    std::string tipoEntidad() const override { return "Incidencia"; }
};

}  // namespace modelo

#endif

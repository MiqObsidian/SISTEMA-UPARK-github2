#ifndef MODELO_CAJON_H
#define MODELO_CAJON_H

#include <string>
#include "Entidad.h"
#include "Enums.h"

namespace modelo {

class ControlAcceso;

// Herencia
class Cajon : public Entidad {
private:
    int numCajon = 0;
    std::string zona;
    std::string seccion = "A";
    int fila = 1;
    EstadoCajon estado = EstadoCajon::Libre;

    std::string tipoVehiculoActual;
    std::string marcaVehiculoActual;
    std::string modeloVehiculoActual;
    std::string placaVehiculoActual;
    std::string nombreBeneficiarioAsignado;
    std::string identificadorBeneficiarioAsignado;
    std::string vehiculosRegistradosDetalle;

    // Clase amiga
    friend class ControlAcceso;
    // Clase amiga
    friend class ModelHydrator;

    bool ocupar(std::string& error);
    bool liberar(std::string& error);

    static bool normalizarSeccion(const std::string& entrada, std::string& salida);

public:
    Cajon() = default;
    Cajon(int numCajon, const std::string& zona, const std::string& seccion, int fila);

    // Getters
    int getNumCajon() const { return numCajon; }
    const std::string& getZona() const { return zona; }
    const std::string& getSeccion() const { return seccion; }
    int getFila() const { return fila; }
    EstadoCajon getEstado() const { return estado; }

    const std::string& getTipoVehiculoActual() const { return tipoVehiculoActual; }
    const std::string& getMarcaVehiculoActual() const { return marcaVehiculoActual; }
    const std::string& getModeloVehiculoActual() const { return modeloVehiculoActual; }
    const std::string& getPlacaVehiculoActual() const { return placaVehiculoActual; }
    const std::string& getNombreBeneficiarioAsignado() const { return nombreBeneficiarioAsignado; }
    const std::string& getIdentificadorBeneficiarioAsignado() const { return identificadorBeneficiarioAsignado; }
    const std::string& getVehiculosRegistradosDetalle() const { return vehiculosRegistradosDetalle; }

    bool estaLibre() const { return estado == EstadoCajon::Libre; }
    bool estaOcupado() const { return estado == EstadoCajon::Ocupado; }
    bool estaDeshabilitado() const { return estado == EstadoCajon::Deshabilitado; }

    // Setters
    bool deshabilitar(bool tieneVehiculoDentro, std::string& error);
    bool habilitar(bool tieneVehiculoDentro, std::string& error);
    bool cambiarUbicacion(const std::string& nuevaSeccion, int nuevaFila,
                          bool tieneVehiculoDentro, std::string& error);

    // Polimorfismo
    bool validar(std::string& error) const override;
    std::string tipoEntidad() const override { return "Cajon"; }
};

}  // namespace modelo

#endif

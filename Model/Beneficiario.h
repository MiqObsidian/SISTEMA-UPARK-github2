#ifndef MODELO_BENEFICIARIO_H
#define MODELO_BENEFICIARIO_H

#include <string>
#include <vector>

#include "CuentaPerfil.h"
#include "PeriodoAutorizacion.h"
#include "Vehiculo.h"

namespace modelo {

// Abstraccion
// Herencia
class Beneficiario : public CuentaPerfil {
private:
    PeriodoAutorizacion periodo;
    int idCajon = 0;
    int numCajon = 0;
    std::string zona;
    std::vector<Vehiculo> vehiculos;

    // Clase amiga
    friend class ModelHydrator;

protected:
    Beneficiario(const std::string& nombre, const std::string& apellido,
                 const std::string& correo, const std::string& telefono,
                 const PeriodoAutorizacion& periodo, int numCajon, const std::string& zona);

public:
    static constexpr int MAX_VEHICULOS_DEFECTO = 3;

    // Getters
    const PeriodoAutorizacion& getPeriodo() const { return periodo; }
    int getIdCajon() const { return idCajon; }
    int getNumCajon() const { return numCajon; }
    const std::string& getZona() const { return zona; }
    const std::vector<Vehiculo>& getVehiculos() const { return vehiculos; }

    bool puedeIngresar(const std::string& fechaHoyIso, std::string& error) const;
    bool periodoVigente(const std::string& fechaHoyIso) const;

    // Setters
    bool darDeBaja(bool tieneVehiculoDentro, std::string& error);
    bool reactivar(std::string& error);
    bool renovarPeriodo(const PeriodoAutorizacion& nuevoPeriodo, std::string& error);
    bool asignarCajon(int nuevoNumCajon, const std::string& nuevaZona, std::string& error);

    bool asociarVehiculo(Vehiculo& vehiculo, std::string& error);
    const Vehiculo* buscarVehiculoPorPlaca(const std::string& placa) const;
    Vehiculo* buscarVehiculoPorId(int idVehiculo);

    // Polimorfismo
    bool validar(std::string& error) const override;
    std::string describirPermisos() const override {
        return "Puede asociar hasta 3 vehiculos y usar su cajon asignado.";
    }
    virtual std::string tipoBeneficiario() const = 0;
    virtual const std::string& identificadorInstitucional() const = 0;
    virtual bool validarIdentificador(std::string& error) const = 0;
    virtual int maxVehiculos() const { return MAX_VEHICULOS_DEFECTO; }
};

}

#endif

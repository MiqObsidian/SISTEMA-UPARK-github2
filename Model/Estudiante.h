#ifndef MODELO_ESTUDIANTE_H
#define MODELO_ESTUDIANTE_H

#include <string>
#include "Beneficiario.h"

namespace modelo {

// Herencia
class Estudiante : public Beneficiario {
private:
    std::string numBoleta;

    // Clase amiga
    friend class ModelHydrator;

public:
    Estudiante(const std::string& nombre, const std::string& apellido,
               const std::string& correo, const std::string& telefono,
               const PeriodoAutorizacion& periodo, int numCajon, const std::string& zona,
               const std::string& numBoleta);

    // Getters
    const std::string& getNumBoleta() const { return numBoleta; }

    // Setters
    bool setNumBoleta(const std::string& boleta, std::string& error);

    // Polimorfismo
    std::string tipoEntidad() const override { return "Estudiante"; }
    std::string rol() const override { return "Estudiante"; }
    std::string tipoBeneficiario() const override { return "Estudiante"; }
    const std::string& identificadorInstitucional() const override { return numBoleta; }
    bool validarIdentificador(std::string& error) const override;
};

}  // namespace modelo

#endif

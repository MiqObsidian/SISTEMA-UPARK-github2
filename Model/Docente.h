#ifndef MODELO_DOCENTE_H
#define MODELO_DOCENTE_H

#include <string>
#include "Beneficiario.h"

namespace modelo {

// Herencia
class Docente : public Beneficiario {
private:
    std::string numEmpleado;

    // Clase amiga
    friend class ModelHydrator;

public:
    Docente(const std::string& nombre, const std::string& apellido,
            const std::string& correo, const std::string& telefono,
            const PeriodoAutorizacion& periodo, int numCajon, const std::string& zona,
            const std::string& numEmpleado);

    // Getters
    const std::string& getNumEmpleado() const { return numEmpleado; }

    // Setters
    bool setNumEmpleado(const std::string& empleado, std::string& error);

    // Polimorfismo
    std::string tipoEntidad() const override { return "Docente"; }
    std::string rol() const override { return "Docente"; }
    std::string tipoBeneficiario() const override { return "Docente"; }
    const std::string& identificadorInstitucional() const override { return numEmpleado; }
    bool validarIdentificador(std::string& error) const override;
};

}  // namespace modelo

#endif

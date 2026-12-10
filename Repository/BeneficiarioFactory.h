#ifndef BENEFICIARIO_FACTORY_H
#define BENEFICIARIO_FACTORY_H

#include <memory>
#include <string>
#include <vector>

#include "../Model/Beneficiario.h"
#include "../Model/Vehiculo.h"

// Polimorfismo
class BeneficiarioFactory {
public:
    static std::unique_ptr<modelo::Beneficiario> crearDesdeBD(
        int id,
        const std::string& tipoBeneficiario,
        const std::string& estadoTexto,
        const std::string& fechaCreacion,
        const std::string& correo,
        const std::string& telefono,
        const std::string& nombre,
        const std::string& apellido,
        const std::string& periodoEtiqueta,
        const std::string& periodoInicio,
        const std::string& periodoFin,
        int idCajon,
        int numCajon,
        const std::string& zona,
        const std::string& identificadorInstitucional,
        std::vector<modelo::Vehiculo> vehiculos = {});
};

#endif

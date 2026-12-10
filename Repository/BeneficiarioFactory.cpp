#include "BeneficiarioFactory.h"

#include "../Model/Docente.h"
#include "../Model/Estudiante.h"
#include "../Model/ModelHydrator.h"

#include <utility>

std::unique_ptr<modelo::Beneficiario> BeneficiarioFactory::crearDesdeBD(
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
    std::vector<modelo::Vehiculo> vehiculos) {

    const modelo::PeriodoAutorizacion periodo = modelo::ModelHydrator::hidratarPeriodo(
        periodoEtiqueta, periodoInicio, periodoFin);

    std::unique_ptr<modelo::Beneficiario> ben;
    if (tipoBeneficiario == "Estudiante") {
        ben = std::make_unique<modelo::Estudiante>(
            nombre, apellido, correo, telefono, periodo, numCajon, zona, identificadorInstitucional);
    } else if (tipoBeneficiario == "Docente" || tipoBeneficiario == "DocenteProfesor") {
        ben = std::make_unique<modelo::Docente>(
            nombre, apellido, correo, telefono, periodo, numCajon, zona, identificadorInstitucional);
    } else {
        return nullptr;
    }

    modelo::EstadoCuenta estado = modelo::EstadoCuenta::Activo;
    modelo::desdeTexto(estadoTexto, estado);

    modelo::ModelHydrator::hidratarPerfil(*ben, id, estado, fechaCreacion);
    modelo::ModelHydrator::hidratarBeneficiario(*ben, idCajon, std::move(vehiculos));
    return ben;
}

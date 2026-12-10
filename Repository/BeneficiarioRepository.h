#ifndef BENEFICIARIO_REPOSITORY_H
#define BENEFICIARIO_REPOSITORY_H

#include <memory>
#include <string>
#include <vector>

#include "RepositoryBase.h"
#include "../DTO/BeneficiarioDTO.h"
#include "../Model/Beneficiario.h"

using std::string;
using std::vector;

class BeneficiarioRepository : public RepositoryBase {
private:
    vector<modelo::Vehiculo> cargarVehiculos(int idBeneficiario);
    std::unique_ptr<modelo::Beneficiario> construirModelo(const BeneficiarioDTO& dto,
                                                          bool conVehiculos);

public:
    // Constructor
    explicit BeneficiarioRepository(ConexionBD& conexion);

    std::string nombreTabla() const override { return "Beneficiario"; }

    // Metodos de dominio (Model, polimorficos: Estudiante / Docente)
    vector<std::unique_ptr<modelo::Beneficiario>> cargarTodos();
    std::unique_ptr<modelo::Beneficiario> cargarPorIdentificador(const string& identificador);
    bool insertar(const modelo::Beneficiario& beneficiario, int& idGenerado);
    bool insertar(const modelo::Beneficiario& beneficiario, const string& usuario,
                  const string& contrasenaHash, int& idGenerado);
    bool actualizar(const modelo::Beneficiario& beneficiario);
    bool guardarEstado(const modelo::Beneficiario& beneficiario);
    bool guardarPeriodo(const modelo::Beneficiario& beneficiario);
    bool guardarCajon(const modelo::Beneficiario& beneficiario);

    // Consultar todos los beneficiarios
    vector<BeneficiarioDTO> obtenerTodos();

    // Buscar por boleta o numero de empleado.
    bool buscarPorIdentificador(const string& identificador, BeneficiarioDTO& resultado);

    // Insertar un beneficiario (Estudiante o Docente). Devuelve el id generado.
    bool insertar(const BeneficiarioDTO& beneficiario, int& idGenerado);
    bool insertar(const BeneficiarioDTO& beneficiario, const string& usuario,
                  const string& contrasenaHash, int& idGenerado);

    // Actualizar datos basicos de un beneficiario existente (por idBeneficiario).
    bool actualizar(const BeneficiarioDTO& beneficiario);

    // Indica si hoy esta dentro del periodo de autorizacion del beneficiario.
    bool periodoVigente(int idBeneficiario, bool& vigente);

    // Cambiar el estado de la cuenta: "Activo" o "Inactivo"
    bool cambiarEstado(int idBeneficiario, const string& nuevoEstado);

    // Renovar el periodo de autorizacion (texto y fechas AAAA-MM-DD)
    bool renovarPeriodo(int idBeneficiario, const string& periodo, const string& inicio, const string& fin);

    // Cambiar el cajon asignado a un beneficiario (numero de cajon y zona)
    bool cambiarCajon(int idBeneficiario, int numCajon, const string& zona);
};

#endif

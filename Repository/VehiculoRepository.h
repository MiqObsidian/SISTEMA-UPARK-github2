#ifndef VEHICULO_REPOSITORY_H
#define VEHICULO_REPOSITORY_H

#include <string>
#include <vector>

#include "RepositoryBase.h"
#include "../DTO/VehiculoDTO.h"
#include "../Model/Vehiculo.h"

using std::string;
using std::vector;

class VehiculoRepository : public RepositoryBase {
public:
    // Constructor
    explicit VehiculoRepository(ConexionBD& conexion);

    std::string nombreTabla() const override { return "Vehiculo"; }

    // Metodos de dominio (Model)
    vector<modelo::Vehiculo> cargarPorBeneficiario(int idBeneficiario);
    bool insertar(const modelo::Vehiculo& vehiculo, int idBeneficiario, int& idGenerado);
    bool actualizar(const modelo::Vehiculo& vehiculo, int idBeneficiario);

    // Insertar un vehiculo (maximo 3 por beneficiario). Devuelve el id generado.
    bool insertar(const VehiculoDTO& vehiculo, int& idGenerado);

    // Listar los vehiculos de un beneficiario
    vector<VehiculoDTO> obtenerPorBeneficiario(int idBeneficiario);

    // Contar los vehiculos de un beneficiario. Devuelve -1 si hubo error.
    int contarPorBeneficiario(int idBeneficiario);

    // Modificar los datos de un vehiculo (idVehiculo e idBeneficiario del DTO)
    bool actualizar(const VehiculoDTO& vehiculo);
};

#endif

#ifndef CAJON_REPOSITORY_H
#define CAJON_REPOSITORY_H

#include <string>
#include <vector>

#include "RepositoryBase.h"
#include "../DTO/CajonDTO.h"
#include "../DTO/ZonaDTO.h"
#include "../Model/Cajon.h"

using std::string;
using std::vector;

class CajonRepository : public RepositoryBase {
private:
    static bool convertirModelo(const CajonDTO& dto, modelo::Cajon& out, string& error);

public:
    // Constructor
    explicit CajonRepository(ConexionBD& conexion);

    std::string nombreTabla() const override { return "Cajones"; }

    // Metodos de dominio (Model)
    bool cargarPorId(int idCajon, modelo::Cajon& resultado);
    bool cargarPorNumeroYZona(int numCajon, const string& zona, modelo::Cajon& resultado);
    vector<modelo::Cajon> cargarPorEstado(modelo::EstadoCajon estado);
    vector<modelo::Cajon> cargarTodos();
    bool guardarEstado(const modelo::Cajon& cajon);
    bool guardarUbicacion(const modelo::Cajon& cajon);

    // Buscar un cajon por su id
    bool buscarPorId(int idCajon, CajonDTO& resultado);

    // Buscar un cajon por su numero y nombre de zona
    bool buscarPorNumeroYZona(int numCajon, const string& zona, CajonDTO& resultado);

    // Cambiar el estado: "Libre", "Ocupado" o "Deshabilitado"
    bool cambiarEstado(int idCajon, const string& nuevoEstado);

    // Listar cajones por estado
    vector<CajonDTO> listarPorEstado(const string& estado);

    // Listar todos los cajones, sin filtrar por estado
    vector<CajonDTO> listarTodos();

    // Listar zonas y capacidad configurada, incluidas las que aun no tienen cajones
    vector<ZonaDTO> listarZonas();

    // Agregar un cajon al final de la numeracion de su zona
    bool agregarCajon(const string& zona, const string& seccion, int fila,
                      int idAdmin, int& numero);

    // Cambiar la ubicacion logica de un cajon
    bool cambiarUbicacion(int idCajon, const string& seccion, int fila);

    // Indica si hay un vehiculo dentro asociado a este cajon (el de su beneficiario)
    bool hayVehiculoDentro(int idCajon, bool& dentro);
};

#endif

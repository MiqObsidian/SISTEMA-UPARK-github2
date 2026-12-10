#ifndef INCIDENCIA_REPOSITORY_H
#define INCIDENCIA_REPOSITORY_H

#include <string>
#include <vector>

#include "RepositoryBase.h"
#include "../DTO/IncidenciaDTO.h"
#include "../Model/Incidencia.h"

using std::string;
using std::vector;

class IncidenciaRepository : public RepositoryBase {
public:
    // Constructor
    explicit IncidenciaRepository(ConexionBD& conexion);

    std::string nombreTabla() const override { return "Incidencias"; }

    // Metodos de dominio (Model)
    bool cargarPorId(int idIncidencia, modelo::Incidencia& resultado);
    bool registrar(const modelo::Incidencia& incidencia, int& idGenerado);
    bool guardarEstado(const modelo::Incidencia& incidencia);

    // Registrar una incidencia (nace "Abierta"). Devuelve el id generado.
    bool registrar(const IncidenciaDTO& incidencia, int& idGenerado);

    // Buscar una incidencia por id
    bool buscarPorId(int idIncidencia, IncidenciaDTO& resultado);

    // Listar incidencias por estado: "Abierta" o "Resuelta"
    vector<IncidenciaDTO> listarPorEstado(const string& estado);

    // Cambiar el estado: "Abierta" o "Resuelta"
    bool cambiarEstado(int idIncidencia, const string& nuevoEstado);
};

#endif

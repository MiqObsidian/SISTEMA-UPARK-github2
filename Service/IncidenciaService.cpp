#include "IncidenciaService.h"
#include "ModelMapper.h"
#include "ServiceUtil.h"
#include "../Model/Incidencia.h"
#include "../Model/Validacion.h"

using namespace std;
using util::resultado;
using util::limpiarError;
using util::recortar;

// Constructor
IncidenciaService::IncidenciaService(IncidenciaRepository& incidencias)
    : incidencias(incidencias) {
}

// Registrar una incidencia usando validacion del Model
ResultadoDTO IncidenciaService::registrar(IncidenciaDTO datos) {
    const string idRegTxt = recortar(datos.idRegistro);
    const string idOpTxt = recortar(datos.idOperador);

    if (!modelo::validacion::soloDigitos(idRegTxt) || idRegTxt.size() > 9 ||
        !modelo::validacion::soloDigitos(idOpTxt) || idOpTxt.size() > 9) {
        return resultado(false, "Los ids de registro y de operador no son validos.");
    }

    modelo::Incidencia inc(datos.tipoIncidencia, datos.descripcion,
                           stoi(idRegTxt), stoi(idOpTxt));
    string error;
    if (!inc.validar(error)) {
        return resultado(false, error);
    }

    int id = 0;
    if (!incidencias.registrar(inc, id)) {
        return resultado(false, limpiarError(incidencias.getUltimoError()));
    }

    return resultado(true, "Incidencia registrada.", to_string(id));
}

// Consultar una incidencia
ResultadoDTO IncidenciaService::consultar(int idIncidencia, IncidenciaDTO& incidencia) {
    if (!incidencias.buscarPorId(idIncidencia, incidencia)) {
        return resultado(false, limpiarError(incidencias.getUltimoError()));
    }
    return resultado(true, "Incidencia encontrada.");
}

// Listar por estado
ResultadoDTO IncidenciaService::listarPorEstado(const string& estado, vector<IncidenciaDTO>& lista) {
    lista = incidencias.listarPorEstado(recortar(estado));
    if (lista.empty() && !incidencias.getUltimoError().empty()) {
        return resultado(false, limpiarError(incidencias.getUltimoError()));
    }
    return resultado(true, "Incidencias encontradas: " + to_string(lista.size()) + ".");
}

// Base de resolver y reabrir usando transiciones de Incidencia
ResultadoDTO IncidenciaService::cambiarEstado(int idIncidencia, const string& nuevoEstado) {
    modelo::Incidencia inc;
    if (!incidencias.cargarPorId(idIncidencia, inc)) {
        return resultado(false, limpiarError(incidencias.getUltimoError()));
    }

    string error;
    const bool ok = (nuevoEstado == "Resuelta")
        ? inc.resolver(error)
        : inc.reabrir(error);
    if (!ok) {
        return resultado(false, error);
    }

    if (!incidencias.guardarEstado(inc)) {
        return resultado(false, limpiarError(incidencias.getUltimoError()));
    }

    return resultado(true, nuevoEstado == "Resuelta"
        ? "Incidencia resuelta."
        : "Incidencia reabierta.");
}

ResultadoDTO IncidenciaService::resolver(int idIncidencia) {
    return cambiarEstado(idIncidencia, "Resuelta");
}

ResultadoDTO IncidenciaService::reabrir(int idIncidencia) {
    return cambiarEstado(idIncidencia, "Abierta");
}

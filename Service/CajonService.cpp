#include "CajonService.h"
#include "ModelMapper.h"
#include "ServiceUtil.h"
#include "../Model/Cajon.h"
#include "../Model/Enums.h"

using namespace std;
using util::resultado;
using util::limpiarError;
using util::recortar;

// Constructor
CajonService::CajonService(CajonRepository& cajones)
    : cajones(cajones) {
}

// Consultar un cajon
ResultadoDTO CajonService::consultar(int numCajon, const string& zona, CajonDTO& cajon) {
    const string z = recortar(zona);
    if (numCajon <= 0 || z.empty()) {
        return resultado(false, "Debe indicar el numero de cajon y la zona.");
    }

    modelo::Cajon modelo;
    if (!cajones.cargarPorNumeroYZona(numCajon, z, modelo)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    cajon = mapper::aDTO(modelo);
    return resultado(true, "Cajon encontrado.");
}

// Listar por estado
ResultadoDTO CajonService::listarPorEstado(const string& estado, vector<CajonDTO>& lista) {
    lista.clear();
    modelo::EstadoCajon estadoEnum = modelo::EstadoCajon::Libre;
    if (!modelo::desdeTexto(recortar(estado), estadoEnum)) {
        return resultado(false, "Estado no valido. Use Libre, Ocupado o Deshabilitado.");
    }

    const vector<modelo::Cajon> modelos = cajones.cargarPorEstado(estadoEnum);
    if (modelos.empty() && !cajones.getUltimoError().empty()) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    lista.reserve(modelos.size());
    for (const modelo::Cajon& c : modelos) {
        lista.push_back(mapper::aDTO(c));
    }

    return resultado(true, "Cajones encontrados: " + to_string(lista.size()) + ".");
}

ResultadoDTO CajonService::listarTodos(vector<CajonDTO>& lista) {
    lista.clear();
    const vector<modelo::Cajon> modelos = cajones.cargarTodos();
    if (modelos.empty() && !cajones.getUltimoError().empty()) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    lista.reserve(modelos.size());
    for (const modelo::Cajon& c : modelos) {
        lista.push_back(mapper::aDTO(c));
    }
    return resultado(true, "Cajones encontrados: " + to_string(lista.size()) + ".");
}

ResultadoDTO CajonService::listarZonas(vector<ZonaDTO>& zonas) {
    zonas = cajones.listarZonas();
    if (zonas.empty() && !cajones.getUltimoError().empty()) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }
    return resultado(true, "Zonas encontradas: " + to_string(zonas.size()) + ".");
}

ResultadoDTO CajonService::agregar(const string& zona, const string& seccionEntrada,
                                   int fila, int idAdmin) {
    if (idAdmin <= 0) {
        return resultado(false, "La sesion de administrador no es valida.");
    }

    modelo::Cajon nuevo(1, zona, seccionEntrada, fila);
    string error;
    if (!nuevo.validar(error)) {
        return resultado(false, error);
    }

    int numero = 0;
    if (!cajones.agregarCajon(nuevo.getZona(), nuevo.getSeccion(), nuevo.getFila(), idAdmin, numero)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    return resultado(true, "Se agrego el cajon " + to_string(numero) + " en " + nuevo.getZona() + ".");
}

ResultadoDTO CajonService::cambiarUbicacion(int idCajon, const string& seccionEntrada, int fila) {
    if (idCajon <= 0) {
        return resultado(false, "Debe seleccionar un cajon valido.");
    }

    modelo::Cajon cajon;
    if (!cajones.cargarPorId(idCajon, cajon)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    bool dentro = false;
    if (!cajones.hayVehiculoDentro(idCajon, dentro)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    string error;
    if (!cajon.cambiarUbicacion(seccionEntrada, fila, dentro, error)) {
        return resultado(false, error);
    }

    if (!cajones.guardarUbicacion(cajon)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }
    return resultado(true, "Se actualizo la ubicacion del cajon.");
}

// Deshabilitar o habilitar un cajon usando las reglas de Cajon
ResultadoDTO CajonService::cambiarEstado(int numCajon, const string& zona, const string& nuevoEstado) {
    const string z = recortar(zona);
    const string nuevo = recortar(nuevoEstado);

    if (numCajon <= 0 || z.empty()) {
        return resultado(false, "Debe indicar el numero de cajon y la zona.");
    }
    if (nuevo == "Ocupado") {
        return resultado(false, "El estado Ocupado solo lo asigna el registro de entrada.");
    }
    if (nuevo != "Libre" && nuevo != "Deshabilitado") {
        return resultado(false, "Estado no valido. Use Libre o Deshabilitado.");
    }

    modelo::Cajon cajon;
    if (!cajones.cargarPorNumeroYZona(numCajon, z, cajon)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    bool dentro = false;
    if (!cajones.hayVehiculoDentro(cajon.getId(), dentro)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    string error;
    const bool ok = (nuevo == "Deshabilitado")
        ? cajon.deshabilitar(dentro, error)
        : cajon.habilitar(dentro, error);
    if (!ok) {
        return resultado(false, error);
    }

    if (!cajones.guardarEstado(cajon)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    return resultado(true, "Estado del cajon actualizado.");
}

// Cantidad de cajones por estado
ResultadoDTO CajonService::resumen(int& libres, int& ocupados, int& deshabilitados) {
    auto contar = [&](modelo::EstadoCajon est, int& out) -> bool {
        const vector<modelo::Cajon> lista = cajones.cargarPorEstado(est);
        if (lista.empty() && !cajones.getUltimoError().empty()) {
            return false;
        }
        out = static_cast<int>(lista.size());
        return true;
    };

    if (!contar(modelo::EstadoCajon::Libre, libres) ||
        !contar(modelo::EstadoCajon::Ocupado, ocupados) ||
        !contar(modelo::EstadoCajon::Deshabilitado, deshabilitados)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    return resultado(true, "Resumen de cajones.");
}

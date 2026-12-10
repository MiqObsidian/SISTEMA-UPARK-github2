#include "VehiculoService.h"
#include "ModelMapper.h"
#include "ServiceUtil.h"
#include "../Model/Validacion.h"
#include "../Model/Vehiculo.h"

using namespace std;
using util::resultado;
using util::limpiarError;
using util::contiene;
using util::recortar;

// Constructor
VehiculoService::VehiculoService(BeneficiarioRepository& beneficiarios, VehiculoRepository& vehiculos)
    : beneficiarios(beneficiarios), vehiculos(vehiculos) {
}

// Registrar un vehiculo usando las reglas de Beneficiario + Vehiculo (friend)
ResultadoDTO VehiculoService::registrar(const string& identificador, VehiculoDTO datos) {
    const string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    modelo::Vehiculo v(datos.placa, datos.marca, datos.modelo, datos.color, datos.tipo);
    string error;
    if (!v.validar(error)) {
        return resultado(false, error);
    }

    auto b = beneficiarios.cargarPorIdentificador(ident);
    if (!b) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    // Beneficiario (friend de Vehiculo) valida estado activo, limite de 3 y asigna propietario
    if (!b->asociarVehiculo(v, error)) {
        return resultado(false, error);
    }

    int id = 0;
    if (!vehiculos.insertar(v, b->getId(), id)) {
        if (contiene(vehiculos.getUltimoError(), "duplicate key")) {
            return resultado(false, "Ya existe un vehiculo registrado con esa placa.");
        }
        return resultado(false, limpiarError(vehiculos.getUltimoError()));
    }

    return resultado(true, "Vehiculo registrado.", to_string(id));
}

// Consultar los vehiculos de un beneficiario
ResultadoDTO VehiculoService::consultar(const string& identificador, vector<VehiculoDTO>& lista) {
    lista.clear();
    const string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    auto b = beneficiarios.cargarPorIdentificador(ident);
    if (!b) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    for (const modelo::Vehiculo& v : b->getVehiculos()) {
        lista.push_back(mapper::aDTO(v));
    }

    return resultado(true, "Vehiculos encontrados: " + to_string(lista.size()) + ".");
}

// Modificar un vehiculo
ResultadoDTO VehiculoService::actualizar(const string& identificador, VehiculoDTO datos) {
    const string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    const string idTxt = recortar(datos.idVehiculo);
    if (!modelo::validacion::soloDigitos(idTxt) || idTxt.size() > 9) {
        return resultado(false, "El id del vehiculo no es valido.");
    }
    const int idVehiculo = stoi(idTxt);

    auto b = beneficiarios.cargarPorIdentificador(ident);
    if (!b) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }
    if (!b->estaActiva()) {
        return resultado(false, "El beneficiario no esta activo.");
    }

    modelo::Vehiculo* v = b->buscarVehiculoPorId(idVehiculo);
    if (!v) {
        return resultado(false, "El vehiculo no pertenece al beneficiario indicado.");
    }

    string error;
    if (!v->actualizarDatos(datos.placa, datos.marca, datos.modelo, datos.color, datos.tipo, error)) {
        return resultado(false, error);
    }

    if (!vehiculos.actualizar(*v, b->getId())) {
        if (contiene(vehiculos.getUltimoError(), "duplicate key")) {
            return resultado(false, "Ya existe un vehiculo registrado con esa placa.");
        }
        return resultado(false, limpiarError(vehiculos.getUltimoError()));
    }

    return resultado(true, "Vehiculo actualizado.", idTxt);
}

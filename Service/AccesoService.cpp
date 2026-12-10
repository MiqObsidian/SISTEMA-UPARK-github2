#include "AccesoService.h"
#include "ServiceUtil.h"
#include "../Model/Cajon.h"
#include "../Model/ControlAcceso.h"
#include "../Model/Validacion.h"

using namespace std;
using util::resultado;

// Constructor
AccesoService::AccesoService(BeneficiarioRepository& beneficiarios,
                             VehiculoRepository& vehiculos,
                             RegistroRepository& registros)
    : beneficiarios(beneficiarios), vehiculos(vehiculos), registros(registros) {
}

// Quita el prefijo "[SQLSTATE] [Microsoft][ODBC...]" y deja el mensaje final
string AccesoService::limpiarError(const string& error) {
    return util::limpiarError(error);
}

// Buscar el registro abierto de un beneficiario
bool AccesoService::buscarRegistroAbierto(int idBeneficiario, RegistroDTO& registro, string& error) {
    vector<RegistroDTO> dentro = registros.obtenerVehiculosDentro();
    if (dentro.empty() && !registros.getUltimoError().empty()) {
        error = limpiarError(registros.getUltimoError());
        return false;
    }

    for (const RegistroDTO& r : dentro) {
        if (r.idBeneficiario == to_string(idBeneficiario)) {
            registro = r;
            return true;
        }
    }

    error = "El beneficiario no tiene un vehiculo dentro.";
    return false;
}

// Registrar la entrada delegando las reglas al Model (Beneficiario + ControlAcceso)
ResultadoDTO AccesoService::registrarEntrada(const string& identificador, const string& placa, int idOperador) {
    if (identificador.empty() || placa.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado y la placa.");
    }

    // 1. Cargar agregado Beneficiario (polimorfico: Estudiante o Docente + Vehiculos)
    auto ben = beneficiarios.cargarPorIdentificador(identificador);
    if (!ben) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    // 2. Validar placa dentro del agregado
    const modelo::Vehiculo* vehiculo = ben->buscarVehiculoPorPlaca(placa);
    if (!vehiculo) {
        return resultado(false, "La placa no esta registrada para este beneficiario.");
    }

    // 3. ControlAcceso (friend de Cajon y Registro) valida vigencia y abre la estancia
    modelo::Cajon cajon(ben->getNumCajon(), ben->getZona(), "A", 1);

    modelo::Registro nuevoRegistro;
    string error;
    if (!modelo::ControlAcceso::registrarEntrada(
            *ben, *vehiculo, cajon, idOperador,
            modelo::validacion::fechaHoy(),
            modelo::validacion::fechaHoraAhora(),
            nuevoRegistro, error)) {
        return resultado(false, error);
    }

    // 4. Persistir atomicamente (SQL Server valida ademas estado real del cajon y concurrencia)
    int idRegistro = 0;
    if (!registros.registrarEntrada(nuevoRegistro, idRegistro)) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    return resultado(true, "Entrada registrada.", to_string(idRegistro));
}

// Solicitar la salida
ResultadoDTO AccesoService::solicitarSalida(const string& identificador) {
    if (identificador.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    auto ben = beneficiarios.cargarPorIdentificador(identificador);
    if (!ben) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    modelo::Registro abierto;
    if (!registros.cargarAbiertoPorBeneficiario(ben->getId(), abierto)) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    string error;
    if (!abierto.solicitarSalida(error)) {
        return resultado(false, error);
    }

    if (!registros.guardarSolicitudSalida(abierto)) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    return resultado(true, "Solicitud de salida enviada.", to_string(abierto.getId()));
}

// Confirmar la salida usando ControlAcceso (friend de Cajon y Registro)
ResultadoDTO AccesoService::confirmarSalida(const string& identificador) {
    if (identificador.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    auto ben = beneficiarios.cargarPorIdentificador(identificador);
    if (!ben) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    modelo::Registro abierto;
    if (!registros.cargarAbiertoPorBeneficiario(ben->getId(), abierto)) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    string error;
    if (!modelo::ControlAcceso::confirmarSalida(
            abierto, modelo::validacion::fechaHoraAhora(), error)) {
        return resultado(false, error);
    }

    if (!registros.guardarSalida(abierto)) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    return resultado(true, "Salida registrada.", to_string(abierto.getId()));
}

// Vehiculos que estan dentro ahora
ResultadoDTO AccesoService::consultarVehiculosDentro(vector<RegistroDTO>& lista) {
    lista = registros.obtenerVehiculosDentro();
    if (lista.empty() && !registros.getUltimoError().empty()) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }
    return resultado(true, "Vehiculos dentro: " + to_string(lista.size()) + ".");
}

// Historial de un beneficiario
ResultadoDTO AccesoService::consultarHistorial(const string& identificador, vector<RegistroDTO>& lista) {
    if (identificador.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    auto ben = beneficiarios.cargarPorIdentificador(identificador);
    if (!ben) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    lista = registros.obtenerHistorialPorBeneficiario(ben->getId());
    if (lista.empty() && !registros.getUltimoError().empty()) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }
    return resultado(true, "Movimientos encontrados: " + to_string(lista.size()) + ".");
}

ResultadoDTO AccesoService::consultarHistorialPorFiltros(
    const string& fecha, const string& zona, const string& operador, const string& turno,
    vector<HistorialDTO>& lista) {
    if (!modelo::validacion::fechaValida(fecha)) {
        return resultado(false, "La fecha del historial debe tener formato AAAA-MM-DD.");
    }

    lista = registros.obtenerHistorial(fecha, zona, operador, turno);
    if (lista.empty() && !registros.getUltimoError().empty()) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }
    return resultado(true, "Registros encontrados: " + to_string(lista.size()) + ".");
}

ResultadoDTO AccesoService::consultarOpcionesHistorial(
    vector<string>& zonas, vector<string>& operadores, vector<string>& turnos) {
    if (!registros.obtenerOpcionesHistorial(zonas, operadores, turnos)) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }
    return resultado(true, "Filtros de historial cargados.");
}

ResultadoDTO AccesoService::consultarUltimosMovimientos(vector<MovimientoDTO>& lista) {
    lista = registros.obtenerUltimosMovimientos();
    if (lista.empty() && !registros.getUltimoError().empty()) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }
    return resultado(true, "Movimientos recientes: " + to_string(lista.size()) + ".");
}

ResultadoDTO AccesoService::consultarConteosDeHoy(int& entradas, int& salidas) {
    if (!registros.obtenerConteosDeHoy(entradas, salidas)) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }
    return resultado(true, "Resumen diario consultado.");
}

#include "BeneficiarioService.h"
#include "ModelMapper.h"
#include "PasswordHasher.h"
#include "ServiceUtil.h"
#include "../Model/Docente.h"
#include "../Model/Estudiante.h"
#include "../Model/PeriodoAutorizacion.h"
#include "../Model/Validacion.h"

#include <memory>

using namespace std;
using util::resultado;
using util::limpiarError;
using util::contiene;
using util::recortar;

// Constructor
BeneficiarioService::BeneficiarioService(BeneficiarioRepository& beneficiarios, RegistroRepository& registros)
    : beneficiarios(beneficiarios), registros(registros) {
}

// Alta de un beneficiario (usa polimorfismo: Estudiante o Docente como Beneficiario)
ResultadoDTO BeneficiarioService::registrar(BeneficiarioDTO datos) {
    return registrarInterno(datos, "", false);
}

ResultadoDTO BeneficiarioService::registrar(BeneficiarioDTO datos, const string& contrasena) {
    return registrarInterno(datos, contrasena, true);
}

ResultadoDTO BeneficiarioService::registrarInterno(BeneficiarioDTO datos, const string& contrasena,
                                                   bool requiereContrasena) {
    const string tipo = recortar(datos.tipoBeneficiario);
    if (tipo != "Estudiante" && tipo != "Docente") {
        return resultado(false, "El tipo de beneficiario debe ser Estudiante o Docente.");
    }

    const string cajonTxt = recortar(datos.cajonAsignado);
    const string zonaTxt = recortar(datos.areaEstacionamiento);
    const bool tieneCajon = !cajonTxt.empty() || !zonaTxt.empty();
    int numCajon = 0;
    if (tieneCajon) {
        if (!modelo::validacion::soloDigitos(cajonTxt) || cajonTxt.size() > 9) {
            return resultado(false, "El numero de cajon no es valido.");
        }
        numCajon = stoi(cajonTxt);
        if (zonaTxt.empty()) {
            return resultado(false, "La zona del cajon es obligatoria.");
        }
    }

    string error;
    modelo::PeriodoAutorizacion periodo;
    const bool tienePeriodo = !recortar(datos.periodoAutorizacion).empty() ||
                              !recortar(datos.periodoInicio).empty() ||
                              !recortar(datos.periodoFin).empty();
    if (tienePeriodo) {
        if (!modelo::PeriodoAutorizacion::crear(
                datos.periodoAutorizacion, datos.periodoInicio, datos.periodoFin, periodo, error)) {
            return resultado(false, error);
        }
    }

    if (requiereContrasena && contrasena.size() != 8) {
        return resultado(false, "La contrasena debe tener exactamente 8 caracteres.");
    }

    string hashContrasena;
    if (requiereContrasena) {
        hashContrasena = PasswordHasher::hashear(contrasena);
        if (hashContrasena.empty()) {
            return resultado(false, "No se pudo generar el hash de la contrasena.");
        }
    }

    // Construccion polimorfica del modelo
    std::unique_ptr<modelo::Beneficiario> modeloBen;
    if (tipo == "Estudiante") {
        modeloBen = make_unique<modelo::Estudiante>(
            datos.nombre, datos.apellido, datos.correo, datos.telefono,
            periodo, numCajon, zonaTxt, datos.identificadorInstitucional);
    } else {
        modeloBen = make_unique<modelo::Docente>(
            datos.nombre, datos.apellido, datos.correo, datos.telefono,
            periodo, numCajon, zonaTxt, datos.identificadorInstitucional);
    }

    // Nuevo registro nace Activo por defecto en el Model; solo validamos si se envio otro valor
    const string estadoTxt = recortar(datos.estado);
    if (!estadoTxt.empty()) {
        modelo::EstadoCuenta estadoEnum = modelo::EstadoCuenta::Activo;
        if (!modelo::desdeTexto(estadoTxt, estadoEnum)) {
            return resultado(false, "El estado debe ser Activo o Inactivo.");
        }
        if (estadoEnum == modelo::EstadoCuenta::Inactivo) {
            if (!modeloBen->darDeBaja(false, error)) {
                return resultado(false, error);
            }
        }
    }

    if (!modeloBen->validar(error)) {
        return resultado(false, error);
    }

    // Que no exista ya un beneficiario con ese identificador
    if (beneficiarios.cargarPorIdentificador(modeloBen->identificadorInstitucional())) {
        return resultado(false, "Ya existe un beneficiario con ese identificador.");
    }
    if (beneficiarios.getUltimoError().rfind("No se encontro", 0) != 0) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    int id = 0;
    const bool insertado = requiereContrasena
        ? beneficiarios.insertar(*modeloBen, modeloBen->identificadorInstitucional(), hashContrasena, id)
        : beneficiarios.insertar(*modeloBen, id);
    if (!insertado) {
        if (contiene(beneficiarios.getUltimoError(), "duplicate key")) {
            return resultado(false, "El cajon indicado ya esta asignado a otro beneficiario.");
        }
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, "Beneficiario registrado.", to_string(id));
}

// Actualizar datos personales
ResultadoDTO BeneficiarioService::actualizar(BeneficiarioDTO datos) {
    const string idTxt = recortar(datos.idBeneficiario);
    if (!modelo::validacion::soloDigitos(idTxt) || idTxt.size() > 9) {
        return resultado(false, "El id del beneficiario no es valido.");
    }
    const int id = stoi(idTxt);

    const string estadoTxt = recortar(datos.estado);
    if (estadoTxt.empty()) {
        return resultado(false, "El estado es obligatorio.");
    }
    modelo::EstadoCuenta estadoEnum = modelo::EstadoCuenta::Activo;
    if (!modelo::desdeTexto(estadoTxt, estadoEnum)) {
        return resultado(false, "El estado debe ser Activo o Inactivo.");
    }

    const string periodoTxt = recortar(datos.periodoAutorizacion);
    if (periodoTxt.empty() || periodoTxt.size() > 15) {
        return resultado(false, "El periodo es obligatorio (maximo 15 caracteres).");
    }

    string error;
    if (!modelo::CuentaPerfil::validarDatosPersonales(
            recortar(datos.nombre), recortar(datos.apellido),
            recortar(datos.correo), recortar(datos.telefono), error)) {
        return resultado(false, error);
    }

    BeneficiarioDTO limpio = datos;
    limpio.idBeneficiario = idTxt;
    limpio.estado = estadoTxt;
    limpio.nombre = recortar(datos.nombre);
    limpio.apellido = recortar(datos.apellido);
    limpio.correo = recortar(datos.correo);
    limpio.telefono = recortar(datos.telefono);
    limpio.periodoAutorizacion = periodoTxt;

    if (!beneficiarios.actualizar(limpio)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, "Beneficiario actualizado.");
}

// Renovar el periodo
ResultadoDTO BeneficiarioService::renovarPeriodo(const string& identificador, const string& periodo,
                                                 const string& inicio, const string& fin) {
    const string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    string error;
    modelo::PeriodoAutorizacion nuevoPeriodo;
    if (!modelo::PeriodoAutorizacion::crear(periodo, inicio, fin, nuevoPeriodo, error)) {
        return resultado(false, error);
    }

    auto b = beneficiarios.cargarPorIdentificador(ident);
    if (!b) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    if (!b->renovarPeriodo(nuevoPeriodo, error)) {
        return resultado(false, error);
    }

    if (!beneficiarios.guardarPeriodo(*b)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, "Periodo actualizado.");
}

// Base de baja y reactivacion usando reglas de Beneficiario
ResultadoDTO BeneficiarioService::cambiarEstado(const string& identificador, bool darDeBaja) {
    const string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    auto b = beneficiarios.cargarPorIdentificador(ident);
    if (!b) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    string error;
    if (darDeBaja) {
        modelo::Registro abierto;
        const bool tieneDentro = registros.cargarAbiertoPorBeneficiario(b->getId(), abierto);
        if (!tieneDentro &&
            registros.getUltimoError().rfind("El beneficiario no tiene", 0) != 0 &&
            !registros.getUltimoError().empty()) {
            return resultado(false, limpiarError(registros.getUltimoError()));
        }
        if (!b->darDeBaja(tieneDentro, error)) {
            return resultado(false, error);
        }
    } else {
        if (!b->reactivar(error)) {
            return resultado(false, error);
        }
    }

    if (!beneficiarios.guardarEstado(*b)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, darDeBaja ? "Beneficiario dado de baja." : "Beneficiario reactivado.");
}

ResultadoDTO BeneficiarioService::darDeBaja(const string& identificador) {
    return cambiarEstado(identificador, true);
}

ResultadoDTO BeneficiarioService::reactivar(const string& identificador) {
    return cambiarEstado(identificador, false);
}

// Consultar un beneficiario (polimorfismo: mapea Estudiante o Docente via Beneficiario&)
ResultadoDTO BeneficiarioService::consultar(const string& identificador, BeneficiarioDTO& beneficiario) {
    const string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    auto b = beneficiarios.cargarPorIdentificador(ident);
    if (!b) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    beneficiario = mapper::aDTO(*b);
    return resultado(true, "Beneficiario encontrado.");
}

ResultadoDTO BeneficiarioService::periodoVigente(const string& identificador, bool& vigente) {
    const string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    auto b = beneficiarios.cargarPorIdentificador(ident);
    if (!b) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    vigente = b->periodoVigente(modelo::validacion::fechaHoy());
    return resultado(true, vigente ? "Autorizacion vigente." : "El periodo de autorizacion no esta vigente.");
}

// Listar todos los beneficiarios
ResultadoDTO BeneficiarioService::listar(vector<BeneficiarioDTO>& lista) {
    lista.clear();
    const auto modelos = beneficiarios.cargarTodos();
    if (modelos.empty() && !beneficiarios.getUltimoError().empty()) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    lista.reserve(modelos.size());
    for (const auto& b : modelos) {
        lista.push_back(mapper::aDTO(*b));
    }

    return resultado(true, "Beneficiarios encontrados: " + to_string(lista.size()) + ".");
}

// Cambiar el cajon asignado a un beneficiario
ResultadoDTO BeneficiarioService::cambiarCajon(const string& identificador, int numCajon, const string& zona) {
    const string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    auto b = beneficiarios.cargarPorIdentificador(ident);
    if (!b) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    string error;
    if (!b->asignarCajon(numCajon, zona, error)) {
        return resultado(false, error);
    }

    if (!beneficiarios.guardarCajon(*b)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, "Cajon actualizado.");
}

#include "AuthService.h"
#include "PasswordHasher.h"
#include "ServiceUtil.h"

using namespace std;
using util::resultado;

static const size_t LONGITUD_MINIMA = 8;
static const string MENSAJE_CREDENCIALES = "Usuario o contrasena incorrectos.";

// Constructor
AuthService::AuthService(CuentaRepository& cuentas)
    : cuentas(cuentas) {
}

string AuthService::limpiarError(const string& error) {
    return util::limpiarError(error);
}

// Iniciar sesion devolviendo entidad polimorfica (Admin u Operador)
ResultadoDTO AuthService::iniciarSesion(const string& usuario, const string& contrasena,
                                        std::unique_ptr<modelo::CuentaPersonal>& cuentaOut) {
    cuentaOut.reset();
    if (usuario.empty() || contrasena.empty()) {
        return resultado(false, "Debe indicar usuario y contrasena.");
    }

    auto encontrada = cuentas.cargarPorUsuario(usuario);
    if (!encontrada) {
        if (cuentas.getUltimoError().rfind("No existe una cuenta", 0) == 0) {
            return resultado(false, MENSAJE_CREDENCIALES, "CREDENCIALES");
        }
        return resultado(false, limpiarError(cuentas.getUltimoError()));
    }

    // Verificacion delegada a CuentaPersonal usando la interfaz IVerificadorHash:
    // el hash nunca sale del objeto de dominio.
    const VerificadorPasswordHasher verificador;
    if (!encontrada->verificarContrasena(verificador, contrasena)) {
        return resultado(false, MENSAJE_CREDENCIALES, "CREDENCIALES");
    }

    if (!encontrada->estaActiva()) {
        return resultado(false, "La cuenta no esta activa.");
    }

    const string rol = encontrada->rol();
    cuentaOut = std::move(encontrada);
    return resultado(true, "Inicio de sesion correcto.", rol);
}

// Sobrecarga de compatibilidad con CuentaDTO
ResultadoDTO AuthService::iniciarSesion(const string& usuario, const string& contrasena, CuentaDTO& cuenta) {
    std::unique_ptr<modelo::CuentaPersonal> modeloCuenta;
    const ResultadoDTO r = iniciarSesion(usuario, contrasena, modeloCuenta);
    if (!r.exito || !modeloCuenta) {
        return r;
    }

    cuenta.idCuenta = to_string(modeloCuenta->getId());
    cuenta.usuario = modeloCuenta->getUsuario();
    cuenta.contrasenaHash.clear();
    cuenta.estado = modelo::aTexto(modeloCuenta->getEstado());
    cuenta.nombre = modeloCuenta->getNombre();
    cuenta.apellido = modeloCuenta->getApellido();
    cuenta.correo = modeloCuenta->getCorreo();
    cuenta.telefono = modeloCuenta->getTelefono();
    cuenta.rol = modeloCuenta->rol();
    return r;
}

// Establecer una contrasena
ResultadoDTO AuthService::establecerContrasena(int idCuenta, const string& contrasenaNueva) {
    if (contrasenaNueva.size() < LONGITUD_MINIMA) {
        return resultado(false, "La contrasena debe tener al menos 8 caracteres.");
    }

    const string hash = PasswordHasher::hashear(contrasenaNueva);
    if (hash.empty()) {
        return resultado(false, "No se pudo generar el hash de la contrasena.");
    }

    if (!cuentas.actualizarContrasenaHash(idCuenta, hash)) {
        return resultado(false, limpiarError(cuentas.getUltimoError()));
    }

    return resultado(true, "Contrasena actualizada.");
}

// Cambiar la contrasena (requiere la actual)
ResultadoDTO AuthService::cambiarContrasena(const string& usuario, const string& contrasenaActual, const string& contrasenaNueva) {
    auto cuenta = cuentas.cargarPorUsuario(usuario);
    const VerificadorPasswordHasher verificador;
    if (!cuenta || !cuenta->verificarContrasena(verificador, contrasenaActual)) {
        return resultado(false, MENSAJE_CREDENCIALES);
    }

    return establecerContrasena(cuenta->getId(), contrasenaNueva);
}

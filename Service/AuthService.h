#ifndef AUTH_SERVICE_H
#define AUTH_SERVICE_H

#include <memory>
#include <string>

#include "../DTO/ResultadoDTO.h"
#include "../DTO/CuentaDTO.h"
#include "../Model/CuentaPersonal.h"
#include "../Repository/CuentaRepository.h"

using std::string;

class AuthService {
private:
    CuentaRepository& cuentas;

    // Quita el prefijo tecnico de ODBC: deja solo el mensaje legible
    static string limpiarError(const string& error);

public:
    // Constructor
    explicit AuthService(CuentaRepository& cuentas);

    // Login con Model polimorfico (Admin u Operador)
    ResultadoDTO iniciarSesion(const string& usuario, const string& contrasena,
                               std::unique_ptr<modelo::CuentaPersonal>& cuenta);

    // Login (sobrecarga de compatibilidad para pruebas con DTO)
    ResultadoDTO iniciarSesion(const string& usuario, const string& contrasena, CuentaDTO& cuenta);

    // Asigna una contrasena a una cuenta (alta o restablecimiento hecho por el Admin)
    ResultadoDTO establecerContrasena(int idCuenta, const string& contrasenaNueva);

    // La propia persona cambia su contrasena
    ResultadoDTO cambiarContrasena(const string& usuario, const string& contrasenaActual, const string& contrasenaNueva);
};

#endif

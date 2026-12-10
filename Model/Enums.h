#ifndef MODELO_ENUMS_H
#define MODELO_ENUMS_H

#include <string>

namespace modelo {

enum class Accion {
    ConsultarOperacion,
    ConsultarBeneficiario,
    GestionarVehiculos,
    CambiarContrasenaPropia,
    RegistrarEntrada,
    ConfirmarSalida,
    RegistrarIncidencia,
    GestionarBeneficiarios,
    GestionarCajones,
    ConsultarHistorial,
    ResolverIncidencia,
    RestablecerContrasena
};

// Encapsulamiento
enum class EstadoCuenta { Activo, Inactivo };
enum class EstadoCajon { Libre, Ocupado, Deshabilitado };
enum class EstadoIncidencia { Abierta, Resuelta };

inline std::string aTexto(EstadoCuenta e) {
    return e == EstadoCuenta::Activo ? "Activo" : "Inactivo";
}

inline bool desdeTexto(const std::string& t, EstadoCuenta& e) {
    if (t == "Activo")   { e = EstadoCuenta::Activo;   return true; }
    if (t == "Inactivo") { e = EstadoCuenta::Inactivo; return true; }
    return false;
}

inline std::string aTexto(EstadoCajon e) {
    switch (e) {
        case EstadoCajon::Libre:   return "Libre";
        case EstadoCajon::Ocupado: return "Ocupado";
        default:                   return "Deshabilitado";
    }
}

inline bool desdeTexto(const std::string& t, EstadoCajon& e) {
    if (t == "Libre")         { e = EstadoCajon::Libre;         return true; }
    if (t == "Ocupado")       { e = EstadoCajon::Ocupado;       return true; }
    if (t == "Deshabilitado") { e = EstadoCajon::Deshabilitado; return true; }
    return false;
}

inline std::string aTexto(EstadoIncidencia e) {
    return e == EstadoIncidencia::Abierta ? "Abierta" : "Resuelta";
}

inline bool desdeTexto(const std::string& t, EstadoIncidencia& e) {
    if (t == "Abierta")  { e = EstadoIncidencia::Abierta;  return true; }
    if (t == "Resuelta") { e = EstadoIncidencia::Resuelta; return true; }
    return false;
}

}  // namespace modelo

#endif

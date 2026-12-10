#ifndef CONTROLLER_UTIL_H
#define CONTROLLER_UTIL_H

#include "Sesion.h"
#include "../DTO/ResultadoDTO.h"
#include "../Model/Enums.h"

namespace ctrl {

    inline ResultadoDTO sinPermiso(const Sesion& sesion) {
        ResultadoDTO r;
        r.exito = false;
        r.mensaje = sesion.estaActiva()
            ? "No tiene permiso para realizar esta accion."
            : "Debe iniciar sesion.";
        return r;
    }

    inline ResultadoDTO autorizado() {
        ResultadoDTO r;
        r.exito = true;
        return r;
    }

    // Polimorfismo
    inline ResultadoDTO exigir(const Sesion& sesion, modelo::Accion accion) {
        return sesion.puede(accion) ? autorizado() : sinPermiso(sesion);
    }

    inline ResultadoDTO exigirAdmin(const Sesion& sesion) {
        return sesion.esAdmin() ? autorizado() : sinPermiso(sesion);
    }

    inline ResultadoDTO exigirOperador(const Sesion& sesion) {
        return sesion.esOperador() ? autorizado() : sinPermiso(sesion);
    }

    inline ResultadoDTO exigirPersonal(const Sesion& sesion) {
        return exigir(sesion, modelo::Accion::ConsultarOperacion);
    }

    inline ResultadoDTO exigirSesion(const Sesion& sesion) {
        return sesion.estaActiva() ? autorizado() : sinPermiso(sesion);
    }
}

#endif

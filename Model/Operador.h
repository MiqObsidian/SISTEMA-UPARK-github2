#ifndef MODELO_OPERADOR_H
#define MODELO_OPERADOR_H

#include <string>
#include "CuentaPersonal.h"

namespace modelo {

// Herencia
class Operador : public CuentaPersonal {
private:
    std::string turno;

    // Clase amiga
    friend class ModelHydrator;

public:
    Operador(const std::string& usuario, const std::string& nombre, const std::string& apellido,
             const std::string& correo, const std::string& telefono, const std::string& turno);

    // Getters
    const std::string& getTurno() const { return turno; }

    // Setters
    bool setTurno(const std::string& nuevoTurno, std::string& error);

    // Polimorfismo
    std::string tipoEntidad() const override { return "Operador"; }
    std::string rol() const override { return "Operador"; }
    std::string describirPermisos() const override {
        return "Puede registrar entradas, confirmar salidas y reportar incidencias.";
    }
    bool puede(Accion accion) const override;
};

}  // namespace modelo

#endif

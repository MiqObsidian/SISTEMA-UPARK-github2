#ifndef SESION_H
#define SESION_H

#include <memory>
#include <string>

#include "../DTO/CuentaDTO.h"
#include "../Model/CuentaPersonal.h"
#include "../Model/Enums.h"

using std::string;

class Sesion {
private:
    // Polimorfismo
    std::unique_ptr<modelo::CuentaPersonal> cuenta;

public:
    Sesion() = default;

    void iniciar(std::unique_ptr<modelo::CuentaPersonal> nuevaCuenta);
    void iniciar(const CuentaDTO& cuentaDto);
    void cerrar();

    bool estaActiva() const;
    bool esAdmin() const;
    bool esOperador() const;
    // Polimorfismo
    bool puede(modelo::Accion accion) const;

    // Getters
    const modelo::CuentaPersonal* cuentaActual() const { return cuenta.get(); }
    int getIdCuenta() const;
    string getUsuario() const;
    string getNombreCompleto() const;
    string getRol() const;
};

#endif

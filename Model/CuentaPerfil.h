#ifndef MODELO_CUENTA_PERFIL_H
#define MODELO_CUENTA_PERFIL_H

#include <string>

#include "Entidad.h"
#include "Enums.h"

namespace modelo {

// Abstraccion
// Herencia
class CuentaPerfil : public Entidad {
private:
    std::string nombre;
    std::string apellido;
    std::string correo;
    std::string telefono;
    std::string fechaCreacion;
    EstadoCuenta estado = EstadoCuenta::Activo;

    // Clase amiga
    friend class ModelHydrator;

protected:
    CuentaPerfil(const std::string& nombre, const std::string& apellido,
                 const std::string& correo, const std::string& telefono);

    void cambiarEstado(EstadoCuenta nuevo) { estado = nuevo; }

public:
    static bool validarDatosPersonales(const std::string& nombre, const std::string& apellido,
                                       const std::string& correo, const std::string& telefono,
                                       std::string& error);

    // Getters
    const std::string& getNombre() const { return nombre; }
    const std::string& getApellido() const { return apellido; }
    const std::string& getCorreo() const { return correo; }
    const std::string& getTelefono() const { return telefono; }
    const std::string& getFechaCreacion() const { return fechaCreacion; }
    EstadoCuenta getEstado() const { return estado; }

    std::string nombreCompleto() const;
    bool estaActiva() const { return estado == EstadoCuenta::Activo; }

    // Setters
    bool setDatosPersonales(const std::string& nombre, const std::string& apellido,
                            const std::string& correo, const std::string& telefono,
                            std::string& error);

    // Polimorfismo
    bool validar(std::string& error) const override;
    virtual std::string rol() const = 0;
    virtual std::string describirPermisos() const = 0;
};

}  // namespace modelo

#endif

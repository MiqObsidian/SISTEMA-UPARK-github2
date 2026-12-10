#ifndef MODELO_VEHICULO_H
#define MODELO_VEHICULO_H

#include <string>
#include "Entidad.h"

namespace modelo {

class Beneficiario;

// Herencia
class Vehiculo : public Entidad {
private:
    std::string placa;
    std::string marca;
    std::string modelo;
    std::string color;
    std::string tipo;
    int idPropietario = 0;

    // Clase amiga
    friend class Beneficiario;
    // Clase amiga
    friend class ModelHydrator;

    static bool placaValida(const std::string& placa);
    static bool textoCampoValido(const std::string& valor);

public:
    Vehiculo() = default;
    Vehiculo(const std::string& placa, const std::string& marca, const std::string& modelo,
             const std::string& color, const std::string& tipo);

    // Getters
    const std::string& getPlaca() const { return placa; }
    const std::string& getMarca() const { return marca; }
    const std::string& getModelo() const { return modelo; }
    const std::string& getColor() const { return color; }
    const std::string& getTipo() const { return tipo; }
    int getIdPropietario() const { return idPropietario; }

    // Setters
    bool setPlaca(const std::string& nuevaPlaca, std::string& error);
    bool setMarca(const std::string& nuevaMarca, std::string& error);
    bool setModelo(const std::string& nuevoModelo, std::string& error);
    bool setColor(const std::string& nuevoColor, std::string& error);
    bool setTipo(const std::string& nuevoTipo, std::string& error);
    bool actualizarDatos(const std::string& nuevaPlaca, const std::string& nuevaMarca,
                         const std::string& nuevoModelo, const std::string& nuevoColor,
                         const std::string& nuevoTipo, std::string& error);

    // Polimorfismo
    bool validar(std::string& error) const override;
    std::string tipoEntidad() const override { return "Vehiculo"; }
};

}  // namespace modelo

#endif

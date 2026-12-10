#ifndef MODELO_ENTIDAD_H
#define MODELO_ENTIDAD_H

#include <string>

namespace modelo {

class ModelHydrator;

// Abstraccion
class Entidad {
private:
    int id = 0;

    // Clase amiga
    friend class ModelHydrator;

protected:
    Entidad() = default;
    Entidad(const Entidad&) = default;
    Entidad& operator=(const Entidad&) = default;

public:
    virtual ~Entidad() = default;

    // Getters
    int getId() const { return id; }
    bool esNueva() const { return id == 0; }

    // Polimorfismo
    virtual bool validar(std::string& error) const = 0;
    virtual std::string tipoEntidad() const = 0;
};

}  // namespace modelo

#endif

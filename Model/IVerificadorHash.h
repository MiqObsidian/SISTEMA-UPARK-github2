#ifndef MODELO_IVERIFICADOR_HASH_H
#define MODELO_IVERIFICADOR_HASH_H

#include <string>

namespace modelo {

// Abstraccion
class IVerificadorHash {
public:
    virtual ~IVerificadorHash() = default;
    // Polimorfismo
    virtual bool verificar(const std::string& contrasenaPlana, const std::string& hashAlmacenado) const = 0;
};

}  // namespace modelo

#endif

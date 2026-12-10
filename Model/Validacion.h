#ifndef MODELO_VALIDACION_H
#define MODELO_VALIDACION_H

#include <string>

namespace modelo {
namespace validacion {

    std::string recortar(const std::string& texto);
    std::string mayusculas(std::string texto);
    bool soloDigitos(const std::string& texto);
    bool alfanumerico(const std::string& texto);
    bool fechaValida(const std::string& fecha);
    std::string fechaHoy();
    std::string fechaHoraAhora();

}  // namespace validacion
}  // namespace modelo

#endif

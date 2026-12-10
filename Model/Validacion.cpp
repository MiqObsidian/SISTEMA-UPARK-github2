#include "Validacion.h"

#include <algorithm>
#include <cctype>
#include <ctime>

namespace modelo {
namespace validacion {

std::string recortar(const std::string& texto) {
    const size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) {
        return "";
    }
    const size_t fin = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fin - inicio + 1);
}

std::string mayusculas(std::string texto) {
    std::transform(texto.begin(), texto.end(), texto.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return texto;
}

bool soloDigitos(const std::string& texto) {
    return !texto.empty() &&
           std::all_of(texto.begin(), texto.end(),
                       [](unsigned char c) { return std::isdigit(c) != 0; });
}

bool alfanumerico(const std::string& texto) {
    return !texto.empty() &&
           std::all_of(texto.begin(), texto.end(),
                       [](unsigned char c) { return std::isalnum(c) != 0; });
}

bool fechaValida(const std::string& fecha) {
    if (fecha.size() != 10 || fecha[4] != '-' || fecha[7] != '-') {
        return false;
    }
    const std::string anio = fecha.substr(0, 4);
    const std::string mes = fecha.substr(5, 2);
    const std::string dia = fecha.substr(8, 2);
    if (!soloDigitos(anio) || !soloDigitos(mes) || !soloDigitos(dia)) {
        return false;
    }
    const int m = std::stoi(mes);
    const int d = std::stoi(dia);
    return m >= 1 && m <= 12 && d >= 1 && d <= 31;
}

static std::string formatear(const char* formato) {
    std::time_t ahora = std::time(nullptr);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &ahora);
#else
    localtime_r(&ahora, &local);
#endif
    char buffer[32] = {0};
    std::strftime(buffer, sizeof(buffer), formato, &local);
    return buffer;
}

std::string fechaHoy() {
    return formatear("%Y-%m-%d");
}

std::string fechaHoraAhora() {
    return formatear("%Y-%m-%d %H:%M:%S");
}

}  // namespace validacion
}  // namespace modelo

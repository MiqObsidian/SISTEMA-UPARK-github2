#include <cassert>
#include <iostream>
#include <memory>
#include <vector>

#include "../Model/Admin.h"
#include "../Model/Beneficiario.h"
#include "../Model/Cajon.h"
#include "../Model/ControlAcceso.h"
#include "../Model/Docente.h"
#include "../Model/Estudiante.h"
#include "../Model/Incidencia.h"
#include "../Model/ModelHydrator.h"
#include "../Model/Operador.h"
#include "../Model/PeriodoAutorizacion.h"
#include "../Model/Registro.h"
#include "../Model/Vehiculo.h"

using namespace std;

namespace {

class VerificadorPrueba : public modelo::IVerificadorHash {
public:
    bool verificar(const string& plana, const string& hash) const override {
        return hash == ("hash:" + plana);
    }
};

}  // namespace

int main() {
    string error;

    // 1. Value Object PeriodoAutorizacion (encapsulamiento)
    modelo::PeriodoAutorizacion periodo;
    assert(!modelo::PeriodoAutorizacion::crear("2026-1", "2026-06-01", "2026-01-01", periodo, error));
    assert(modelo::PeriodoAutorizacion::crear("2026-1", "2026-01-01", "2026-12-31", periodo, error));
    assert(periodo.vigenteEn("2026-06-15"));
    assert(!periodo.vigenteEn("2027-01-01"));

    // 2. Polimorfismo en Beneficiario (Estudiante / Docente)
    vector<unique_ptr<modelo::Beneficiario>> beneficiarios;
    beneficiarios.push_back(make_unique<modelo::Estudiante>(
        "Ana", "Lopez", "ana@ipn.mx", "5512345678", periodo, 1, "Zona A", "2025630001"));
    beneficiarios.push_back(make_unique<modelo::Docente>(
        "Luis", "Perez", "luis@ipn.mx", "5587654321", periodo, 2, "Zona A", "EMP-100"));

    assert(beneficiarios[0]->tipoBeneficiario() == "Estudiante");
    assert(beneficiarios[0]->identificadorInstitucional() == "2025630001");
    assert(beneficiarios[1]->tipoBeneficiario() == "Docente");
    assert(beneficiarios[1]->identificadorInstitucional() == "EMP-100");
    assert(beneficiarios[0]->validar(error));
    assert(beneficiarios[1]->validar(error));

    // 3. Friend Beneficiario -> Vehiculo (limite de 3 + asignacion de propietario)
    modelo::ModelHydrator::hidratarPerfil(*beneficiarios[0], 10, modelo::EstadoCuenta::Activo, "2026-01-01");
    for (int i = 1; i <= 3; ++i) {
        modelo::Vehiculo v("abc12" + to_string(i), "Nissan", "Versa", "Gris", "Sedan");
        assert(beneficiarios[0]->asociarVehiculo(v, error));
        assert(v.getPlaca() == "ABC12" + to_string(i));
        assert(v.getIdPropietario() == 10);
    }
    modelo::Vehiculo cuarto("XYZ9999", "Ford", "Fiesta", "Azul", "Hatchback");
    assert(!beneficiarios[0]->asociarVehiculo(cuarto, error));

    // 4. Polimorfismo en CuentaPersonal (Admin / Operador) + IVerificadorHash
    unique_ptr<modelo::CuentaPersonal> admin = make_unique<modelo::Admin>(
        "admin1", "Carla", "Ruiz", "carla@ipn.mx", "5500000000", "Total");
    unique_ptr<modelo::CuentaPersonal> op = make_unique<modelo::Operador>(
        "op1", "Mario", "Diaz", "mario@ipn.mx", "5511111111", "Matutino");

    modelo::ModelHydrator::hidratarCuentaPersonal(*admin, "hash:secreto123");
    VerificadorPrueba verificador;
    assert(admin->verificarContrasena(verificador, "secreto123"));
    assert(!admin->verificarContrasena(verificador, "incorrecta"));

    assert(admin->puede(modelo::Accion::GestionarBeneficiarios));
    assert(!admin->puede(modelo::Accion::RegistrarEntrada));
    assert(op->puede(modelo::Accion::RegistrarEntrada));
    assert(!op->puede(modelo::Accion::GestionarBeneficiarios));

    // 5. Friend ControlAcceso -> Cajon y Registro
    modelo::Cajon cajon(1, "Zona A", "A", 1);
    modelo::ModelHydrator::hidratarCajon(cajon, 100, modelo::EstadoCajon::Libre);
    const modelo::Vehiculo* vehiculo = beneficiarios[0]->buscarVehiculoPorPlaca("abc121");
    assert(vehiculo != nullptr);

    modelo::Vehiculo vehiculoHidratado = *vehiculo;
    modelo::ModelHydrator::hidratarVehiculo(vehiculoHidratado, 50, 10);

    modelo::Registro reg;
    assert(modelo::ControlAcceso::registrarEntrada(
        *beneficiarios[0], vehiculoHidratado, cajon, 2, "2026-06-15", "2026-06-15 08:00:00", reg, error));
    assert(cajon.estaOcupado());
    assert(reg.estaAbierto());

    // No puede cerrar sin solicitud previa
    assert(!modelo::ControlAcceso::confirmarSalida(reg, cajon, "2026-06-15 10:00:00", error));
    assert(reg.solicitarSalida(error));
    assert(modelo::ControlAcceso::confirmarSalida(reg, cajon, "2026-06-15 10:00:00", error));
    assert(!reg.estaAbierto());
    assert(cajon.estaLibre());

    // 6. Incidencia
    modelo::Incidencia inc("Bloqueo", "Obstruye paso", 1, 2);
    assert(inc.validar(error));
    assert(inc.resolver(error));
    assert(!inc.resolver(error));
    assert(inc.reabrir(error));

    cout << "Todas las pruebas unitarias de Model pasaron correctamente." << endl;
    return 0;
}

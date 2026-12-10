#ifndef REGISTRO_REPOSITORY_H
#define REGISTRO_REPOSITORY_H

#include <string>
#include <vector>

#include "RepositoryBase.h"
#include "../DTO/HistorialDTO.h"
#include "../DTO/MovimientoDTO.h"
#include "../DTO/RegistroDTO.h"
#include "../Model/Registro.h"

using std::string;
using std::vector;

class RegistroRepository : public RepositoryBase {
public:
    // Constructor
    explicit RegistroRepository(ConexionBD& conexion);

    std::string nombreTabla() const override { return "Registros"; }

    // Metodos de dominio (Model)
    bool cargarAbiertoPorBeneficiario(int idBeneficiario, modelo::Registro& resultado);
    bool registrarEntrada(const modelo::Registro& registro, int& idGenerado);
    bool guardarSolicitudSalida(const modelo::Registro& registro);
    bool guardarSalida(const modelo::Registro& registro);

    // Registrar la entrada de un vehiculo y marcar su cajon como Ocupado.
    bool registrarEntrada(int idVehiculo, int idOperador, int& idRegistro);

    // El beneficiario avisa que se va a retirar (marca Solicitud_Salida)
    bool solicitarSalida(int idRegistro);

    // Confirmar la salida: registra la hora y libera el cajon
    bool registrarSalida(int idRegistro);

    // Vehiculos que estan dentro ahora (registros sin salida)
    vector<RegistroDTO> obtenerVehiculosDentro();

    // Historial de movimientos de un beneficiario (mas reciente primero)
    vector<RegistroDTO> obtenerHistorialPorBeneficiario(int idBeneficiario);

    // Historial por fecha y filtros opcionales de zona, operador y turno
    vector<HistorialDTO> obtenerHistorial(const string& fecha, const string& zona,
                                          const string& operador, const string& turno);
    bool obtenerOpcionesHistorial(vector<string>& zonas, vector<string>& operadores,
                                  vector<string>& turnos);

    // Eventos de entrada y salida, del mas reciente al mas antiguo
    vector<MovimientoDTO> obtenerUltimosMovimientos();

    // Entradas y salidas del dia actual
    bool obtenerConteosDeHoy(int& entradas, int& salidas);

    // Ultimos movimientos (entradas y salidas), el mas reciente primero
    vector<MovimientoDTO> obtenerUltimosMovimientos(int limite);

    // Cantidad de entradas y de salidas registradas hoy
    bool contarMovimientosHoy(int& entradas, int& salidas);
};

#endif

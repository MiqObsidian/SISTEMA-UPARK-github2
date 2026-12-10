#ifndef PRESENTER_BASE_H
#define PRESENTER_BASE_H

#include <QString>
#include <string>

class Aplicacion;
class BaseWindow;

// Abstraccion
// Herencia
class PresenterBase {
protected:
    Aplicacion& backend;
    BaseWindow* ventana = nullptr;
    bool conectado = false;

    static QString aTexto(const std::string& texto) {
        return QString::fromLocal8Bit(texto.c_str());
    }

    // Polimorfismo
    virtual void enlazarSenales() = 0;
    virtual void cargar() = 0;

public:
    PresenterBase(Aplicacion& backend, BaseWindow* ventana)
        : backend(backend), ventana(ventana) {}

    virtual ~PresenterBase() = default;

    void conectar() {
        if (conectado) {
            return;
        }
        enlazarSenales();
        cargar();
        conectado = true;
    }

    // Polimorfismo
    virtual void refrescar() { cargar(); }
    virtual std::string nombre() const = 0;
};

#endif

#pragma once

#include "PresenterBase.h"

class DashboardPage;

class DashboardPresenter : public PresenterBase {
private:
    DashboardPage* pagina = nullptr;

protected:
    void enlazarSenales() override;
    void cargar() override;

public:
    DashboardPresenter(Aplicacion& backend, BaseWindow* ventana, DashboardPage* pagina);
    std::string nombre() const override { return "DashboardPresenter"; }
};

// Envoltorio de compatibilidad
void conectarDashboard(Aplicacion& backend, DashboardPage* pagina);

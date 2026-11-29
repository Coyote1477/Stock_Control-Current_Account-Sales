#ifndef APPLICATION_H
#define APPLICATION_H
#include "HijaVentanaLogIn.h"
#include <wx/app.h>
#include "GestorVentas.h"
#include "GestorUsuarios.h"
#include "GestorStock.h"
#include "GestorMovimientoIT.h"
class Application : public wxApp {
	GestorStock* m_stock;
	GestorVentas* m_ventas;
	GestorUsuario*	m_usuarios;
	GestorMovimiento* m_movimientos;
public:
	virtual bool OnInit();
	GestorStock* GetStock() { return m_stock; }
};

#endif

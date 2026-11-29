#ifndef HIJAPRINCIPAL_H
#define HIJAPRINCIPAL_H
#include "wxfb_project.h"
#include "HijaVentanaLogIn.h"
#include "GestorStock.h"
#include "GestorUsuarios.h"
#include "GestorVentas.h"
#include "HijaPanelEmpleados.h"
#include "GestorMovimientoIT.h"

class HijaPrincipal : public VentanaPrincipal {
	
private:

protected:
	void BotonPerfil( wxCommandEvent& event )  override;
	GestorStock* m_stock;
	GestorVentas* m_ventas;
	GestorUsuario* m_usuarios;
	GestorMovimiento* m_movimientos;
	
	
public:
	HijaPrincipal(wxWindow* parent,
				  GestorStock* stock,
				  GestorVentas* ventas,
				  GestorUsuario* usuarios,
				  GestorMovimiento* mov);
};

#endif

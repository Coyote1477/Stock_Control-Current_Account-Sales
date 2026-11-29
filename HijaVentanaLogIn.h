#ifndef HIJAVENTANALOGIN_H
#define HIJAVENTANALOGIN_H
#include "wxfb_project.h"
#include "HijaPrincipal.h"
#include "GestorStock.h"
#include "GestorUsuarios.h"
#include "GestorVentas.h" 
#include <wx/msgdlg.h>
#include <wx/string.h>
#include <wx/event.h>
#include <wx/window.h>
#include "GestorMovimientoIT.h"

class HijaVentanaLogIn : public VentanaLogIn {
	
private:
	
protected:
	void BotonInicioSesion( wxCommandEvent& event )  override;
	void ClickBotonRegistro( wxCommandEvent& event )  override;
	GestorStock* m_stock;
	GestorVentas* m_ventas;
	GestorUsuario* m_usuarios;
	GestorMovimiento* m_movimientos;
public:
	HijaVentanaLogIn(wxWindow* parent,
		GestorStock* stock,
		GestorVentas* ventas,
		GestorUsuario* usuarios,
		GestorMovimiento* mov);
};

#endif


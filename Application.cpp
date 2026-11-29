#include <wx/image.h>
#include "Application.h"
#include "HijaVentanaLogIn.h"
#include "GestorStock.h"
#include "GestorVentas.h"
#include "GestorUsuarios.h"
#include "GestorMovimientoIT.h"
#include <wx/image.h>
#include <wx/msgdlg.h>

IMPLEMENT_APP(Application)
	
	bool Application::OnInit() {
	wxInitAllImageHandlers();
	
	// se declaran los punteros a los gestores 
	GestorStock* gestorStock = nullptr;
	GestorVentas* gestorVentas = nullptr;
	GestorUsuario* gestorUsuarios = nullptr;
	GestorMovimiento* gestorMovimientos = nullptr;
	
	try {
		gestorStock = new GestorStock("stock_v2.dat");
		
		gestorVentas = new GestorVentas(); 
		
		gestorUsuarios = new GestorUsuario("usuarios_v2.dat"); 
		gestorMovimientos = new GestorMovimiento("movimientos_v2.dat");
		
	} catch (const std::exception& e) {
		wxMessageBox(wxString::FromUTF8(e.what()), "Error al iniciar datos", wxOK | wxICON_ERROR);
		return false;
	}
	
	HijaVentanaLogIn *w = new HijaVentanaLogIn(NULL, gestorStock, gestorVentas, gestorUsuarios, gestorMovimientos);
	
	w->Show();
	
	SetTopWindow(w);
	
	return true;
}

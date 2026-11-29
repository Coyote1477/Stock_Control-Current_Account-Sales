#ifndef HIJAREGVDIALOG_H
#define HIJAREGVDIALOG_H

#include "wxfb_project.h" 
#include "GestorVentas.h"
#include "GestorStock.h"
#include "GestorUsuarios.h"
#include <wx/spinctrl.h> 
#include "GestorMovimientoIT.h"

class HijaRegVDialog : public RegVDialog {
private:
	GestorVentas* m_gestor;
	GestorStock* m_stock;
	GestorUsuario* m_usuarios;
	GestorMovimiento* m_mov;
	int m_idVentaActual;
	void ActualizarTotal(); 
	
public:
	HijaRegVDialog(wxWindow *parent, GestorVentas* gestor, GestorStock* stock, GestorUsuario* usuarios, GestorMovimiento* mov);
	
	void OnBtnAgregar(wxCommandEvent& event);
	void OnGridClick(wxGridEvent& event);
	
	void OnCambioAjuste(wxCommandEvent& event);       
	void OnCambioAjusteVal(wxSpinDoubleEvent& event); 
	
	void OnCambioMetodoPago(wxCommandEvent& event);
	
	void OnBotonGuardar(wxCommandEvent& event);
	void OnBotonCancelar(wxCommandEvent& event);
	
	bool ProcesarVenta(); 
};

#endif

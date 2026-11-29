#ifndef HIJAPANELVENTAS_H
#define HIJAPANELVENTAS_H
#include "DetalleVentaDialog.h"
#include "wxfb_project.h"
#include "GestorVentas.h"
#include "GestorStock.h"
#include "GestorUsuarios.h" 

class HijaPanelVentas : public PanelVentas {
private:
	GestorVentas* m_ventas;
	GestorStock* m_stock;       
	GestorUsuario* m_usuarios; 
	GestorMovimiento* m_mov;
	
protected:
	void RegVenta( wxCommandEvent& event ) override;
	void CancVenta( wxCommandEvent& event ) override;
	void VerBal( wxCommandEvent& event ) override;
	void OnFiltrar( wxCommandEvent& event ) override;
	void OnBuscar(wxCommandEvent& event);
	
public:
	HijaPanelVentas(wxWindow* parent, GestorVentas* ventas, GestorStock* stock, GestorUsuario* usuarios, GestorMovimiento* mov);
	void VerDetalleVenta(wxCommandEvent& event);
	void CargarGrilla();
};

#endif


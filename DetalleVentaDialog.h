#ifndef DETALLEVENTADIALOG_H
#define DETALLEVENTADIALOG_H

#include "wxfb_project.h" 
#include "GestorVentas.h"
#include "GestorStock.h"
#include "GestorUsuarios.h"

class DetalleVentaDialog : public DetalleVentaBase {
private:
	GestorVentas* m_ventas;
	GestorStock* m_stock;
	GestorUsuario* m_usuarios;
	int m_idVenta;
	
	void CargarDatos();
	
public:
	DetalleVentaDialog(wxWindow* parent, int idVenta, GestorVentas* ventas, GestorStock* stock, GestorUsuario* usuarios);
	
	void OnBotonCerrar(wxCommandEvent& event);
};

#endif

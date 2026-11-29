#ifndef HIJABUSCAR_H
#define HIJABUSCAR_H
#include "wxfb_project.h" 
#include "GestorStock.h"
#include "Producto.h"
#include "Item.h"
#include <vector>

class HijaBuscar : public BusqDialog {
private:
	GestorStock *m_stock;
	Producto m_productoElegido;
	
	int m_cantidadSeleccionada; 
	vector<int> m_indicesStock; 
	
	void CargarCombo();
	void ActualizarInfoProducto();
	
protected:
	void OnBusqCodigo(wxCommandEvent& event) override;
	void OnBtnBuscar(wxCommandEvent& event) override;
	void OnCambioProducto(wxCommandEvent& event) override;
	void OnAceptar(wxCommandEvent& event) override;
	
public:
	HijaBuscar(wxWindow *parent, GestorStock *stock);
	
	Producto GetProductoElegido() { return m_productoElegido; }
	int GetCantDisponible() { return m_cantidadSeleccionada; }
};

#endif

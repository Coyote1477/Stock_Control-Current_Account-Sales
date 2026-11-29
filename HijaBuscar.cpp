#include "HijaBuscar.h"
#include <wx/msgdlg.h>
#include <wx/string.h>

using namespace std;

// recibe el puntero al Gestor de Stock 
HijaBuscar::HijaBuscar(wxWindow *parent, GestorStock *stock) : BusqDialog(parent) {
	// validacion
	if (stock == nullptr) {
		wxMessageBox("ERROR FATAL: El puntero stock llegó NULO", "Error");
		return;
	}
	m_stock = stock;
	m_cantidadSeleccionada = 0;
	
	// llena la lista desplegable
	CargarCombo();
	
	if (m_choiceProducto->GetCount() > 0) {
		m_choiceProducto->SetSelection(0);
		ActualizarInfoProducto();
	}
}

// llena el menú desplegable
void HijaBuscar::CargarCombo() {
	m_choiceProducto->Clear();
	m_indicesStock.clear();
	
	int total = m_stock->CantItems();
	
	// recorre el vector extrayendo uno por uno
	for(int i = 0; i < total; i++) {
		Item item = m_stock->MostrarItem(i);
		Producto p = item.GetProd();
		
		string etiqueta = p.VerModelo() + " " + p.VerColor();
		if (p.VerTalle() != "0" && !p.VerTalle().empty()) {
			etiqueta += " (" + p.VerTalle() + ")";
		}
		
		m_choiceProducto->Append(etiqueta);
		
		m_indicesStock.push_back(i); 
	}
}

void HijaBuscar::OnBusqCodigo(wxCommandEvent& event) { OnBtnBuscar(event); }

// busca por codigo
void HijaBuscar::OnBtnBuscar(wxCommandEvent& event) {
	long codigoBuscado = 0;
	
	// validacion
	if (!m_txtCodigo->GetValue().ToLong(&codigoBuscado)) {
		wxMessageBox("Ingrese un código numérico válido.", "Error");
		return;
	}
	
	int idx = m_stock->BuscarPorCodigo((int)codigoBuscado);
	
	if (idx != -1) {
		for(size_t i = 0; i < m_indicesStock.size(); i++) {
			if (m_indicesStock[i] == idx) {
				m_choiceProducto->SetSelection(i);
				ActualizarInfoProducto();
				return;
			}
		}
	} else {
		wxMessageBox("Producto no encontrado.", "Atención");
	}
}

void HijaBuscar::OnCambioProducto(wxCommandEvent& event) {
	ActualizarInfoProducto();
}

// actualiza la interfaz
void HijaBuscar::ActualizarInfoProducto() {
	int seleccion = m_choiceProducto->GetSelection();
	if (seleccion == wxNOT_FOUND) return;
	
	int indiceReal = m_indicesStock[seleccion];
	Item item = m_stock->MostrarItem(indiceReal);
	Producto p = item.GetProd();
	
	if(m_lblPrecio) m_lblPrecio->SetLabel("Precio: $ " + wxString::Format("%.2f", p.VerPrecio()));
	
	int stockActual = item.VerCant();
	
	if(m_lblStock) {
		if (stockActual > 0) m_lblStock->SetLabel("Stock Disponible: " + to_string(stockActual));
		else m_lblStock->SetLabel("Stock Disponible: SIN STOCK");
	}
	
	// prevencion d errores
	if (stockActual > 0) {
		m_spinCantidad->SetRange(1, stockActual);
		m_spinCantidad->SetValue(1);
		m_spinCantidad->Enable(true);
		
		if (m_button26) m_button26->Enable(true);
	} else {
		m_spinCantidad->SetRange(0, 0);
		m_spinCantidad->SetValue(0);
		m_spinCantidad->Enable(false);
		
		if (m_button26) m_button26->Enable(false); 
	}
}

void HijaBuscar::OnAceptar(wxCommandEvent& event) {
	int seleccion = m_choiceProducto->GetSelection();
	if (seleccion == wxNOT_FOUND) return;
	
	int indiceReal = m_indicesStock[seleccion];
	Item item = m_stock->MostrarItem(indiceReal);
	
	m_productoElegido = item.GetProd();
	m_cantidadSeleccionada = m_spinCantidad->GetValue();
	
	EndModal(wxID_OK);
}

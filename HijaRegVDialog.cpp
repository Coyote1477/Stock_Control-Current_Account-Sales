#include "HijaRegVDialog.h"
#include "HijaBuscar.h"
#include "HijaCuentaCorriente.h"
#include <wx/msgdlg.h>
#include <wx/grid.h>
#include <wx/spinctrl.h>
#include <string>
#include <vector>
#include "GestorEntidades.h"
#include "GestorMovimientosCC.h"
#include <cmath>  
using namespace std;

HijaRegVDialog::HijaRegVDialog(wxWindow *parent, GestorVentas* gestor, GestorStock* stock, GestorUsuario* usuarios, GestorMovimiento* mov)
	: RegVDialog(parent)
{
	if (!gestor || !stock || !usuarios) {
		wxMessageBox("Error: Los gestores no se inicializaron correctamente.", "Error", wxICON_ERROR);
		return;
	}
	m_gestor = gestor; 
	m_stock = stock; 
	m_usuarios = usuarios;
	m_mov = mov;
	
	vector<Ventas> todas = m_gestor->listarVentas();
	if (todas.empty()) {
		m_idVentaActual = 1; 
	} else {
		m_idVentaActual = todas.back().GetIdVenta() + 1;
	}
	
	if (m_staticTextVenta) {
		m_staticTextVenta->SetLabel("Venta N° " + to_string(m_idVentaActual));
	}
	
	if(m_datePickerVenta) {
		m_datePickerVenta->SetValue(wxDateTime::Today());
	}
	
	if (m_grillaventas) {
		int cols = m_grillaventas->GetNumberCols();
		if (cols < 8) {
			m_grillaventas->AppendCols(8 - cols);
		}
		
		m_grillaventas->SetColLabelValue(0, "ID");
		m_grillaventas->SetColLabelValue(1, "Producto");
		m_grillaventas->SetColLabelValue(2, "Costo Unit."); 
		m_grillaventas->SetColLabelValue(3, "Cant.");
		m_grillaventas->SetColLabelValue(4, "Precio Unit."); 
		m_grillaventas->SetColLabelValue(5, "Eliminar"); 
		m_grillaventas->SetColLabelValue(6, "Color");    
		m_grillaventas->SetColLabelValue(7, "Talle");    
		
		m_grillaventas->SetColSize(6, 0);
		m_grillaventas->SetColSize(7, 0);
		
		m_grillaventas->EnableEditing(false); 
		// para eliminar un producto de la lista
		m_grillaventas->Bind(wxEVT_GRID_CELL_LEFT_CLICK, &HijaRegVDialog::OnGridClick, this);
	}
	
	if (m_btnAgregar) m_btnAgregar->Bind(wxEVT_BUTTON, &HijaRegVDialog::OnBtnAgregar, this);
	
	// metodo de pago
	if (m_choicePago && m_choicePago->GetCount() == 0) {
		m_choicePago->Append("Efectivo");
		m_choicePago->Append("Transferencia");
		m_choicePago->Append("Otros");  
		m_choicePago->SetSelection(0); 
		m_choicePago->Bind(wxEVT_CHOICE, &HijaRegVDialog::OnCambioMetodoPago, this);
	}
	
	if (m_txtOtroMetodo) {
		m_txtOtroMetodo->Enable(false); 
		m_txtOtroMetodo->Clear();
	}
	
	// descuento/aumento
	if (m_choiceAjuste && m_choiceAjuste->GetCount() == 0) {
		m_choiceAjuste->Append("Ninguno");
		m_choiceAjuste->Append("Descuento");
		m_choiceAjuste->Append("Aumento");
		m_choiceAjuste->SetSelection(0);
		m_choiceAjuste->Bind(wxEVT_CHOICE, &HijaRegVDialog::OnCambioAjuste, this);
	}
	
	if (m_spinAjusteVal) {
		m_spinAjusteVal->Bind(wxEVT_SPINCTRLDOUBLE, &HijaRegVDialog::OnCambioAjusteVal, this);
		m_spinAjusteVal->Enable(false);
	}
	
	ActualizarTotal();
}


void HijaRegVDialog::OnCambioMetodoPago(wxCommandEvent& event) {
	int seleccion = m_choicePago->GetSelection();
	if (seleccion == wxNOT_FOUND) return;
	
	wxString textoSeleccionado = m_choicePago->GetString(seleccion);
	
	if (textoSeleccionado == "Otros") {
		m_txtOtroMetodo->Enable(true);
		m_txtOtroMetodo->SetFocus(); 
	} else {
		m_txtOtroMetodo->Enable(false);
		m_txtOtroMetodo->Clear(); 
	}
}

void HijaRegVDialog::ActualizarTotal() {
	double subtotalRaw = 0.0;
	if (m_grillaventas) {
		for(int i = 0; i < m_grillaventas->GetNumberRows(); i++) {
			wxString valStr = m_grillaventas->GetCellValue(i, 4);
			double val = 0;
			if(valStr.ToDouble(&val)) {
				long cant = 0;
				m_grillaventas->GetCellValue(i, 3).ToLong(&cant);
				subtotalRaw += (val * cant);
			}
		}
	}
	
	if (m_lblSubtotalVal) m_lblSubtotalVal->SetLabel("$ " + wxString::Format("%.2f", subtotalRaw));
	
	double totalFinal = subtotalRaw;
	if (m_choiceAjuste && m_spinAjusteVal) {
		int tipoAjuste = m_choiceAjuste->GetSelection(); 
		double porcentaje = m_spinAjusteVal->GetValue();
		if (porcentaje > 0) {
			double montoAjuste = subtotalRaw * (porcentaje / 100.0);
			if (tipoAjuste == 1) totalFinal -= montoAjuste; 
			else if (tipoAjuste == 2) totalFinal += montoAjuste; 
		}
	}
	
	if (m_lblTotalFinalVal) m_lblTotalFinalVal->SetLabel("$ " + wxString::Format("%.2f", totalFinal));
}

void HijaRegVDialog::OnCambioAjuste(wxCommandEvent& event) { 
	if (!m_choiceAjuste || !m_spinAjusteVal) return;
	int seleccion = m_choiceAjuste->GetSelection();
	if (seleccion == 0) { 
		m_spinAjusteVal->SetValue(0);
		m_spinAjusteVal->Enable(false);
	} else { 
		m_spinAjusteVal->Enable(true);
		m_spinAjusteVal->SetFocus();
	}
	ActualizarTotal(); 
}

void HijaRegVDialog::OnCambioAjusteVal(wxSpinDoubleEvent& event) { ActualizarTotal(); }

void HijaRegVDialog::OnBtnAgregar(wxCommandEvent& event) {
	HijaBuscar ventana(this, m_stock); 
	if (ventana.ShowModal() == wxID_OK) {
		Producto p = ventana.GetProductoElegido();
		int cant = ventana.GetCantDisponible(); 
		for(int k = 0; k < cant; k++) {
			string aviso = m_stock->VentaItem(p.VerCodigo(), p.VerColor(), p.VerTalle());
			if(aviso!=""){
				wxMessageBox(aviso, "Advertencia de Stock", wxOK | wxICON_WARNING);
			}
		}
		if (m_grillaventas) {
			int fila = m_grillaventas->GetNumberRows();
			m_grillaventas->AppendRows(1);
			m_grillaventas->SetCellValue(fila, 0, to_string(p.VerCodigo()));
			
			string desc = string(p.VerModelo()) + " " + string(p.VerColor());
			if (p.VerTalle() != "0" && !p.VerTalle().empty()) {
				desc += " (" + p.VerTalle() + ")";
			}
			m_grillaventas->SetCellValue(fila, 1, desc);
			m_grillaventas->SetCellValue(fila, 2, wxString::Format("%.2f", p.VerCosto()));
			m_grillaventas->SetCellValue(fila, 3, to_string(cant));
			m_grillaventas->SetCellValue(fila, 4, wxString::Format("%.2f", p.VerPrecio()));
			// dinuja la X roja para eliminar
			m_grillaventas->SetCellValue(fila, 5, " X ");
			m_grillaventas->SetCellTextColour(fila, 5, *wxRED);
			m_grillaventas->SetCellAlignment(fila, 5, wxALIGN_CENTRE, wxALIGN_CENTRE);
			
			m_grillaventas->SetCellValue(fila, 6, p.VerColor());
			m_grillaventas->SetCellValue(fila, 7, p.VerTalle());
			
			m_grillaventas->AutoSizeColumns(); 
			m_grillaventas->SetColSize(6, 0); 
			m_grillaventas->SetColSize(7, 0);
			m_grillaventas->ForceRefresh();    
			this->Layout();  
			ActualizarTotal();
		}
	}
}

void HijaRegVDialog::OnGridClick(wxGridEvent& event) {
	if (event.GetCol() == 5 && event.GetRow() >= 0) { 
		long codigo = 0; m_grillaventas->GetCellValue(event.GetRow(), 0).ToLong(&codigo);
		long cant = 0; m_grillaventas->GetCellValue(event.GetRow(), 3).ToLong(&cant);
		
		string color = m_grillaventas->GetCellValue(event.GetRow(), 6).ToStdString();
		string talle = m_grillaventas->GetCellValue(event.GetRow(), 7).ToStdString();
		
		int idxStock = m_stock->BuscarItem((int)codigo, color, talle);
		
		if (idxStock != -1) {
			for(int k = 0; k < cant; k++) {
				m_stock->Cancelado((int)codigo, color, talle);
			}
		}
		
		m_grillaventas->DeleteRows(event.GetRow(), 1);
		m_grillaventas->ForceRefresh();
		ActualizarTotal();
	}
	event.Skip(); 
}

void HijaRegVDialog::OnBotonGuardar(wxCommandEvent& event) {
	if (m_grillaventas->GetNumberRows() == 0) {
		wxMessageBox("El carrito está vacío.", "Error");
		return;
	}
	
	wxString metodoPago = m_choicePago->GetStringSelection();
	string detalleParaGuardar = ""; 
	
	bool esCC = (metodoPago == "Cuenta Corriente" || metodoPago == "Cuenta corriente");
	
	string cc_nombre = "";
	int cc_cuit = 0;
	string cc_cond = "";
	int cc_fmax = 0;
	
	if (metodoPago == "Otros" || metodoPago == "Otro") {
		if (m_txtOtroMetodo->IsEmpty()) {
			wxMessageBox("Especifique el método de pago.", "Atención");
			m_txtOtroMetodo->SetFocus();
			return;
		}
		detalleParaGuardar = m_txtOtroMetodo->GetValue().ToStdString();
	}
	
	if (esCC) {
		HijaCuentaCorriente ventanaCC(this);
		if (ventanaCC.ShowModal() != wxID_OK) return;
		
		cc_nombre = ventanaCC.GetCliente().ToStdString();
		cc_cuit = ventanaCC.GetCuitInt();
		cc_cond = ventanaCC.GetCondicion().ToStdString();
		cc_fmax = ventanaCC.GetFechaVencNum();
		
		if (cc_nombre.empty() || cc_cuit <= 0) {
			wxMessageBox("Complete DNI correctamente.", "Faltan datos");
			return;
		}
		
		detalleParaGuardar = "Cliente: " + cc_nombre +
			" - DNI: " + to_string(cc_cuit) +
			" - Cond: " + cc_cond;
	}	
	
	if (wxMessageBox("¿Confirmar venta?", "Confirmar", wxYES_NO | wxICON_QUESTION) != wxYES) return;
	
	wxDateTime fechaWx = m_datePickerVenta->GetValue();
	long fechaNum = (fechaWx.GetYear() * 10000) + ((fechaWx.GetMonth() + 1) * 100) + fechaWx.GetDay();
	
	double factorAjuste = 1.0;
	float porcentajeParaGuardar = 0.0; 
	
	if (m_choiceAjuste && m_spinAjusteVal) {
		int tipo = m_choiceAjuste->GetSelection(); 
		double val = m_spinAjusteVal->GetValue();
		if (val > 0) {
			if (tipo == 1) {
				factorAjuste = 1.0 - (val / 100.0); 
				porcentajeParaGuardar = -val;
			}
			if (tipo == 2) {
				factorAjuste = 1.0 + (val / 100.0); 
				porcentajeParaGuardar = val; 
			}
		}
	}
	
	for (int i = 0; i < m_grillaventas->GetNumberRows(); i++) {
		long codigoProd = 0; m_grillaventas->GetCellValue(i, 0).ToLong(&codigoProd);		
		long cantidad = 0;   m_grillaventas->GetCellValue(i, 3).ToLong(&cantidad);
		double precioUnit = 0; m_grillaventas->GetCellValue(i, 4).ToDouble(&precioUnit);
		
		double costoUnit = 0; m_grillaventas->GetCellValue(i, 2).ToDouble(&costoUnit);
		
		wxString colorWx = m_grillaventas->GetCellValue(i, 6);
		wxString talleWx = m_grillaventas->GetCellValue(i, 7);
		string color = colorWx.ToStdString();
		string talle = talleWx.ToStdString();
		
		Ventas nuevaVenta;
		
		nuevaVenta.IdVenta(m_idVentaActual);
		nuevaVenta.IdEmpleado(m_usuarios->GetIdAct());
		nuevaVenta.CodigoProducto(codigoProd);
		nuevaVenta.ColorProducto(color);
		nuevaVenta.TalleProducto(talle);
		nuevaVenta.Cantidad(cantidad);            
		nuevaVenta.PrecioVenta((precioUnit * factorAjuste) * cantidad); 
		nuevaVenta.Costo(costoUnit); 
		nuevaVenta.Fecha(fechaNum); 
		nuevaVenta.Eliminado(false);             
		nuevaVenta.MetodoPago(m_choicePago->GetSelection()); 
		nuevaVenta.DetallePago(detalleParaGuardar);
		nuevaVenta.PorcentajeAjuste(porcentajeParaGuardar); 
		
		m_gestor->registrarVenta(nuevaVenta); 
		
		int idxStock = m_stock->BuscarItem(codigoProd, color, talle);
		if (idxStock != -1) {
			Item item = m_stock->MostrarItem(idxStock);
			Producto prod = item.GetProd();
			double precioFinalUnit = precioUnit * factorAjuste;
			Movimiento mov(
						   prod.VerCodigo(),
						   color,
						   talle,
						   "VENTA",
						   cantidad,
						   fechaNum,
						   precioFinalUnit,
						   costoUnit
						   );
			m_mov->AgregarMovimiento(mov);
		}
	}
	
	if (esCC) {
		try {
			double subtotalRaw = 0.0;
			for (int i = 0; i < m_grillaventas->GetNumberRows(); i++) {
				double precioUnit = 0;
				long cantidad = 0;
				
				m_grillaventas->GetCellValue(i, 4).ToDouble(&precioUnit);
				m_grillaventas->GetCellValue(i, 3).ToLong(&cantidad);
				
				subtotalRaw += precioUnit * (double)cantidad;
			}
			
			double totalFinal = subtotalRaw;
			if (m_choiceAjuste && m_spinAjusteVal) {
				int tipoAjuste = m_choiceAjuste->GetSelection(); 
				double porcentaje = m_spinAjusteVal->GetValue();
				if (porcentaje > 0) {
					double montoAjuste = subtotalRaw * (porcentaje / 100.0);
					if (tipoAjuste == 1) totalFinal -= montoAjuste;
					else if (tipoAjuste == 2) totalFinal += montoAjuste;
				}
			}
			
			int montoDebe = (int)llround(totalFinal);
			
			GestorEntidades gestorClientesCC("Clientes.dat");
			
			int idCliente = gestorClientesCC.buscarIdPorCuil(cc_cuit);
			
			if (idCliente == -1) {
				int nuevoId = gestorClientesCC.asignarNuevoId();
				
				gestorClientesCC.agregar(nuevoId, cc_cuit, cc_fmax, 0, cc_nombre);
				
				idCliente = nuevoId;
			} else {
				try {
					Entidad e = gestorClientesCC.obtener(idCliente);
					e.fmax = cc_fmax;
					memset(e.nombre, 0, sizeof(e.nombre));
					strncpy(e.nombre, cc_nombre.c_str(), sizeof(e.nombre) - 1);
					gestorClientesCC.actualizar(e);
				} catch(...) {
				}
			}
			
			GestorMovimientos movCC("MovClientes.dat");
			
			string detalleMov = "VENTA N° " + std::to_string(m_idVentaActual);
			
			movCC.agregar((int)fechaNum, idCliente, montoDebe, 0, detalleMov);
			
		} catch (exception &ex) {
			wxMessageBox("Error registrando Cuenta Corriente: " + wxString(ex.what()), "Error", wxICON_ERROR);
			return;
		}
	}
	wxMessageBox("¡Venta N° " + to_string(m_idVentaActual) + " registrada!", "Éxito");
	EndModal(wxID_OK);
	return;
}

void HijaRegVDialog::OnBotonCancelar(wxCommandEvent& event) {
	int filas = m_grillaventas->GetNumberRows();
	
	// si se armó un carrito y se cancela este bucle devuelve todo la stock
	for (int i = 0; i < filas; i++) {
		long codigo = 0; m_grillaventas->GetCellValue(i, 0).ToLong(&codigo);
		long cant = 0; m_grillaventas->GetCellValue(i, 3).ToLong(&cant);
		
		string color = m_grillaventas->GetCellValue(i, 6).ToStdString();
		string talle = m_grillaventas->GetCellValue(i, 7).ToStdString();
		
		int idxStock = m_stock->BuscarItem((int)codigo, color, talle);
		if (idxStock != -1) {
			for(int k = 0; k < cant; k++) {
				m_stock->Cancelado((int)codigo, color, talle);
			}
		}
	}
	EndModal(wxID_CANCEL);
}

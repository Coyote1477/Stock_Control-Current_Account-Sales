#include "HijaPanelVentas.h"
#include "HijaRegVDialog.h"
#include <wx/msgdlg.h>
#include <wx/string.h>
#include <string>
#include <cstring>
#include <algorithm>
#include <sstream>
#include <map>
#include <iomanip>
#include "Funciones.h"

using namespace std;

// funcion auxiliares
static string SafeString(char* str, int maxLen = 50) {
	if (!str) return "";
	char buffer[100]; 
	strncpy(buffer, str, maxLen); 
	buffer[maxLen] = '\0'; 
	return string(buffer);
}


static string ObtenerTextoPagoFinal(Ventas& v) {
	int p = v.MetodoPago();
	
	if (p == 8 || p == 9) {
		string detalle = SafeString(const_cast<char*>(v.DetallePago()));
		if (!detalle.empty()) {
			return detalle;
		}
	}
	
	switch(p) {
	case 0: return "Efectivo";       
	case 1: return "Transferencia";  
	case 2: return "Debito";
	case 3: return "Credito 1P";
	case 4: return "Credito 3P";
	case 5: return "Credito 6P";
	case 6: return "Credito 12P";
	case 7: return "Cheque"; 
	case 8: return "Cuenta Corriente";
	case 9: return "Otros";
	default: return "Otros";          
	}
}


string Trim(const string& str) {
	size_t first = str.find_first_not_of(' ');
	if (string::npos == first) return "";
	size_t last = str.find_last_not_of(' ');
	return str.substr(first, (last - first + 1));
}


HijaPanelVentas::HijaPanelVentas(wxWindow* parent, GestorVentas* ventas, GestorStock* stock, GestorUsuario* usuarios, GestorMovimiento* mov)
	: PanelVentas(parent)
{
	if (!ventas || !stock || !usuarios) return;
	m_ventas = ventas; m_stock = stock; 
	m_usuarios = usuarios; m_mov=mov;
	
	m_choiceVendedor->Clear();
	m_choiceVendedor->Append("Todos"); 
	
	vector<Usuario> listaU = m_usuarios->listarUsuarios();
	for(auto& u : listaU) {
		string nombre = SafeString(u.apellido) + " " + SafeString(u.nombre);
		m_choiceVendedor->Append(nombre);
	}
	m_choiceVendedor->SetSelection(0);
	
	wxDateTime hoy = wxDateTime::Today();
	wxDateTime inicioMes(1, hoy.GetMonth(), hoy.GetYear()); 
	
	if (m_datePickerDesde) m_datePickerDesde->SetValue(inicioMes); 
	if (m_datePickerHasta) m_datePickerHasta->SetValue(hoy);        
	
	m_grillaventas->EnableEditing(false); 
	
	if (m_button18) m_button18->Bind(wxEVT_BUTTON, &HijaPanelVentas::OnBuscar, this);
	if (m_btnFiltrar) {
		m_btnFiltrar->Disconnect(wxEVT_NULL, (wxObjectEventFunction)NULL, NULL, this);
		m_btnFiltrar->Bind(wxEVT_BUTTON, &HijaPanelVentas::OnFiltrar, this);
	}
	
	if (m_btnVerDetalle) {
		m_btnVerDetalle->Bind(wxEVT_BUTTON, &HijaPanelVentas::VerDetalleVenta, this);
	}
	
	CargarGrilla();
}

void HijaPanelVentas::CargarGrilla() {
	wxCommandEvent dummy;
	OnFiltrar(dummy);
}

void HijaPanelVentas::OnBuscar(wxCommandEvent& event) {
	if (m_grillaventas->GetNumberRows() > 0) m_grillaventas->DeleteRows(0, m_grillaventas->GetNumberRows());
	
	string txtBusq = "";
	if (m_searchCtrl) txtBusq = Trim(m_searchCtrl->GetValue().ToStdString());
	
	if (txtBusq.empty()) {
		CargarGrilla();
		return;
	}
	
	vector<Ventas> lista = m_ventas->listarVentas();
	
	// relaciona el ID de venta con el número de fila en la grilla visual
	map<int, int> mapaFilas;
	
	for(unsigned int i = 0; i < lista.size(); i++) {
		string idVentaStr = to_string(lista[i].GetIdVenta());
		
		if (idVentaStr == txtBusq) {
			int idActual = lista[i].GetIdVenta();
			
			double costoItem = 0;
			int idxP = m_stock->BuscarPorCodigo(lista[i].VerCodProducto());
			if(idxP != -1) {
				costoItem = m_stock->MostrarItem(idxP).GetProd().VerCosto() * lista[i].Cantidad();
			}
			double precioItem = lista[i].PrecioVenta();
			if (mapaFilas.find(idActual) != mapaFilas.end()) {
				int filaE = mapaFilas[idActual];
				wxString cS = m_grillaventas->GetCellValue(filaE, 4); cS.Replace("$", "");
				double cA = 0; cS.ToDouble(&cA);
				m_grillaventas->SetCellValue(filaE, 4, wxString::Format("$ %.2f", cA + costoItem));
				
				wxString pS = m_grillaventas->GetCellValue(filaE, 5); pS.Replace("$", "");
				double pA = 0; pS.ToDouble(&pA);
				m_grillaventas->SetCellValue(filaE, 5, wxString::Format("$ %.2f", pA + precioItem));
			} else {
				int fila = m_grillaventas->GetNumberRows();
				m_grillaventas->AppendRows(1);
				mapaFilas[idActual] = fila;
				
				m_grillaventas->SetCellValue(fila, 0, idVentaStr);
				Usuario u = m_usuarios->consultarDatos(lista[i].GetIdEmpleado());
				m_grillaventas->SetCellValue(fila, 1, SafeString(u.apellido) + " " + SafeString(u.nombre));
				
				long f = lista[i].Fecha(); int d = f%100; int m = (f/100)%100; int a = f/10000;
				if (m > 0) {
					wxDateTime fV(d, (wxDateTime::Month)(m-1), a);
					m_grillaventas->SetCellValue(fila, 2, fV.Format("%d/%m/%Y"));
				}
				m_grillaventas->SetCellValue(fila, 3, ObtenerTextoPagoFinal(lista[i])); 
				m_grillaventas->SetCellValue(fila, 4, wxString::Format("$ %.2f", costoItem));
				m_grillaventas->SetCellValue(fila, 5, wxString::Format("$ %.2f", precioItem));
			}
		}
	}
}

void HijaPanelVentas::OnFiltrar(wxCommandEvent& event) {
	if (m_grillaventas->GetNumberRows() > 0) m_grillaventas->DeleteRows(0, m_grillaventas->GetNumberRows());
	
	wxDateTime fDesde = m_datePickerDesde->GetValue(); 
	fDesde.ResetTime(); 
	
	wxDateTime fHasta = m_datePickerHasta->GetValue(); 
	fHasta.SetHour(23); fHasta.SetMinute(59); fHasta.SetSecond(59); 
	
	if (fDesde > fHasta) {
		wxMessageBox("La fecha 'Desde' no puede ser posterior a la fecha 'Hasta'.", "Error en Filtro", wxOK | wxICON_WARNING);
		return;
	}
	
	int idxVend = m_choiceVendedor->GetSelection();
	string vendElegido = Trim(m_choiceVendedor->GetStringSelection().ToStdString());
	
	vector<Ventas> lista = m_ventas->listarVentas();
	
	map<int, int> mapaFilas;
	
	for(unsigned int i = 0; i < lista.size(); i++) {
		long f = lista[i].Fecha();
		int d = f%100; int m = (f/100)%100; int a = f/10000;
		if (m < 1 || m > 12) continue; 
		
		wxDateTime fVenta(d, (wxDateTime::Month)(m - 1), a);
		if (fVenta < fDesde || fVenta > fHasta) continue;
		
		Usuario u = m_usuarios->consultarDatos(lista[i].GetIdEmpleado());
		string nombreCuenta = SafeString(u.apellido) + " " + SafeString(u.nombre);
		if (idxVend != 0 && Trim(nombreCuenta) != vendElegido) continue;
		
		int idActual = lista[i].GetIdVenta();
		
		double costoItem = 0;
		int idxP = m_stock->BuscarPorCodigo(lista[i].VerCodProducto());
		if(idxP != -1) {
			costoItem = m_stock->MostrarItem(idxP).GetProd().VerCosto() * lista[i].Cantidad();
		}
		double precioItem = lista[i].PrecioVenta();
		
		if (mapaFilas.find(idActual) != mapaFilas.end()) {
			int filaExistente = mapaFilas[idActual];
			
			wxString costoStr = m_grillaventas->GetCellValue(filaExistente, 4);
			costoStr.Replace("$", ""); costoStr.Replace(" ", "");
			double costoAcumulado = 0; costoStr.ToDouble(&costoAcumulado);
			m_grillaventas->SetCellValue(filaExistente, 4, wxString::Format("$ %.2f", costoAcumulado + costoItem));
			
			wxString precioStr = m_grillaventas->GetCellValue(filaExistente, 5);
			precioStr.Replace("$", ""); precioStr.Replace(" ", "");
			double precioAcumulado = 0; precioStr.ToDouble(&precioAcumulado);
			m_grillaventas->SetCellValue(filaExistente, 5, wxString::Format("$ %.2f", precioAcumulado + precioItem));
		} 
		else {
			int fila = m_grillaventas->GetNumberRows();
			m_grillaventas->AppendRows(1);
			mapaFilas[idActual] = fila;
			
			m_grillaventas->SetCellValue(fila, 0, to_string(idActual));
			m_grillaventas->SetCellValue(fila, 1, nombreCuenta);
			if (m > 0) {
				wxDateTime fV(d, (wxDateTime::Month)(m-1), a);
				m_grillaventas->SetCellValue(fila, 2, fV.Format("%d/%m/%Y"));
			}
			m_grillaventas->SetCellValue(fila, 3, ObtenerTextoPagoFinal(lista[i])); 
			m_grillaventas->SetCellValue(fila, 4, wxString::Format("$ %.2f", costoItem));
			m_grillaventas->SetCellValue(fila, 5, wxString::Format("$ %.2f", precioItem));
		}
	}
}

void HijaPanelVentas::RegVenta(wxCommandEvent& event) {
	HijaRegVDialog dialogo(this, m_ventas, m_stock, m_usuarios, m_mov);
	if (dialogo.ShowModal() == wxID_OK) CargarGrilla();
}

void HijaPanelVentas::CancVenta(wxCommandEvent& event) {
	int fila = m_grillaventas->GetGridCursorRow();
	if (fila == -1) { wxMessageBox("Seleccione una venta.", "Atención"); return; }
	
	string idStr = m_grillaventas->GetCellValue(fila, 0).ToStdString();
	if (idStr.empty()) return;
	
	if (wxMessageBox("¿Cancelar venta NRO " + idStr + "?", "Confirmar", wxYES_NO | wxICON_QUESTION) == wxYES) {
		if (m_ventas->cancelarVenta(stoi(idStr), *m_stock, *m_usuarios, *m_mov)) {
			wxMessageBox("Venta cancelada.");
			CargarGrilla(); 
		} else wxMessageBox("Error al cancelar.", "Error");
	}
}


void HijaPanelVentas::VerBal(wxCommandEvent& event) {
	int totalFilas = m_grillaventas->GetNumberRows();
	
	if (totalFilas == 0) { 
		wxMessageBox("No hay ventas en la lista actual para analizar.", "Lista Vacía"); 
		return; 
	}
	
	double ingresosTotales = 0;
	double costosTotales = 0;
	
	map<string, int> ventasPorVendedor;
	map<string, int> conteoPagos;
	
	for (int i = 0; i < totalFilas; i++) {
		
		string vendedor = m_grillaventas->GetCellValue(i, 1).ToStdString();
		ventasPorVendedor[vendedor]++;
		
		string pago = m_grillaventas->GetCellValue(i, 3).ToStdString();
		conteoPagos[pago]++;
		
		wxString costoStr = m_grillaventas->GetCellValue(i, 4); 
		wxString precioStr = m_grillaventas->GetCellValue(i, 5); 
		
		precioStr.Replace("$", ""); precioStr.Replace(" ", "");
		costoStr.Replace("$", "");  costoStr.Replace(" ", "");
		
		double pVal = 0, cVal = 0;
		precioStr.ToDouble(&pVal); 
		costoStr.ToDouble(&cVal);
		
		ingresosTotales += pVal; 
		costosTotales += cVal;
	}
	
	stringstream reporte;
	reporte << "RESUMEN DE LISTA ACTUAL" << endl << endl;
	
	reporte << "Total de Tickets: " << totalFilas << endl;
	reporte << "INGRESOS:      $ " << fixed << setprecision(2) << ingresosTotales << endl;
	reporte << "COSTOS:        $ " << costosTotales << endl;
	reporte << "GANANCIA NETA: $ " << (ingresosTotales - costosTotales) << endl;
	reporte << endl << endl;
	
	reporte << "VENTAS POR VENDEDOR:" << endl;
	for (map<string, int>::iterator it = ventasPorVendedor.begin(); it != ventasPorVendedor.end(); ++it) {
		reporte << " - " << it->first << ": " << it->second << " ventas" << endl;
	}
	
	reporte << endl << "MÉTODOS DE PAGO UTILIZADOS:" << endl;
	for (map<string, int>::iterator it = conteoPagos.begin(); it != conteoPagos.end(); ++it) {
		reporte << " - " << it->first << ": " << it->second << endl;
	}
	
	wxMessageBox(reporte.str(), "Balance de Pantalla", wxOK | wxICON_INFORMATION);
}

void HijaPanelVentas::VerDetalleVenta(wxCommandEvent& event) {
	int fila = m_grillaventas->GetGridCursorRow();
	
	if (fila == -1) {
		wxMessageBox("Por favor, seleccione una venta de la lista para ver su detalle.", "Atención", wxOK | wxICON_INFORMATION);
		return;
	}
	
	string idStr = m_grillaventas->GetCellValue(fila, 0).ToStdString();
	if (idStr.empty()) return;
	
	int idVentaElegida = stoi(idStr);
	
	DetalleVentaDialog dialogo(this, idVentaElegida, m_ventas, m_stock, m_usuarios);
	dialogo.ShowModal();
}

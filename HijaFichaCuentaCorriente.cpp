#include "HijaFichaCuentaCorriente.h"
#include <wx/grid.h>
#include "HijaAgregarPago.h"
#include "HijaModEntidad.h"
#include <wx/valnum.h>              
#include <wx/msgdlg.h>
#include "GestorMovimientosCC.h"
#include "CalculoCuentaCorriente.h"

HijaFichaCuentaCorriente::HijaFichaCuentaCorriente(wxWindow* parent)
	: FichaCuentaCorriente(parent)
{
	PrepararGrilla();
}

void HijaFichaCuentaCorriente::PrepararGrilla(){
	if(!m_grillaCC) return;
	
	if(m_grillaCC->GetNumberCols() == 0){
		m_grillaCC->CreateGrid(0, 5);
	}else{
		if(m_grillaCC->GetNumberCols() < 5){
			m_grillaCC->AppendCols(5 - m_grillaCC->GetNumberCols());
		}
	}
	
	m_grillaCC->SetColLabelValue(0, "Fecha");
	m_grillaCC->SetColLabelValue(1, "Detalle");
	m_grillaCC->SetColLabelValue(2, "Debe");
	m_grillaCC->SetColLabelValue(3, "Haber");
	m_grillaCC->SetColLabelValue(4, "Saldo");
	
	m_grillaCC->EnableEditing(false);
	
	m_grillaCC->SetSelectionMode(wxGrid::wxGridSelectRows);
}

void HijaFichaCuentaCorriente::LimpiarGrilla(){
	if(!m_grillaCC) return;
	int rows = m_grillaCC->GetNumberRows();
	if(rows > 0) m_grillaCC->DeleteRows(0, rows);
	m_grillaCC->ClearSelection();
}

// toma los datos de un cliente/proveedor y los plasma en la grilla
void HijaFichaCuentaCorriente::CargarCabecera(const Entidad& e){
	m_CPtext->SetLabel("Entidad: " + wxString::FromUTF8(e.nombre));
	m_cuilcuit->SetLabel("Cuil/Cuit: " + wxString::Format("%d", e.cuil));
	m_condPago->SetLabel("Condición de pago: " + wxString::FromUTF8(e.condPago) + " días");
	m_limCredito->SetLabel("Límite de crédito: $" + wxString::Format("%d", e.limCredito));
}

// recorre el historial y lo inserta en la tabla
void HijaFichaCuentaCorriente::CargarMovimientos(const std::vector<MovimientoCC>& lista){
	LimpiarGrilla();
	
	for(size_t i=0; i<lista.size(); i++){
		const MovimientoCC& m = lista[i];
		
		m_grillaCC->AppendRows(1);
		int row = m_grillaCC->GetNumberRows() - 1;
		wxString fechaStr;
		
		// arma la fecha
		if (m.fecha > 0) {
			int anio = m.fecha / 10000;
			int mes  = (m.fecha / 100) % 100;
			int dia  = m.fecha % 100;
			fechaStr = wxString::Format("%02d/%02d/%04d", dia, mes, anio);
		} else {
			fechaStr = "---";
		}
		
		m_grillaCC->SetCellValue(row, 0, fechaStr);
		m_grillaCC->SetCellValue(row, 1, wxString::FromUTF8(m.detalle)); 
		m_grillaCC->SetCellValue(row, 2, wxString::Format("%d", m.debe));
		m_grillaCC->SetCellValue(row, 3, wxString::Format("%d", m.haber));
		m_grillaCC->SetCellValue(row, 4, wxString::Format("%d", m.saldo));
	}
	
	m_grillaCC->AutoSizeColumns();
}

// le dice a la ventana si es cliente o proveedor
void HijaFichaCuentaCorriente::SetContext(int entidadId, bool esCliente){
	m_entidadId = entidadId;
	m_esCliente = esCliente;
}

void HijaFichaCuentaCorriente::RefrescarDesdeArchivo()
{
	string archMovs = m_esCliente ? "MovClientes.dat" : "MovProveedores.dat";
	GestorMovimientos gm(archMovs);
	CalculoCuentaCorriente calc(gm);
	
	vector<MovimientoCC> lista = calc.obtenerListaConSaldos(m_entidadId);
	CargarMovimientos(lista);  
}

void HijaFichaCuentaCorriente::OnAgregarPago(wxCommandEvent& event)
{
	if(m_entidadId < 0){
		wxMessageBox("Entidad invalida.", "Error", wxICON_ERROR);
		return;
	}
	
	HijaAgregarPago dlg(this);
	dlg.SetContext(m_entidadId, m_esCliente);   
	
	if(dlg.ShowModal() == wxID_OK){
		RefrescarDesdeArchivo();
	}
}

void HijaFichaCuentaCorriente::OnModificar(wxCommandEvent& event)
{
	try {
		if (m_entidadId < 0) {
			wxMessageBox("Entidad invalida.", "Error", wxICON_ERROR);
			return;
		}
		
		string archEnt = m_esCliente ? "Clientes.dat" : "Proveedores.dat";
		
		GestorEntidades ge(archEnt);
		Entidad e = ge.obtener(m_entidadId);
		
		// se inserta la entidad
		HijaModEntidad dlg(this, e);
		
		if (dlg.ShowModal() == wxID_OK) {
			
			Entidad modificada = dlg.GetEntidadModificada();
			ge.actualizar(modificada);
			
			CargarCabecera(modificada);
			
			wxMessageBox("Entidad actualizada correctamente.", "OK", wxICON_INFORMATION);
		}
	}
	catch (const std::exception& ex) {
		wxMessageBox(ex.what(), "Error", wxICON_ERROR);
	}
}

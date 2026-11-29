#include <wx/grid.h>
#include <wx/msgdlg.h>
#include "wxfb_project.h"
#include "HijaPanelCuentaCorriente.h"
#include "CalculoCuentaCorriente.h"
#include "GestorMovimientosCC.h"
#include "HijaFichaCuentaCorriente.h"
#include "Funciones.h"   
#include <algorithm>
#include <ctime>

static const std::string ARCH_MOV_CLIENTES    = "MovClientes.dat";
static const std::string ARCH_MOV_PROVEEDORES = "MovProveedores.dat";
static const std::string ARCH_CLIENTES        = "Clientes.dat";
static const std::string ARCH_PROVEEDORES     = "Proveedores.dat";

HijaPanelCuentaCorriente::HijaPanelCuentaCorriente(wxWindow* parent)
	: PanelCuentaCorriente(parent)
{
	PrepararGrilla();
	
	if (m_comboBox2->GetCount() == 0) {
		m_comboBox2->Append("Nombre");
		m_comboBox2->Append("Saldo");
		m_comboBox2->Append("Fecha Maxima");
		m_comboBox2->SetSelection(0);
	}
}

HijaPanelCuentaCorriente::~HijaPanelCuentaCorriente(){}


void HijaPanelCuentaCorriente::PrepararGrilla() {
	if (!m_grillaCC) return;
	
	if (m_grillaCC->GetNumberCols() == 0) {
		m_grillaCC->CreateGrid(0, 5);
	} else if (m_grillaCC->GetNumberCols() < 5) {
		m_grillaCC->AppendCols(5 - m_grillaCC->GetNumberCols());
	}
	
	m_grillaCC->SetColLabelValue(0, "DNI");
	m_grillaCC->SetColLabelValue(1, "Nombre");
	m_grillaCC->SetColLabelValue(2, "Saldo");
	m_grillaCC->SetColLabelValue(3, "Fecha Maxima");
	m_grillaCC->SetColLabelValue(4, "Id");
	
	m_grillaCC->SetColSize(4, 0);
	
	m_grillaCC->EnableEditing(false);
	m_grillaCC->SetSelectionMode(wxGrid::wxGridSelectRows);
}

void HijaPanelCuentaCorriente::LimpiarGrilla() {
	if (!m_grillaCC) return;
	int rows = m_grillaCC->GetNumberRows();
	if (rows > 0) m_grillaCC->DeleteRows(0, rows);
	m_grillaCC->ClearSelection();
}

// lee datos de los archivos y carga todos los clientes/proveedores en un vector
void HijaPanelCuentaCorriente::CargarEntidadesEnGrilla(const std::string& archivoEntidades, ModoGrilla modo) {
	try {
		m_listaCompleta.clear();
		
		GestorEntidades ge(archivoEntidades);
		vector<Entidad> lista = ge.obtenerTodos();
		
		// operador ternario para decidir si leer los movimientos de clientes o proveedores
		const std::string& archivoMovs = (modo == ModoGrilla::Clientes)
			? ARCH_MOV_CLIENTES : ARCH_MOV_PROVEEDORES;
		
		GestorMovimientos gm(archivoMovs);
		CalculoCuentaCorriente calc(gm);
		
		m_modoActual = modo;
		
		// recorre cada entidad y cruza los datos con su historial de movimientos para calcular el saldo
		for (const Entidad& e : lista) {
			int saldoFinal = 0;
			vector<MovimientoCC> movs = calc.obtenerListaConSaldos(e.id);
			if (!movs.empty()) saldoFinal = movs.back().saldo; 
			
			FilaGrilla fila;
			fila.cuil   = e.cuil;
			fila.nombre = std::string(e.nombre);
			fila.saldo  = saldoFinal;
			fila.fmax   = e.fmax;
			fila.id     = e.id;
			m_listaCompleta.push_back(fila);
		}
		
		MostrarGrilla();
	}
	catch (const exception& ex) {
		wxMessageBox(ex.what(), "Error al cargar entidades", wxICON_ERROR);
		m_modoActual = ModoGrilla::Ninguno;
	}
}


// muestra la tabla aplicando filtros odenamiento
void HijaPanelCuentaCorriente::MostrarGrilla() {
	LimpiarGrilla();
	if (m_listaCompleta.empty()) return;
	
	// conversion a miniscula
	string filtro = AMin(string(m_textCtrl33->GetValue().ToUTF8()));
	
	vector<FilaGrilla> filtradas;
	for (const FilaGrilla& f : m_listaCompleta) {
		if (filtro.empty() || AMin(f.nombre).find(filtro) != std::string::npos) {
			filtradas.push_back(f);
		}
	}
	
	// ordenamiento
	int criterio = m_comboBox2->GetSelection();
	
	switch (criterio) {
	case 0: // ordena por nombre
		sort(filtradas.begin(), filtradas.end(), [](const FilaGrilla& a, const FilaGrilla& b){
			return AMin(a.nombre) < AMin(b.nombre);
		});
		break;
	case 1: // ordena por el que debe menos plata al que debe mas
		sort(filtradas.begin(), filtradas.end(), [](const FilaGrilla& a, const FilaGrilla& b){
			return a.saldo < b.saldo;
		});
		break;
	case 2: // ordena por fecha de vencimiento
		sort(filtradas.begin(), filtradas.end(), [](const FilaGrilla& a, const FilaGrilla& b){
			return a.fmax < b.fmax;
		});
		break;
	default:
		break;
	}
	
	// entrega el vector ya filtrado y ordenado en la grilla visual
	for (const FilaGrilla& f : filtradas) {
		m_grillaCC->AppendRows(1);
		int row = m_grillaCC->GetNumberRows() - 1;
		
		
		wxString fechaStr;
		if (f.fmax > 0) {
			int anio = f.fmax / 10000;
			int mes  = (f.fmax / 100) % 100;
			int dia  = f.fmax % 100;
			fechaStr = wxString::Format("%02d/%02d/%04d", dia, mes, anio);
		} else {
			fechaStr = "00/00/0000";
		}
		
		m_grillaCC->SetCellValue(row, 0, wxString::Format("%d", f.cuil));
		m_grillaCC->SetCellValue(row, 1, wxString::FromUTF8(f.nombre.c_str()));
		m_grillaCC->SetCellValue(row, 2, wxString::Format("%d", f.saldo));
		m_grillaCC->SetCellValue(row, 3, fechaStr);
		m_grillaCC->SetCellValue(row, 4, wxString::Format("%d", f.id)); 
	}
	
	m_grillaCC->AutoSizeColumns();
}

void HijaPanelCuentaCorriente::OnBtnClientes(wxCommandEvent& event) {
	m_textCtrl33->Clear();
	CargarEntidadesEnGrilla(ARCH_CLIENTES, ModoGrilla::Clientes);
}

void HijaPanelCuentaCorriente::OnBtnProveedores(wxCommandEvent& event) {
	m_textCtrl33->Clear();
	CargarEntidadesEnGrilla(ARCH_PROVEEDORES, ModoGrilla::Proveedores);
}

void HijaPanelCuentaCorriente::OnBuscar(wxCommandEvent& event) {
	MostrarGrilla();
}

void HijaPanelCuentaCorriente::OnOrdenar(wxCommandEvent& event) {
	MostrarGrilla();
}

void HijaPanelCuentaCorriente::OnVerFichaCC(wxCommandEvent& event)
{
	try {
		if (m_modoActual == ModoGrilla::Ninguno) {
			wxMessageBox("Primero carg\xe1 Clientes o Proveedores.", "Atenci\xf3n", wxICON_INFORMATION);
			return;
		}
		
		int row = -1;
		wxArrayInt sel = m_grillaCC->GetSelectedRows();
		if (sel.Count() > 0) row = sel[0];
		else row = m_grillaCC->GetGridCursorRow();
		
		if (row < 0 || row >= m_grillaCC->GetNumberRows()) {
			wxMessageBox("Selecion\xe1 una fila.", "Atenci\xf3n", wxICON_INFORMATION);
			return;
		}
		
		int entidadId = wxAtoi(m_grillaCC->GetCellValue(row, 4));
		
		const string& archMovs = (m_modoActual == ModoGrilla::Clientes)
			? ARCH_MOV_CLIENTES : ARCH_MOV_PROVEEDORES;
		
		GestorMovimientos gm(archMovs);
		CalculoCuentaCorriente calc(gm);
		std::vector<MovimientoCC> lista = calc.obtenerListaConSaldos(entidadId);
		
		const std::string& archEnt = (m_modoActual == ModoGrilla::Clientes)
			? ARCH_CLIENTES : ARCH_PROVEEDORES;
		GestorEntidades ge(archEnt);
		Entidad e = ge.obtener(entidadId);
		
		if (e.fmax > 0) {
			time_t tiempo = time(NULL);
			tm* now = localtime(&tiempo);
			int hoy = (now->tm_year + 1900) * 10000
				+ (now->tm_mon + 1) * 100
				+ now->tm_mday;
			
			if (hoy > e.fmax) {
				int anio = e.fmax / 10000;
				int mes  = (e.fmax / 100) % 100;
				int dia  = e.fmax % 100;
				wxString fechaVenc = wxString::Format("%02d/%02d/%04d", dia, mes, anio);
				wxString nombreEnt = wxString::FromUTF8(e.nombre);
				wxMessageBox(
							 "La cuenta corriente de " + nombreEnt +
							 " venci? el " + fechaVenc +
							 ".\nRevisar condici?n de pago.",
							 "Cuenta Corriente Vencida",
							 wxOK | wxICON_WARNING
							 );
			}
		}
		
		if (e.limCredito > 0 && !lista.empty()) {
			int saldoActual = lista.back().saldo;
			if (saldoActual > e.limCredito) {
				wxString nombreEnt = wxString::FromUTF8(e.nombre);
				wxMessageBox(
							 "El saldo de " + nombreEnt +
							 " ($" + wxString::Format("%d", saldoActual) + ")\n"
							 "supera el l\xedmite de cr\xe9dito de $" +
							 wxString::Format("%d", e.limCredito) + ".",
							 "L\xedmite de Cr\xe9dito Superado",
							 wxOK | wxICON_WARNING
							 );
			}
		}
		
		HijaFichaCuentaCorriente dlg(this);
		dlg.SetContext(entidadId, m_modoActual == ModoGrilla::Clientes);
		dlg.CargarCabecera(e);
		dlg.CargarMovimientos(lista);
		dlg.ShowModal();
		
		CargarEntidadesEnGrilla(archEnt, m_modoActual);
	}
	catch (const std::exception& ex) {
		wxMessageBox(ex.what(), "Error", wxICON_ERROR);
	}
}

void HijaPanelCuentaCorriente::OnEliminar(wxCommandEvent& event)
{
	try {
		if (m_modoActual == ModoGrilla::Ninguno) {
			wxMessageBox("Primero carga e1 Clientes o Proveedores.", "Atenci\xf3n", wxICON_INFORMATION);
			return;
		}
		
		int row = -1;
		wxArrayInt sel = m_grillaCC->GetSelectedRows();
		if (sel.Count() > 0) row = sel[0];
		else row = m_grillaCC->GetGridCursorRow();
		
		if (row < 0 || row >= m_grillaCC->GetNumberRows()) {
			wxMessageBox("Selecione una fila para eliminar.", "Atencion", wxICON_INFORMATION);
			return;
		}
		
		int id = wxAtoi(m_grillaCC->GetCellValue(row, 4));
		
		int r = wxMessageBox("Seguro que quieres eliminar la entidad seleccionada?",
							 "Confirmar eliminacion", wxYES_NO | wxICON_QUESTION);
		if (r != wxYES) return;
		
		const string& archEnt = (m_modoActual == ModoGrilla::Clientes)
			? ARCH_CLIENTES : ARCH_PROVEEDORES;
		
		GestorEntidades ge(archEnt);
		if (!ge.eliminar(id)) {
			wxMessageBox("No se pudo eliminar (no encontrada).", "Error", wxICON_ERROR);
			return;
		}
		
		CargarEntidadesEnGrilla(archEnt, m_modoActual);
		wxMessageBox("Eliminado correctamente.", "OK", wxICON_INFORMATION);
	}
	catch (const std::exception& ex) {
		wxMessageBox(ex.what(), "Error", wxICON_ERROR);
	}
}

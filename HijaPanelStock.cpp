#include "HijaPanelStock.h"
#include "wxfb_project.h"
#include "HijaAgorMdDialog.h"
#include <wx/msgdlg.h>
#include <wx/event.h>
#include "HijaVerPrDialog.h"

HijaPanelStock::HijaPanelStock(wxWindow* parent, GestorStock* stock, GestorMovimiento* mov)
	: PanelStock(parent),
	m_stock(stock),
	m_movimientos(mov)
{
	m_grillaprod->EnableEditing(false);
	
	CargarGrilla(m_stock->GetAllItems());
	
	this->Bind(wxEVT_SHOW, [this](wxShowEvent& event) {
		
		if (event.IsShown()) { 
			CargarGrilla(m_stock->GetAllItems());
		}
		event.Skip();
	});
}

// abre la ventana para dar de alta un producto
void HijaPanelStock::AgregarItem( wxCommandEvent& event )  {
	HijaAgorMdDialog win(this, m_stock, m_movimientos, ModoDialogo::AGREGAR);
	
	if(win.ShowModal()==1) 
		CargarGrilla(m_stock->GetAllItems());
}

void HijaPanelStock::VerItem( wxCommandEvent& event )  {
	int fila=m_grillaprod->GetGridCursorRow();
	if(fila<0) {
		wxMessageBox("Seleccione un producto.", "Error", wxOK | wxICON_ERROR);
		return;
	}
	
	wxString codigoStr = m_grillaprod->GetCellValue(fila, 1);
	int codigo = stoi(codigoStr.ToStdString());

	HijaVerPrDialog dlg(this, this, m_stock, m_movimientos, codigo);
	dlg.ShowModal();
}

void HijaPanelStock::CargarGrilla(vector<Item> v) {
	m_grillaprod->ClearGrid();
	if(m_grillaprod->GetNumberRows()!=0) {
		m_grillaprod->DeleteRows(0,m_grillaprod->GetNumberRows());
	}
	
	vector<int> codigosMostrados;
	
	for(int i=0;i<v.size();++i) {
		Producto p=v[i].GetProd();
		int codigoActual=p.VerCodigo();
		bool yaMostrado = false;
		
		for (int j = 0; j < codigosMostrados.size(); ++j) {
			if (codigosMostrados[j] == codigoActual) {
				yaMostrado = true;
				break;
			}
		}
		if (yaMostrado) continue;
		
		string primerColor = p.VerColor();
		string primerTalle = p.VerTalle();
		
		bool variosColores = false;
		bool variosTalles = false;
		
		int stockTotal = 0;
		
		for (int k = 0; k < v.size(); ++k) {
			
			if (v[k].GetProd().VerCodigo() == codigoActual) {
				
				stockTotal += v[k].VerCant();
				
				if (v[k].GetProd().VerColor() != primerColor)
					variosColores = true;
				
				if (v[k].GetProd().VerTalle() != primerTalle)
					variosTalles = true;
			}
		}
		
		string colorMostrar = variosColores ? "Varios" : primerColor;
		string talleMostrar = variosTalles ? "Varios" : primerTalle;
		
		int fila = m_grillaprod->GetNumberRows();
		m_grillaprod->AppendRows(); 
		
		m_grillaprod->SetCellValue(fila,0,v[i].VerProveedor()); 
		m_grillaprod->SetCellValue(fila,1,to_string(p.VerCodigo())); 
		m_grillaprod->SetCellValue(fila,2,p.VerTipo()); 
		m_grillaprod->SetCellValue(fila,3,p.VerModelo()); 
		m_grillaprod->SetCellValue(fila,4,colorMostrar); 
		m_grillaprod->SetCellValue(fila,5,wxString::Format("$ %.2f", p.VerPrecio())); 
		m_grillaprod->SetCellValue(fila,6,wxString::Format("$ %.2f", p.VerCosto())); 
		m_grillaprod->SetCellValue(fila,7, talleMostrar); 
		m_grillaprod->SetCellValue(fila,8, to_string(stockTotal));
		m_grillaprod->SetCellValue(fila, 9, to_string(v[i].VerStockMin()));
		m_grillaprod->SetCellValue(fila, 10, to_string(v[i].VerStockMax()));
		
		// anota este código en la lista de "=ya mostrados para no repetirlo en el bucle=
		codigosMostrados.push_back(codigoActual);
	}
}

// barra de búsqueda rápida
void HijaPanelStock::ClickBuscar( wxCommandEvent& event )  {
	wxString texto_a_min= m_textostock->GetValue().Lower();
	string texto=texto_a_min.ToStdString();
	
	if (texto.empty()) {
		CargarGrilla(m_stock->GetAllItems());
		return;
	}
	vector<Item> encontrados= m_stock->Buscar(texto);
	CargarGrilla(encontrados);	
}

void HijaPanelStock::OrdenarPor( wxCommandEvent& event )  {
	int seleccion = m_botonordenar->GetSelection();
	if (seleccion == wxNOT_FOUND)
		return;
	
	GestorStock::CriterioOrden criterio = static_cast<GestorStock::CriterioOrden>(seleccion);
	
	m_stock->OrdenarPor(criterio);
	
	CargarGrilla(m_stock->GetAllItems());
}

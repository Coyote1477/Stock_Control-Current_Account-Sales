#include "HijaVerPrDialog.h"
#include "HijaAgorMdDialog.h"
#include "string_conv.h"


HijaVerPrDialog::HijaVerPrDialog(wxWindow *parent, HijaPanelStock* panel, GestorStock* stock, GestorMovimiento* movimientos, long codigo)
	: VerPrDialog(parent),m_panelStock(panel),m_stock(stock), m_movimientos(movimientos), m_codItem(codigo) {
	
	Item item=ObtItem();
	Producto p=item.GetProd();
	wxString titulo = p.VerTipo() + " " + p.VerModelo();
	SetTitle(titulo);
	
	ActualizarVista();
	CargarOpciones();
	ActualizarCantidad();
	CargarMovimientos();
}

void HijaVerPrDialog::ActualizarVista() {
	Item item=ObtItem();
	Producto p=item.GetProd();
	m_staticcod->SetLabel("Codigo: " + to_string(p.VerCodigo()));
	m_statictipo->SetLabel("Tipo: " + p.VerTipo());
	m_staticmod->SetLabel("Modelo: " + p.VerModelo());
	m_staticprecio->SetLabel("Precio: $" + wxString::Format("%.2f",p.VerPrecio()));
	m_staticcosto->SetLabel("Costo: $" + wxString::Format("%.2f", p.VerCosto()));
	m_staticpro->SetLabel("Proveedor: " + item.VerProveedor());
	m_staticstockmin->SetLabel("Stock Min:" + to_string(item.VerStockMin())+ " unidades");
	m_staticstockmax->SetLabel("Stock Max:" + to_string(item.VerStockMax())+ " unidades");
}

void HijaVerPrDialog::FiltrarColor( wxCommandEvent& event )  {
	m_choiceTalle->Enable();
	m_choiceTalle->Clear();
	Item baseIt= ObtItem();
	Producto base = baseIt.GetProd();
	
	vector<Item> todos = m_stock->GetAllItems();
	
	string colorSel = wx_to_std(m_choiceColor->GetStringSelection());
	vector<string> talles;
	
	for (auto &it : todos) {
		Producto p = it.GetProd();
		
		if (p.VerTipo() == base.VerTipo() &&
			p.VerModelo() == base.VerModelo()) {
			
			if (colorSel == "Todos" || p.VerColor() == colorSel) {
				
				bool existe = false;
				for (auto &t : talles)
					if (t == p.VerTalle())
						existe = true;
				if (!existe)
					talles.push_back(p.VerTalle());
			}
		}
	}
	if (talles.size() > 1)
		m_choiceTalle->Append("Todos");
	
	for (auto &t : talles)
		m_choiceTalle->Append(t);
	
	if (talles.size() > 1)
		m_choiceTalle->SetSelection(0);
	else {
		m_choiceTalle->SetSelection(0);
		m_choiceTalle->Disable(); 
	}
	
	ActualizarCantidad();
	CargarMovimientos();
}

void HijaVerPrDialog::FiltrarTalle( wxCommandEvent& event )  {
	m_choiceColor->Enable();
	m_choiceColor->Clear();
	
	Item baseIt = ObtItem();
	Producto base = baseIt.GetProd();
	vector<Item> todos = m_stock->GetAllItems();
	
	string talleSel = wx_to_std(m_choiceTalle->GetStringSelection());
	
	vector<string> colores;
	
	for (auto &it : todos) {
		Producto p = it.GetProd();
		if (p.VerTipo() == base.VerTipo() && p.VerModelo() == base.VerModelo()) {
			if (talleSel == "Todos" || p.VerTalle() == talleSel) {
				bool existe = false;
				for (auto &c : colores)
					if (c == p.VerColor()) existe = true;
				if (!existe) colores.push_back(p.VerColor());
			}
		}
	}
	
	if (colores.size() > 1) m_choiceColor->Append("Todos");
	
	for (auto &c : colores) m_choiceColor->Append(c);
	
	if (colores.size() > 1) m_choiceColor->SetSelection(0);
	else {
		m_choiceColor->SetSelection(0);
		m_choiceColor->Disable();
	}
	
	ActualizarCantidad();
	CargarMovimientos();
}

void HijaVerPrDialog::ModItem( wxCommandEvent& event )  {
	vector<Item> todos = m_stock->GetAllItems();
	int cantidadVariantes = 0;
	for (auto &it : todos) {
		Producto p = it.GetProd();
		if (it.GetProd().VerCodigo()==m_codItem) cantidadVariantes++;
	}
	
	string colorSel = wx_to_std(m_choiceColor->GetStringSelection());
	string talleSel = wx_to_std(m_choiceTalle->GetStringSelection());
	
	Item it;
	ModoDialogo modo;
	
	if (cantidadVariantes == 1){
		it = ObtItem();
		modo = ModoDialogo::MODIFICAR_TODO; 
	} else {
		if (colorSel == "Todos" || talleSel == "Todos") {
			it = ObtItem();  
			modo=ModoDialogo::MODIFICAR_GENERAL; 
		} else {
			it = ObtItemSeleccionado();
			modo = ModoDialogo::MODIFICAR_VARIANTE; 
		}
	}
	
	HijaAgorMdDialog win(this, m_stock, m_movimientos, modo, it);
	if(win.ShowModal()==1) {
		m_panelStock->CargarGrilla(m_stock->GetAllItems());
		Item actualizado= win.GetNuevoItem();
		m_codItem=actualizado.GetProd().VerCodigo();
		it=actualizado;
		ActualizarVista();
		CargarOpciones();
		CargarMovimientos();
	}
}

Item HijaVerPrDialog::ObtItem() {
	int pos= m_stock->BuscarPorCodigo(m_codItem);
	Item item;
	if(pos>=0){
		item=m_stock->MostrarItem(pos);
	}		
	return item;
}

Item HijaVerPrDialog::ObtItemSeleccionado() {
	vector<Item> todos = m_stock->GetAllItems();
	
	string colorSel = wx_to_std(m_choiceColor->GetStringSelection());
	string talleSel = wx_to_std(m_choiceTalle->GetStringSelection());
	
	for (auto &it : todos) {
		Producto p = it.GetProd();
		if (p.VerCodigo() == m_codItem &&
			p.VerColor() == colorSel &&
			p.VerTalle() == talleSel)
		{
			return it;
		}
	}
	return Item();
}

void HijaVerPrDialog::CargarOpciones() {
	m_choiceColor->Clear();
	m_choiceTalle->Clear();
	
	Item baseIt=ObtItem();
	Producto base = baseIt.GetProd();
	vector<Item> todos = m_stock->GetAllItems();
	
	vector<string> colores;
	vector<string> talles;
	
	int cantidadTotal = 0;
	
	for (auto &it : todos) {
		Producto p = it.GetProd();
		
		if (p.VerTipo() == base.VerTipo() &&
			p.VerModelo() == base.VerModelo()) {
			
			cantidadTotal += it.VerCant(); 
			bool existeColor = false;
			for (auto &c : colores)
				if (c == p.VerColor()) existeColor = true;
			
			if (!existeColor)
				colores.push_back(p.VerColor());
			
			bool existeTalle = false;
			for (auto &t : talles)
				if (t == p.VerTalle()) existeTalle = true;
			
			if (!existeTalle)
				talles.push_back(p.VerTalle());
		}
	}
	
	if (colores.size() > 1)
		m_choiceColor->Append("Todos");
	
	for (auto &c : colores)
		m_choiceColor->Append(c);
	
	if (talles.size() > 1)
		m_choiceTalle->Append("Todos");
	
	for (auto &t : talles)
		m_choiceTalle->Append(t);
	
	if (colores.size() > 1) m_choiceColor->SetSelection(0);
	else {
		m_choiceColor->SetSelection(0);
		m_choiceColor->Disable();
	}
	
	if (talles.size() > 1) m_choiceTalle->SetSelection(0);
	else {
		m_choiceTalle->SetSelection(0);
		m_choiceTalle->Disable();
	}
	
	m_staticcant->SetLabel("Cantidad: " + to_string(cantidadTotal) + " unidades");
}

void HijaVerPrDialog::CargarMovimientos() {
	string colorSel = wx_to_std(m_choiceColor->GetStringSelection());
	string talleSel = wx_to_std(m_choiceTalle->GetStringSelection());
	
	vector<Movimiento> lista = m_movimientos->BuscarPorCodigo(m_codItem);
	vector<Movimiento> filtrados;
	
	if (m_grillamov->GetNumberRows() > 0)
		m_grillamov->DeleteRows(0, m_grillamov->GetNumberRows());
	
	for (auto &m : lista) {
		bool coincideColor = (colorSel == "Todos") || (m.ObtColor() == colorSel);
		bool coincideTalle = (talleSel == "Todos") || (m.ObtTalle() == talleSel);
		
		if (coincideColor && coincideTalle)
			filtrados.push_back(m);
	}
	
	if (!filtrados.empty()) m_grillamov->AppendRows(filtrados.size());
	int fila=0;
	for(auto &m: filtrados) {
		int fecha= m.ObtFecha();
		int anio = fecha/10000;
		int mes=(fecha/100)%100;
		int dia= fecha%100;
		wxString fechaFormateada = wxString::Format("%02d/%02d/%04d", dia, mes, anio);
		
		m_grillamov->SetCellValue(fila, 0, fechaFormateada);
		m_grillamov->SetCellValue(fila, 1, m.ObtDetalle());
		m_grillamov->SetCellValue(fila, 2, string(m.ObtColor()) + "-" + string(m.ObtTalle()));
		m_grillamov->SetCellValue(fila, 3, to_string(m.ObtCantTrabajada()));
		m_grillamov->SetCellValue(fila, 4, wxString::Format("$ %.2f", m.ObtTotalPrecio()));
		m_grillamov->SetCellValue(fila, 5, wxString::Format("$ %.2f", m.ObtTotalCosto()));
		
		fila++;
	}
}

void HijaVerPrDialog::ActualizarCantidad()
{
	Item baseIt=ObtItem();
	Producto base = baseIt.GetProd();
	vector<Item> todos = m_stock->GetAllItems();
	
	string colorSel = wx_to_std(m_choiceColor->GetStringSelection());
	string talleSel = wx_to_std(m_choiceTalle->GetStringSelection());
	
	int cantidad = 0;
	
	for (auto &it : todos) {
		Producto p = it.GetProd();
		
		if (p.VerTipo() == base.VerTipo() &&
			p.VerModelo() == base.VerModelo()) {
			
			bool coincideColor = (colorSel == "Todos") || (p.VerColor() == colorSel);
			bool coincideTalle = (talleSel == "Todos") || (p.VerTalle()== talleSel);
			
			if (coincideColor && coincideTalle)
				cantidad += it.VerCant();
		}
	}
	
	m_staticcant->SetLabel("Cantidad: " + to_string(cantidad) + " unidades");
}

void HijaVerPrDialog::EliminarItem( wxCommandEvent& event )  {
	wxString colorSeleccionado = m_choiceColor->GetStringSelection();
	wxString talleSeleccionado = m_choiceTalle->GetStringSelection();
	
	int codigo = m_codItem;
	int respuesta;
	
	if (colorSeleccionado == "Todos" && talleSeleccionado == "Todos") {
		respuesta = wxMessageBox( "¿Está seguro de eliminar TODAS las variantes del producto y sus movimientos?",
								 "Advertencia",
								 wxYES_NO | wxICON_WARNING );
		if (respuesta == wxYES) {
			m_stock->EliminarPorCodigo(codigo);
			m_movimientos->EliminarMovimientosPorCodigo(codigo);
			
			m_panelStock->CargarGrilla(m_stock->GetAllItems());
			EndModal(wxID_OK);
		}
	}else {
		respuesta = wxMessageBox( "¿Está seguro de eliminar la variante seleccionada y sus movimientos?",
								 "Advertencia",
								 wxYES_NO | wxICON_WARNING );
		if (respuesta == wxYES) {
			m_stock->EliminarItem( codigo,
								  colorSeleccionado.ToStdString(),
								  talleSeleccionado.ToStdString());
			m_movimientos->EliminarMovimientos( codigo,
											   colorSeleccionado.ToStdString(),
											   talleSeleccionado.ToStdString());
			CargarOpciones();
			ActualizarCantidad();
			CargarMovimientos();
			m_panelStock->CargarGrilla(m_stock->GetAllItems());
		}
	}
}

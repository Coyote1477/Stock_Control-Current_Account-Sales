#ifndef HIJAPANELSTOCK_H
#define HIJAPANELSTOCK_H
#include "wxfb_project.h"
#include "GestorStock.h"
#include "GestorMovimientoIT.h"

class HijaPanelStock : public PanelStock {
private:
		GestorStock* m_stock;
		GestorMovimiento* m_movimientos;
protected:
	void OrdenarPor( wxCommandEvent& event )  override;
	void ClickBuscar( wxCommandEvent& event )  override;
	void AgregarItem( wxCommandEvent& event )  override;
	void VerItem( wxCommandEvent& event )  override;
	

public:
	HijaPanelStock(wxWindow* parent, GestorStock* stock, GestorMovimiento* mov);
	void RefrescarGrillaItems();
	void CargarGrilla(vector<Item> v); 
};


#endif


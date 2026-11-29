#ifndef HIJAVERPRDIALOG_H
#define HIJAVERPRDIALOG_H
#include "wxfb_project.h"
#include "GestorStock.h"
#include "HijaPanelStock.h"
#include <wx/msgdlg.h>
#include "GestorMovimientoIT.h"
class HijaVerPrDialog : public VerPrDialog {
	
private:
	GestorStock* m_stock;
	GestorMovimiento* m_movimientos;
	HijaPanelStock* m_panelStock;
	long m_codItem;
protected:
	void EliminarItem( wxCommandEvent& event )  override;
	void FiltrarColor( wxCommandEvent& event )  override;
	void FiltrarTalle( wxCommandEvent& event )  override;
	void ModItem( wxCommandEvent& event )  override;
	
public:
	HijaVerPrDialog(wxWindow *parent, HijaPanelStock* panel, GestorStock* stock, GestorMovimiento* movimientos, long cod);
	void ActualizarVista();
	void CargarOpciones();
	void CargarMovimientos();
	Item ObtItem();
	Item ObtItemSeleccionado();
	void ActualizarCantidad();
};

#endif


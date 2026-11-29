#ifndef HIJAAGORMDDIALOG_H
#define HIJAAGORMDDIALOG_H
#include "wxfb_project.h"
#include "GestorStock.h"
#include "GestorMovimientoIT.h"
enum class ModoDialogo { AGREGAR, MODIFICAR_TODO, MODIFICAR_GENERAL, MODIFICAR_VARIANTE};
class HijaAgorMdDialog : public AgorMdDialog {
	
private:
	GestorStock* m_stock;
	GestorMovimiento* m_movimientos;
	ModoDialogo m_modo;
	Item m_item;
protected:
	void OnProveedorChanged( wxCommandEvent& event )  override;
	void OnTextCod( wxCommandEvent& event )  override;
	void ClickAceptar( wxCommandEvent& event )  override;
	void ClickCancelar( wxCommandEvent& event )  override;
	
public:
	HijaAgorMdDialog(wxWindow *parent, GestorStock *stock, GestorMovimiento *mov, ModoDialogo modo, Item it=Item());
	Item GetNuevoItem() const;
	void HabilitarCamposBase(bool estado);
	void DesactivarCamposEspecificos();
	void LimpiarCamposBase();
};

#endif


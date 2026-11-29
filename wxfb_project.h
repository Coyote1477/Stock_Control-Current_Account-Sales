///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#pragma once

#include <wx/artprov.h>
#include <wx/xrc/xmlres.h>
#include <wx/string.h>
#include <wx/stattext.h>
#include <wx/gdicmn.h>
#include <wx/font.h>
#include <wx/colour.h>
#include <wx/settings.h>
#include <wx/textctrl.h>
#include <wx/sizer.h>
#include <wx/button.h>
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/icon.h>
#include <wx/frame.h>
#include <wx/panel.h>
#include <wx/notebook.h>
#include <wx/dialog.h>
#include <wx/combobox.h>
#include <wx/grid.h>
#include <wx/choice.h>
#include <wx/datectrl.h>
#include <wx/dateevt.h>
#include <wx/spinctrl.h>
#include <wx/statline.h>

///////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
/// Class VentanaLogIn
///////////////////////////////////////////////////////////////////////////////
class VentanaLogIn : public wxFrame
{
	private:

	protected:
		wxStaticText* m_email;
		wxTextCtrl* m_textomail;
		wxStaticText* m_pin;
		wxTextCtrl* m_textopin;
		wxButton* m_InicioSesion;
		wxStaticText* m_staticText8;
		wxButton* m_Registro;

		// Virtual event handlers, override them in your derived class
		virtual void BotonInicioSesion( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickBotonRegistro( wxCommandEvent& event ) { event.Skip(); }


	public:

		VentanaLogIn( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Stockker"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 500,300 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~VentanaLogIn();

};

///////////////////////////////////////////////////////////////////////////////
/// Class VentanaPrincipal
///////////////////////////////////////////////////////////////////////////////
class VentanaPrincipal : public wxFrame
{
	private:

	protected:
		wxPanel* PanelSuperior;
		wxButton* m_BotonPerfil;
		wxNotebook* m_panelmuestra;

		// Virtual event handlers, override them in your derived class
		virtual void BotonPerfil( wxCommandEvent& event ) { event.Skip(); }


	public:

		VentanaPrincipal( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Stokker"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 500,300 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~VentanaPrincipal();

};

///////////////////////////////////////////////////////////////////////////////
/// Class VentanaRegistro
///////////////////////////////////////////////////////////////////////////////
class VentanaRegistro : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText26;
		wxTextCtrl* m_textNombre;
		wxStaticText* m_staticText261;
		wxTextCtrl* m_textApellido;
		wxStaticText* m_staticText2631;
		wxTextCtrl* m_textTelefono;
		wxStaticText* m_staticText263;
		wxTextCtrl* m_textEmail;
		wxStaticText* m_staticText264;
		wxTextCtrl* m_textContra;
		wxButton* m_aceptar;

		// Virtual event handlers, override them in your derived class
		virtual void ClickAceptar( wxCommandEvent& event ) { event.Skip(); }


	public:

		VentanaRegistro( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 203,265 ), long style = wxDEFAULT_DIALOG_STYLE );

		~VentanaRegistro();

};

///////////////////////////////////////////////////////////////////////////////
/// Class PanelCuentaCorriente
///////////////////////////////////////////////////////////////////////////////
class PanelCuentaCorriente : public wxPanel
{
	private:

	protected:
		wxButton* m_buttonclientes;
		wxButton* m_button44;
		wxTextCtrl* m_textCtrl33;
		wxComboBox* m_comboBox2;
		wxGrid* m_grillaCC;
		wxButton* Botonver;
		wxButton* m_button46;

		// Virtual event handlers, override them in your derived class
		virtual void OnBtnClientes( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnBtnProveedores( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnBuscar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnOrdenar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnVerFichaCC( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnEliminar( wxCommandEvent& event ) { event.Skip(); }


	public:

		PanelCuentaCorriente( wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 500,300 ), long style = wxTAB_TRAVERSAL, const wxString& name = wxEmptyString );

		~PanelCuentaCorriente();

};

///////////////////////////////////////////////////////////////////////////////
/// Class PanelStock
///////////////////////////////////////////////////////////////////////////////
class PanelStock : public wxPanel
{
	private:

	protected:
		wxStaticText* m_buscar;
		wxTextCtrl* m_textostock;
		wxButton* m_botonbuscar;
		wxComboBox* m_botonordenar;
		wxGrid* m_grillaprod;
		wxButton* m_button15;
		wxButton* m_button16;

		// Virtual event handlers, override them in your derived class
		virtual void ClickBuscar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OrdenarPor( wxCommandEvent& event ) { event.Skip(); }
		virtual void AgregarItem( wxCommandEvent& event ) { event.Skip(); }
		virtual void VerItem( wxCommandEvent& event ) { event.Skip(); }


	public:

		PanelStock( wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 819,300 ), long style = wxTAB_TRAVERSAL, const wxString& name = wxEmptyString );

		~PanelStock();

};

///////////////////////////////////////////////////////////////////////////////
/// Class PanelVentas
///////////////////////////////////////////////////////////////////////////////
class PanelVentas : public wxPanel
{
	private:

	protected:
		wxStaticText* m_staticText10;
		wxTextCtrl* m_searchCtrl;
		wxButton* m_button18;
		wxStaticText* m_staticText29;
		wxChoice* m_choiceVendedor;
		wxStaticText* m_staticText31;
		wxDatePickerCtrl* m_datePickerDesde;
		wxStaticText* m_staticText32;
		wxDatePickerCtrl* m_datePickerHasta;
		wxButton* m_btnFiltrar;
		wxGrid* m_grillaventas;
		wxButton* m_button19;
		wxButton* m_button20;
		wxButton* m_btnVerDetalle;
		wxButton* m_button21;

		// Virtual event handlers, override them in your derived class
		virtual void OnFiltrar( wxCommandEvent& event ) { event.Skip(); }
		virtual void RegVenta( wxCommandEvent& event ) { event.Skip(); }
		virtual void CancVenta( wxCommandEvent& event ) { event.Skip(); }
		virtual void VerBal( wxCommandEvent& event ) { event.Skip(); }


	public:

		PanelVentas( wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 737,388 ), long style = wxTAB_TRAVERSAL, const wxString& name = wxEmptyString );

		~PanelVentas();

};

///////////////////////////////////////////////////////////////////////////////
/// Class PanelEmpleados
///////////////////////////////////////////////////////////////////////////////
class PanelEmpleados : public wxPanel
{
	private:

	protected:
		wxGrid* m_grillavendedor;
		wxButton* m_btnEliminar;

		// Virtual event handlers, override them in your derived class
		virtual void OnEliminar( wxCommandEvent& event ) { event.Skip(); }


	public:

		PanelEmpleados( wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 500,300 ), long style = wxTAB_TRAVERSAL, const wxString& name = wxEmptyString );

		~PanelEmpleados();

};

///////////////////////////////////////////////////////////////////////////////
/// Class PerfilDialog
///////////////////////////////////////////////////////////////////////////////
class PerfilDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText24;
		wxTextCtrl* m_nuevoTel;
		wxStaticText* m_staticText241;
		wxTextCtrl* m_nuevaContra;
		wxStaticText* m_staticText2411;
		wxTextCtrl* m_nuevoCorreo;
		wxButton* m_guardar;
		wxButton* m_cancelar;

		// Virtual event handlers, override them in your derived class
		virtual void OnGuardar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCancelar( wxCommandEvent& event ) { event.Skip(); }


	public:

		PerfilDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Stokker"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE );

		~PerfilDialog();

};

///////////////////////////////////////////////////////////////////////////////
/// Class AgorMdDialog
///////////////////////////////////////////////////////////////////////////////
class AgorMdDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText111;
		wxTextCtrl* m_cod;
		wxStaticText* m_staticText11;
		wxTextCtrl* m_proveedor;
		wxStaticText* m_staticText71;
		wxTextCtrl* m_cuilProv;
		wxStaticText* m_staticText14;
		wxTextCtrl* m_tipo;
		wxStaticText* m_staticText13;
		wxTextCtrl* m_mod;
		wxStaticText* m_staticText12;
		wxTextCtrl* m_color;
		wxStaticText* m_staticText121;
		wxTextCtrl* m_precio;
		wxStaticText* m_staticText122;
		wxTextCtrl* m_costo;
		wxStaticText* m_staticText123;
		wxTextCtrl* m_talle;
		wxStaticText* m_staticText124;
		wxTextCtrl* m_cant;
		wxStaticText* m_staticText1241;
		wxTextCtrl* m_stockmin;
		wxStaticText* m_staticText1242;
		wxTextCtrl* m_stockmax;
		wxButton* m_button22;
		wxButton* m_button23;

		// Virtual event handlers, override them in your derived class
		virtual void OnTextCod( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnProveedorChanged( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickAceptar( wxCommandEvent& event ) { event.Skip(); }
		virtual void ClickCancelar( wxCommandEvent& event ) { event.Skip(); }


	public:

		AgorMdDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Stokker"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE );

		~AgorMdDialog();

};

///////////////////////////////////////////////////////////////////////////////
/// Class ModificarEntidadDialog
///////////////////////////////////////////////////////////////////////////////
class ModificarEntidadDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText74;
		wxTextCtrl* m_textCtrl32;
		wxStaticText* m_staticText741;
		wxTextCtrl* m_textCtrl321;
		wxStaticText* m_staticText742;
		wxTextCtrl* m_textCtrl322;
		wxStaticText* m_staticText77;
		wxButton* m_aceptar;

		// Virtual event handlers, override them in your derived class
		virtual void onAceptar( wxCommandEvent& event ) { event.Skip(); }


	public:

		ModificarEntidadDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE );

		~ModificarEntidadDialog();

};

///////////////////////////////////////////////////////////////////////////////
/// Class AgregarPagoDialog
///////////////////////////////////////////////////////////////////////////////
class AgregarPagoDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* m_fechatext;
		wxStaticText* m_staticText76;
		wxTextCtrl* m_textCtrl34;
		wxButton* m_button50;
		wxButton* m_button51;

		// Virtual event handlers, override them in your derived class
		virtual void OnAceptar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCancelar( wxCommandEvent& event ) { event.Skip(); }


	public:

		AgregarPagoDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE );

		~AgregarPagoDialog();

};

///////////////////////////////////////////////////////////////////////////////
/// Class RegVDialog
///////////////////////////////////////////////////////////////////////////////
class RegVDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticTextVenta;
		wxGrid* m_grillaventas;
		wxButton* m_btnAgregar;
		wxStaticText* m_lblPago;
		wxChoice* m_choicePago;
		wxTextCtrl* m_txtOtroMetodo;
		wxStaticText* m_lblFecha;
		wxDatePickerCtrl* m_datePickerVenta;
		wxStaticText* m_staticText48;
		wxStaticText* m_lblSubtotalVal;
		wxStaticText* m_staticText50;
		wxChoice* m_choiceAjuste;
		wxSpinCtrlDouble* m_spinAjusteVal;
		wxStaticText* m_staticText51;
		wxStaticText* m_lblTotalFinalVal;
		wxButton* m_button23;
		wxButton* m_button24;

		// Virtual event handlers, override them in your derived class
		virtual void OnBtnAgregar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCambioMetodoPago( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCambioAjuste( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCambioAjusteVal( wxSpinDoubleEvent& event ) { event.Skip(); }
		virtual void OnBotonGuardar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnBotonCancelar( wxCommandEvent& event ) { event.Skip(); }


	public:

		RegVDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Registrar Venta"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 657,398 ), long style = wxDEFAULT_DIALOG_STYLE );

		~RegVDialog();

};

///////////////////////////////////////////////////////////////////////////////
/// Class BusqDialog
///////////////////////////////////////////////////////////////////////////////
class BusqDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText53;
		wxTextCtrl* m_txtCodigo;
		wxButton* m_btnBuscar;
		wxStaticText* m_staticText54;
		wxChoice* m_choiceProducto;
		wxStaticLine* m_staticline2;
		wxStaticText* m_lblPrecio;
		wxStaticText* m_lblStock;
		wxStaticText* m_lblEtiquetaCant;
		wxSpinCtrl* m_spinCantidad;
		wxButton* m_button26;
		wxButton* m_button27;

		// Virtual event handlers, override them in your derived class
		virtual void OnBusqCodigo( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnBtnBuscar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCambioProducto( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnAceptar( wxCommandEvent& event ) { event.Skip(); }


	public:

		BusqDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Agregar Producto"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 423,301 ), long style = wxDEFAULT_DIALOG_STYLE );

		~BusqDialog();

};

///////////////////////////////////////////////////////////////////////////////
/// Class CuentaCorrienteDialog
///////////////////////////////////////////////////////////////////////////////
class CuentaCorrienteDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText58;
		wxStaticText* m_staticText59;
		wxTextCtrl* m_txtCliente;
		wxStaticText* m_staticText60;
		wxTextCtrl* m_txtCuit;
		wxStaticText* m_staticText61;
		wxTextCtrl* m_txtCondicion;
		wxStaticText* m_staticText62;
		wxDatePickerCtrl* m_dateVencimiento;
		wxButton* m_button28;
		wxButton* m_button29;

		// Virtual event handlers, override them in your derived class
		virtual void OnAceptar( wxCommandEvent& event ) { event.Skip(); }


	public:

		CuentaCorrienteDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Cliente"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 398,221 ), long style = wxDEFAULT_DIALOG_STYLE );

		~CuentaCorrienteDialog();

};

///////////////////////////////////////////////////////////////////////////////
/// Class DetalleVentaBase
///////////////////////////////////////////////////////////////////////////////
class DetalleVentaBase : public wxDialog
{
	private:

	protected:
		wxStaticText* m_lblNumVenta;
		wxStaticText* m_lblFecha;
		wxStaticText* m_lblVendedor;
		wxStaticText* m_lblPago;
		wxStaticText* m_staticText67;
		wxGrid* m_gridDetalle;
		wxStaticText* m_subt;
		wxStaticText* m_descau;
		wxStaticText* m_totaal;
		wxStaticText* m_ganancia;
		wxStaticLine* m_staticline3;
		wxButton* m_btnCerrar;

	public:

		DetalleVentaBase( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Detalle de Venta"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 568,417 ), long style = wxDEFAULT_DIALOG_STYLE );

		~DetalleVentaBase();

};

///////////////////////////////////////////////////////////////////////////////
/// Class VerPrDialog
///////////////////////////////////////////////////////////////////////////////
class VerPrDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticcod;
		wxStaticText* m_statictipo;
		wxStaticText* m_staticmod;
		wxStaticText* m_staticText331;
		wxChoice* m_choiceColor;
		wxStaticText* m_staticprecio;
		wxStaticText* m_staticcosto;
		wxStaticText* m_staticText3311;
		wxChoice* m_choiceTalle;
		wxStaticText* m_staticcant;
		wxStaticText* m_staticpro;
		wxStaticText* m_staticstockmin;
		wxStaticText* m_staticstockmax;
		wxButton* m_button21;
		wxButton* m_button17;
		wxStaticLine* m_staticline1;
		wxStaticText* m_staticText86;
		wxGrid* m_grillamov;

		// Virtual event handlers, override them in your derived class
		virtual void FiltrarColor( wxCommandEvent& event ) { event.Skip(); }
		virtual void FiltrarTalle( wxCommandEvent& event ) { event.Skip(); }
		virtual void ModItem( wxCommandEvent& event ) { event.Skip(); }
		virtual void EliminarItem( wxCommandEvent& event ) { event.Skip(); }


	public:

		VerPrDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Tipo Modelo"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 860,463 ), long style = wxDEFAULT_DIALOG_STYLE );

		~VerPrDialog();

};

///////////////////////////////////////////////////////////////////////////////
/// Class FichaCuentaCorriente
///////////////////////////////////////////////////////////////////////////////
class FichaCuentaCorriente : public wxDialog
{
	private:

	protected:
		wxStaticText* m_CPtext;
		wxStaticText* m_condPago;
		wxStaticText* m_limCredito;
		wxStaticText* m_cuilcuit;
		wxButton* m_button48;
		wxGrid* m_grillaCC;
		wxButton* m_button49;

		// Virtual event handlers, override them in your derived class
		virtual void OnModificar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnAgregarPago( wxCommandEvent& event ) { event.Skip(); }


	public:

		FichaCuentaCorriente( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 860,463 ), long style = wxDEFAULT_DIALOG_STYLE );

		~FichaCuentaCorriente();

};


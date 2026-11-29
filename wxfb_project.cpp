///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "wxfb_project.h"

///////////////////////////////////////////////////////////////////////////

VentanaLogIn::VentanaLogIn( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );
	this->SetBackgroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_BTNFACE ) );

	wxBoxSizer* bSizer1;
	bSizer1 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer5;
	bSizer5 = new wxBoxSizer( wxHORIZONTAL );

	m_email = new wxStaticText( this, wxID_ANY, wxT("Email:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_email->Wrap( -1 );
	bSizer5->Add( m_email, 0, wxALL, 5 );

	m_textomail = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer5->Add( m_textomail, 1, wxALL, 5 );


	bSizer1->Add( bSizer5, 0, wxALIGN_CENTER, 5 );

	wxBoxSizer* bSizer6;
	bSizer6 = new wxBoxSizer( wxHORIZONTAL );

	m_pin = new wxStaticText( this, wxID_ANY, wxT("Pin: "), wxDefaultPosition, wxDefaultSize, 0 );
	m_pin->Wrap( -1 );
	bSizer6->Add( m_pin, 0, wxALL, 5 );

	m_textopin = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PASSWORD );
	bSizer6->Add( m_textopin, 0, wxALL, 5 );


	bSizer1->Add( bSizer6, 0, wxALIGN_CENTER, 5 );

	m_InicioSesion = new wxButton( this, wxID_ANY, wxT("Iniciar Sesion"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer1->Add( m_InicioSesion, 0, wxALIGN_CENTER|wxALL, 5 );

	wxBoxSizer* bSizer4;
	bSizer4 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText8 = new wxStaticText( this, wxID_ANY, wxT("No tienes cuenta?"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText8->Wrap( -1 );
	bSizer4->Add( m_staticText8, 0, wxALL, 5 );

	m_Registro = new wxButton( this, wxID_ANY, wxT("Registrarme"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer4->Add( m_Registro, 0, wxALIGN_BOTTOM|wxALL, 5 );


	bSizer1->Add( bSizer4, 0, wxALIGN_CENTER, 5 );


	this->SetSizer( bSizer1 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_InicioSesion->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaLogIn::BotonInicioSesion ), NULL, this );
	m_Registro->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaLogIn::ClickBotonRegistro ), NULL, this );
}

VentanaLogIn::~VentanaLogIn()
{
	// Disconnect Events
	m_InicioSesion->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaLogIn::BotonInicioSesion ), NULL, this );
	m_Registro->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaLogIn::ClickBotonRegistro ), NULL, this );

}

VentanaPrincipal::VentanaPrincipal( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );
	this->SetForegroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_WINDOW ) );
	this->SetBackgroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_BTNHIGHLIGHT ) );

	wxBoxSizer* bSizer8;
	bSizer8 = new wxBoxSizer( wxVERTICAL );

	PanelSuperior = new wxPanel( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* bSizer9;
	bSizer9 = new wxBoxSizer( wxHORIZONTAL );

	wxBoxSizer* bSizer10;
	bSizer10 = new wxBoxSizer( wxHORIZONTAL );


	bSizer10->Add( 0, 0, 1, wxEXPAND, 5 );

	m_BotonPerfil = new wxButton( PanelSuperior, wxID_ANY, wxT("Editar Perfil"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer10->Add( m_BotonPerfil, 0, wxALL, 5 );


	bSizer9->Add( bSizer10, 1, 0, 5 );


	PanelSuperior->SetSizer( bSizer9 );
	PanelSuperior->Layout();
	bSizer9->Fit( PanelSuperior );
	bSizer8->Add( PanelSuperior, 0, wxALL|wxEXPAND, 5 );

	m_panelmuestra = new wxNotebook( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	bSizer8->Add( m_panelmuestra, 1, wxEXPAND | wxALL, 5 );


	this->SetSizer( bSizer8 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_BotonPerfil->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaPrincipal::BotonPerfil ), NULL, this );
}

VentanaPrincipal::~VentanaPrincipal()
{
	// Disconnect Events
	m_BotonPerfil->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaPrincipal::BotonPerfil ), NULL, this );

}

VentanaRegistro::VentanaRegistro( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer35;
	bSizer35 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer41;
	bSizer41 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText26 = new wxStaticText( this, wxID_ANY, wxT("Nombre"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText26->Wrap( -1 );
	bSizer41->Add( m_staticText26, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_textNombre = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer41->Add( m_textNombre, 1, wxALL|wxALIGN_BOTTOM, 5 );


	bSizer35->Add( bSizer41, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer411;
	bSizer411 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText261 = new wxStaticText( this, wxID_ANY, wxT("Apellido"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText261->Wrap( -1 );
	bSizer411->Add( m_staticText261, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_textApellido = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer411->Add( m_textApellido, 1, wxALL, 5 );


	bSizer35->Add( bSizer411, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer4131;
	bSizer4131 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText2631 = new wxStaticText( this, wxID_ANY, wxT("Telefono"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText2631->Wrap( -1 );
	bSizer4131->Add( m_staticText2631, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_textTelefono = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer4131->Add( m_textTelefono, 1, wxALL, 5 );


	bSizer35->Add( bSizer4131, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer413;
	bSizer413 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText263 = new wxStaticText( this, wxID_ANY, wxT("Email"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText263->Wrap( -1 );
	bSizer413->Add( m_staticText263, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_textEmail = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer413->Add( m_textEmail, 1, wxALL, 5 );


	bSizer35->Add( bSizer413, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer414;
	bSizer414 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText264 = new wxStaticText( this, wxID_ANY, wxT("Contraseña"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText264->Wrap( -1 );
	bSizer414->Add( m_staticText264, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_textContra = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer414->Add( m_textContra, 1, wxALL, 5 );


	bSizer35->Add( bSizer414, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer415;
	bSizer415 = new wxBoxSizer( wxHORIZONTAL );


	bSizer35->Add( bSizer415, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer64;
	bSizer64 = new wxBoxSizer( wxVERTICAL );

	m_aceptar = new wxButton( this, wxID_ANY, wxT("Aceptar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer64->Add( m_aceptar, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );


	bSizer35->Add( bSizer64, 1, wxEXPAND, 5 );


	this->SetSizer( bSizer35 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_aceptar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaRegistro::ClickAceptar ), NULL, this );
}

VentanaRegistro::~VentanaRegistro()
{
	// Disconnect Events
	m_aceptar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VentanaRegistro::ClickAceptar ), NULL, this );

}

PanelCuentaCorriente::PanelCuentaCorriente( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style, const wxString& name ) : wxPanel( parent, id, pos, size, style, name )
{
	wxBoxSizer* bSizer90;
	bSizer90 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer92;
	bSizer92 = new wxBoxSizer( wxHORIZONTAL );

	m_buttonclientes = new wxButton( this, wxID_ANY, wxT("Clientes"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer92->Add( m_buttonclientes, 0, wxALL, 5 );

	m_button44 = new wxButton( this, wxID_ANY, wxT("Proveedores"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer92->Add( m_button44, 0, wxALL, 5 );

	m_textCtrl33 = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer92->Add( m_textCtrl33, 1, wxALL, 5 );

	m_comboBox2 = new wxComboBox( this, wxID_ANY, wxT("Ordenar"), wxDefaultPosition, wxDefaultSize, 0, NULL, 0 );
	m_comboBox2->Append( wxT("Nombre") );
	m_comboBox2->Append( wxT("Saldo") );
	m_comboBox2->Append( wxT("Fecha maxima") );
	bSizer92->Add( m_comboBox2, 0, wxALL, 5 );


	bSizer90->Add( bSizer92, 0, wxEXPAND, 5 );

	m_grillaCC = new wxGrid( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_grillaCC->CreateGrid( 0, 5 );
	m_grillaCC->EnableEditing( true );
	m_grillaCC->EnableGridLines( true );
	m_grillaCC->EnableDragGridSize( false );
	m_grillaCC->SetMargins( 0, 0 );

	// Columns
	m_grillaCC->SetColSize( 0, 117 );
	m_grillaCC->SetColSize( 1, 121 );
	m_grillaCC->SetColSize( 2, 130 );
	m_grillaCC->SetColSize( 3, 113 );
	m_grillaCC->EnableDragColMove( false );
	m_grillaCC->EnableDragColSize( true );
	m_grillaCC->SetColLabelValue( 0, wxT("DNI") );
	m_grillaCC->SetColLabelValue( 1, wxT("Nombre") );
	m_grillaCC->SetColLabelValue( 2, wxT("Saldo") );
	m_grillaCC->SetColLabelValue( 3, wxT("Fecha Maxima") );
	m_grillaCC->SetColLabelValue( 4, wxT("ID") );
	m_grillaCC->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_grillaCC->EnableDragRowSize( true );
	m_grillaCC->SetRowLabelSize( 0 );
	m_grillaCC->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_grillaCC->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	bSizer90->Add( m_grillaCC, 1, wxALL|wxEXPAND, 5 );

	wxBoxSizer* bSizer94;
	bSizer94 = new wxBoxSizer( wxHORIZONTAL );

	Botonver = new wxButton( this, wxID_ANY, wxT("Ver"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer94->Add( Botonver, 0, wxALL|wxALIGN_BOTTOM, 5 );

	m_button46 = new wxButton( this, wxID_ANY, wxT("Eliminar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer94->Add( m_button46, 0, wxALL, 5 );


	bSizer90->Add( bSizer94, 0, wxALIGN_RIGHT|wxEXPAND, 5 );


	this->SetSizer( bSizer90 );
	this->Layout();

	// Connect Events
	m_buttonclientes->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelCuentaCorriente::OnBtnClientes ), NULL, this );
	m_button44->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelCuentaCorriente::OnBtnProveedores ), NULL, this );
	m_textCtrl33->Connect( wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( PanelCuentaCorriente::OnBuscar ), NULL, this );
	m_comboBox2->Connect( wxEVT_COMMAND_COMBOBOX_SELECTED, wxCommandEventHandler( PanelCuentaCorriente::OnOrdenar ), NULL, this );
	Botonver->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelCuentaCorriente::OnVerFichaCC ), NULL, this );
	m_button46->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelCuentaCorriente::OnEliminar ), NULL, this );
}

PanelCuentaCorriente::~PanelCuentaCorriente()
{
	// Disconnect Events
	m_buttonclientes->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelCuentaCorriente::OnBtnClientes ), NULL, this );
	m_button44->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelCuentaCorriente::OnBtnProveedores ), NULL, this );
	m_textCtrl33->Disconnect( wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( PanelCuentaCorriente::OnBuscar ), NULL, this );
	m_comboBox2->Disconnect( wxEVT_COMMAND_COMBOBOX_SELECTED, wxCommandEventHandler( PanelCuentaCorriente::OnOrdenar ), NULL, this );
	Botonver->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelCuentaCorriente::OnVerFichaCC ), NULL, this );
	m_button46->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelCuentaCorriente::OnEliminar ), NULL, this );

}

PanelStock::PanelStock( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style, const wxString& name ) : wxPanel( parent, id, pos, size, style, name )
{
	wxBoxSizer* bSizerStockRoot;
	bSizerStockRoot = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizerSearch;
	bSizerSearch = new wxBoxSizer( wxHORIZONTAL );

	m_buscar = new wxStaticText( this, wxID_ANY, wxT("Buscar producto:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_buscar->Wrap( -1 );
	bSizerSearch->Add( m_buscar, 0, wxALL, 5 );

	m_textostock = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizerSearch->Add( m_textostock, 1, wxALL, 5 );

	m_botonbuscar = new wxButton( this, wxID_ANY, wxT("Buscar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerSearch->Add( m_botonbuscar, 0, wxALL, 5 );

	m_botonordenar = new wxComboBox( this, wxID_ANY, wxT("Ordenar"), wxDefaultPosition, wxDefaultSize, 0, NULL, 0 );
	m_botonordenar->Append( wxT("Proveedor") );
	m_botonordenar->Append( wxT("Codigo") );
	m_botonordenar->Append( wxT("Tipo") );
	m_botonordenar->Append( wxT("Modelo") );
	m_botonordenar->Append( wxT("Color") );
	m_botonordenar->Append( wxT("Precio") );
	m_botonordenar->Append( wxT("Costo") );
	m_botonordenar->Append( wxT("Talle") );
	m_botonordenar->Append( wxT("Cant") );
	m_botonordenar->Append( wxT("S. Min") );
	m_botonordenar->Append( wxT("S. Max") );
	m_botonordenar->Append( wxEmptyString );
	bSizerSearch->Add( m_botonordenar, 0, wxALL, 5 );


	bSizerStockRoot->Add( bSizerSearch, 0, wxEXPAND, 5 );

	m_grillaprod = new wxGrid( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_grillaprod->CreateGrid( 0, 11 );
	m_grillaprod->EnableEditing( true );
	m_grillaprod->EnableGridLines( true );
	m_grillaprod->EnableDragGridSize( false );
	m_grillaprod->SetMargins( 0, 0 );

	// Columns
	m_grillaprod->SetColSize( 0, 90 );
	m_grillaprod->SetColSize( 1, 90 );
	m_grillaprod->SetColSize( 2, 91 );
	m_grillaprod->SetColSize( 3, 87 );
	m_grillaprod->SetColSize( 4, 80 );
	m_grillaprod->SetColSize( 5, 80 );
	m_grillaprod->SetColSize( 6, 80 );
	m_grillaprod->SetColSize( 7, 90 );
	m_grillaprod->EnableDragColMove( false );
	m_grillaprod->EnableDragColSize( true );
	m_grillaprod->SetColLabelValue( 0, wxT("Proveedor") );
	m_grillaprod->SetColLabelValue( 1, wxT("Codigo") );
	m_grillaprod->SetColLabelValue( 2, wxT("Tipo") );
	m_grillaprod->SetColLabelValue( 3, wxT("Modelo") );
	m_grillaprod->SetColLabelValue( 4, wxT("Color") );
	m_grillaprod->SetColLabelValue( 5, wxT("Precio") );
	m_grillaprod->SetColLabelValue( 6, wxT("Costo") );
	m_grillaprod->SetColLabelValue( 7, wxT("Talle") );
	m_grillaprod->SetColLabelValue( 8, wxT("Cantidad") );
	m_grillaprod->SetColLabelValue( 9, wxT("Stock Min.") );
	m_grillaprod->SetColLabelValue( 10, wxT("Stock Max.") );
	m_grillaprod->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_grillaprod->EnableDragRowSize( true );
	m_grillaprod->SetRowLabelSize( 0 );
	m_grillaprod->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_grillaprod->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	bSizerStockRoot->Add( m_grillaprod, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxEXPAND, 5 );

	wxBoxSizer* bSizer16;
	bSizer16 = new wxBoxSizer( wxHORIZONTAL );

	m_button15 = new wxButton( this, wxID_ANY, wxT("Agregar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer16->Add( m_button15, 0, wxALL, 5 );

	m_button16 = new wxButton( this, wxID_ANY, wxT("Ver Item"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer16->Add( m_button16, 0, wxALL, 5 );


	bSizerStockRoot->Add( bSizer16, 0, wxALIGN_RIGHT, 5 );


	this->SetSizer( bSizerStockRoot );
	this->Layout();

	// Connect Events
	m_botonbuscar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelStock::ClickBuscar ), NULL, this );
	m_botonordenar->Connect( wxEVT_COMMAND_COMBOBOX_SELECTED, wxCommandEventHandler( PanelStock::OrdenarPor ), NULL, this );
	m_button15->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelStock::AgregarItem ), NULL, this );
	m_button16->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelStock::VerItem ), NULL, this );
}

PanelStock::~PanelStock()
{
	// Disconnect Events
	m_botonbuscar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelStock::ClickBuscar ), NULL, this );
	m_botonordenar->Disconnect( wxEVT_COMMAND_COMBOBOX_SELECTED, wxCommandEventHandler( PanelStock::OrdenarPor ), NULL, this );
	m_button15->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelStock::AgregarItem ), NULL, this );
	m_button16->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelStock::VerItem ), NULL, this );

}

PanelVentas::PanelVentas( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style, const wxString& name ) : wxPanel( parent, id, pos, size, style, name )
{
	wxBoxSizer* bSizerVentasRoot;
	bSizerVentasRoot = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizerSearchVentas;
	bSizerSearchVentas = new wxBoxSizer( wxHORIZONTAL );

	m_staticText10 = new wxStaticText( this, wxID_ANY, wxT("Buscar Venta:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText10->Wrap( -1 );
	bSizerSearchVentas->Add( m_staticText10, 0, wxALL, 5 );

	m_searchCtrl = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizerSearchVentas->Add( m_searchCtrl, 1, wxALL, 5 );

	m_button18 = new wxButton( this, wxID_ANY, wxT("Buscar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerSearchVentas->Add( m_button18, 0, wxALL, 5 );


	bSizerVentasRoot->Add( bSizerSearchVentas, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer45;
	bSizer45 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText29 = new wxStaticText( this, wxID_ANY, wxT("Vendedor:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText29->Wrap( -1 );
	bSizer45->Add( m_staticText29, 0, wxALL, 5 );

	wxArrayString m_choiceVendedorChoices;
	m_choiceVendedor = new wxChoice( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceVendedorChoices, 0 );
	m_choiceVendedor->SetSelection( 0 );
	bSizer45->Add( m_choiceVendedor, 0, wxALL, 5 );

	m_staticText31 = new wxStaticText( this, wxID_ANY, wxT("Desde:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText31->Wrap( -1 );
	bSizer45->Add( m_staticText31, 0, wxALL, 5 );

	m_datePickerDesde = new wxDatePickerCtrl( this, wxID_ANY, wxDefaultDateTime, wxDefaultPosition, wxSize( 100,25 ), wxDP_DROPDOWN );
	bSizer45->Add( m_datePickerDesde, 0, wxALL, 5 );

	m_staticText32 = new wxStaticText( this, wxID_ANY, wxT("Hasta:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText32->Wrap( -1 );
	bSizer45->Add( m_staticText32, 0, wxALL, 5 );

	m_datePickerHasta = new wxDatePickerCtrl( this, wxID_ANY, wxDefaultDateTime, wxDefaultPosition, wxSize( 110,25 ), wxDP_DROPDOWN );
	bSizer45->Add( m_datePickerHasta, 0, wxALL, 5 );

	m_btnFiltrar = new wxButton( this, wxID_ANY, wxT("Filtrar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer45->Add( m_btnFiltrar, 0, wxALL, 5 );


	bSizerVentasRoot->Add( bSizer45, 0, wxEXPAND, 5 );

	m_grillaventas = new wxGrid( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_grillaventas->CreateGrid( 0, 6 );
	m_grillaventas->EnableEditing( true );
	m_grillaventas->EnableGridLines( true );
	m_grillaventas->EnableDragGridSize( false );
	m_grillaventas->SetMargins( 0, 0 );

	// Columns
	m_grillaventas->SetColSize( 0, 80 );
	m_grillaventas->SetColSize( 1, 132 );
	m_grillaventas->SetColSize( 2, 80 );
	m_grillaventas->SetColSize( 3, 125 );
	m_grillaventas->SetColSize( 4, 80 );
	m_grillaventas->SetColSize( 5, 80 );
	m_grillaventas->EnableDragColMove( false );
	m_grillaventas->EnableDragColSize( true );
	m_grillaventas->SetColLabelValue( 0, wxT("Número ") );
	m_grillaventas->SetColLabelValue( 1, wxT("Nombre y apellido") );
	m_grillaventas->SetColLabelValue( 2, wxT("Fecha ") );
	m_grillaventas->SetColLabelValue( 3, wxT("Metodo de pago") );
	m_grillaventas->SetColLabelValue( 4, wxT("Costo") );
	m_grillaventas->SetColLabelValue( 5, wxT("Precio") );
	m_grillaventas->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_grillaventas->EnableDragRowSize( true );
	m_grillaventas->SetRowLabelSize( 0 );
	m_grillaventas->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_grillaventas->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	bSizerVentasRoot->Add( m_grillaventas, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizerVentasBottons;
	bSizerVentasBottons = new wxBoxSizer( wxHORIZONTAL );

	m_button19 = new wxButton( this, wxID_ANY, wxT("Registrar Venta"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerVentasBottons->Add( m_button19, 0, wxALL|wxALIGN_BOTTOM|wxEXPAND, 5 );

	m_button20 = new wxButton( this, wxID_ANY, wxT("Cancelar Venta"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerVentasBottons->Add( m_button20, 0, wxALL|wxALIGN_BOTTOM|wxEXPAND, 5 );

	m_btnVerDetalle = new wxButton( this, wxID_ANY, wxT("Ver Detalle"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerVentasBottons->Add( m_btnVerDetalle, 0, wxALL, 5 );

	m_button21 = new wxButton( this, wxID_ANY, wxT("Ver Balance"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerVentasBottons->Add( m_button21, 0, wxALL|wxALIGN_BOTTOM|wxEXPAND, 5 );


	bSizerVentasRoot->Add( bSizerVentasBottons, 0, wxALIGN_RIGHT, 5 );


	this->SetSizer( bSizerVentasRoot );
	this->Layout();

	// Connect Events
	m_button18->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelVentas::OnFiltrar ), NULL, this );
	m_btnFiltrar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelVentas::OnFiltrar ), NULL, this );
	m_button19->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelVentas::RegVenta ), NULL, this );
	m_button20->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelVentas::CancVenta ), NULL, this );
	m_button21->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelVentas::VerBal ), NULL, this );
}

PanelVentas::~PanelVentas()
{
	// Disconnect Events
	m_button18->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelVentas::OnFiltrar ), NULL, this );
	m_btnFiltrar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelVentas::OnFiltrar ), NULL, this );
	m_button19->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelVentas::RegVenta ), NULL, this );
	m_button20->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelVentas::CancVenta ), NULL, this );
	m_button21->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelVentas::VerBal ), NULL, this );

}

PanelEmpleados::PanelEmpleados( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style, const wxString& name ) : wxPanel( parent, id, pos, size, style, name )
{
	wxBoxSizer* bSizerVentasRoot;
	bSizerVentasRoot = new wxBoxSizer( wxVERTICAL );

	m_grillavendedor = new wxGrid( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_grillavendedor->CreateGrid( 0, 4 );
	m_grillavendedor->EnableEditing( true );
	m_grillavendedor->EnableGridLines( true );
	m_grillavendedor->EnableDragGridSize( false );
	m_grillavendedor->SetMargins( 0, 0 );

	// Columns
	m_grillavendedor->SetColSize( 0, 117 );
	m_grillavendedor->SetColSize( 1, 121 );
	m_grillavendedor->SetColSize( 2, 130 );
	m_grillavendedor->SetColSize( 3, 113 );
	m_grillavendedor->EnableDragColMove( false );
	m_grillavendedor->EnableDragColSize( true );
	m_grillavendedor->SetColLabelValue( 0, wxT("Nombre") );
	m_grillavendedor->SetColLabelValue( 1, wxT("Apellido") );
	m_grillavendedor->SetColLabelValue( 2, wxT("Correo") );
	m_grillavendedor->SetColLabelValue( 3, wxT("Telefono") );
	m_grillavendedor->SetColLabelValue( 4, wxEmptyString );
	m_grillavendedor->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_grillavendedor->EnableDragRowSize( true );
	m_grillavendedor->SetRowLabelSize( 0 );
	m_grillavendedor->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_grillavendedor->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	bSizerVentasRoot->Add( m_grillavendedor, 1, wxALL|wxEXPAND, 5 );

	wxBoxSizer* bSizer44;
	bSizer44 = new wxBoxSizer( wxHORIZONTAL );

	m_btnEliminar = new wxButton( this, wxID_ANY, wxT("Eliminar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer44->Add( m_btnEliminar, 0, wxALL|wxALIGN_BOTTOM, 5 );


	bSizerVentasRoot->Add( bSizer44, 0, wxALIGN_RIGHT, 5 );


	this->SetSizer( bSizerVentasRoot );
	this->Layout();

	// Connect Events
	m_btnEliminar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelEmpleados::OnEliminar ), NULL, this );
}

PanelEmpleados::~PanelEmpleados()
{
	// Disconnect Events
	m_btnEliminar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PanelEmpleados::OnEliminar ), NULL, this );

}

PerfilDialog::PerfilDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer42;
	bSizer42 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer43;
	bSizer43 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText24 = new wxStaticText( this, wxID_ANY, wxT("Telefono:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText24->Wrap( -1 );
	bSizer43->Add( m_staticText24, 1, wxALL, 5 );

	m_nuevoTel = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer43->Add( m_nuevoTel, 0, wxALL, 5 );


	bSizer42->Add( bSizer43, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer431;
	bSizer431 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText241 = new wxStaticText( this, wxID_ANY, wxT("Nueva Contraseña:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText241->Wrap( -1 );
	bSizer431->Add( m_staticText241, 1, wxALL, 5 );

	m_nuevaContra = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer431->Add( m_nuevaContra, 0, wxALL, 5 );


	bSizer42->Add( bSizer431, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer4311;
	bSizer4311 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText2411 = new wxStaticText( this, wxID_ANY, wxT("Nuevo Correo:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText2411->Wrap( -1 );
	bSizer4311->Add( m_staticText2411, 1, wxALL, 5 );

	m_nuevoCorreo = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer4311->Add( m_nuevoCorreo, 0, wxALL, 5 );


	bSizer42->Add( bSizer4311, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer47;
	bSizer47 = new wxBoxSizer( wxHORIZONTAL );

	m_guardar = new wxButton( this, wxID_ANY, wxT("Guardar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer47->Add( m_guardar, 0, wxALL, 5 );

	m_cancelar = new wxButton( this, wxID_ANY, wxT("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer47->Add( m_cancelar, 0, wxALL, 5 );


	bSizer42->Add( bSizer47, 0, wxALIGN_CENTER_HORIZONTAL, 5 );


	this->SetSizer( bSizer42 );
	this->Layout();
	bSizer42->Fit( this );

	this->Centre( wxBOTH );

	// Connect Events
	m_guardar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PerfilDialog::OnGuardar ), NULL, this );
	m_cancelar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PerfilDialog::OnCancelar ), NULL, this );
}

PerfilDialog::~PerfilDialog()
{
	// Disconnect Events
	m_guardar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PerfilDialog::OnGuardar ), NULL, this );
	m_cancelar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( PerfilDialog::OnCancelar ), NULL, this );

}

AgorMdDialog::AgorMdDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer21;
	bSizer21 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer221;
	bSizer221 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText111 = new wxStaticText( this, wxID_ANY, wxT("Codigo"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText111->Wrap( -1 );
	bSizer221->Add( m_staticText111, 0, wxALL, 5 );

	m_cod = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer221->Add( m_cod, 0, wxALL, 5 );


	bSizer21->Add( bSizer221, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer22;
	bSizer22 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText11 = new wxStaticText( this, wxID_ANY, wxT("Proveedor"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText11->Wrap( -1 );
	bSizer22->Add( m_staticText11, 0, wxALL, 5 );

	m_proveedor = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer22->Add( m_proveedor, 0, wxALL, 5 );


	bSizer21->Add( bSizer22, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer84;
	bSizer84 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText71 = new wxStaticText( this, wxID_ANY, wxT("DNI:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText71->Wrap( -1 );
	bSizer84->Add( m_staticText71, 0, wxALL, 5 );

	m_cuilProv = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer84->Add( m_cuilProv, 0, wxALL, 5 );


	bSizer21->Add( bSizer84, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer23;
	bSizer23 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText14 = new wxStaticText( this, wxID_ANY, wxT("Tipo"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText14->Wrap( -1 );
	bSizer23->Add( m_staticText14, 0, wxALL, 5 );

	m_tipo = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer23->Add( m_tipo, 0, wxALL, 5 );


	bSizer21->Add( bSizer23, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer24;
	bSizer24 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText13 = new wxStaticText( this, wxID_ANY, wxT("Modelo"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText13->Wrap( -1 );
	bSizer24->Add( m_staticText13, 0, wxALL, 5 );

	m_mod = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer24->Add( m_mod, 0, wxALL, 5 );


	bSizer21->Add( bSizer24, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer25;
	bSizer25 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText12 = new wxStaticText( this, wxID_ANY, wxT("Color"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText12->Wrap( -1 );
	bSizer25->Add( m_staticText12, 0, wxALL, 5 );

	m_color = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer25->Add( m_color, 0, wxALL, 5 );


	bSizer21->Add( bSizer25, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer251;
	bSizer251 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText121 = new wxStaticText( this, wxID_ANY, wxT("Precio"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText121->Wrap( -1 );
	bSizer251->Add( m_staticText121, 0, wxALL, 5 );

	m_precio = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer251->Add( m_precio, 0, wxALL, 5 );


	bSizer21->Add( bSizer251, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer252;
	bSizer252 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText122 = new wxStaticText( this, wxID_ANY, wxT("Costo"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText122->Wrap( -1 );
	bSizer252->Add( m_staticText122, 0, wxALL, 5 );

	m_costo = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer252->Add( m_costo, 0, wxALL, 5 );


	bSizer21->Add( bSizer252, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer253;
	bSizer253 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText123 = new wxStaticText( this, wxID_ANY, wxT("Talle"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText123->Wrap( -1 );
	bSizer253->Add( m_staticText123, 0, wxALL, 5 );

	m_talle = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	#ifdef __WXGTK__
	if ( !m_talle->HasFlag( wxTE_MULTILINE ) )
	{
	m_talle->SetMaxLength( 10 );
	}
	#else
	m_talle->SetMaxLength( 10 );
	#endif
	bSizer253->Add( m_talle, 0, wxALL, 5 );


	bSizer21->Add( bSizer253, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer254;
	bSizer254 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText124 = new wxStaticText( this, wxID_ANY, wxT("Cant"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText124->Wrap( -1 );
	bSizer254->Add( m_staticText124, 0, wxALL, 5 );

	m_cant = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer254->Add( m_cant, 0, wxALL, 5 );


	bSizer21->Add( bSizer254, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer2541;
	bSizer2541 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText1241 = new wxStaticText( this, wxID_ANY, wxT("Stock Minimo"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText1241->Wrap( -1 );
	bSizer2541->Add( m_staticText1241, 0, wxALL, 5 );

	m_stockmin = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2541->Add( m_stockmin, 0, wxALL, 5 );


	bSizer21->Add( bSizer2541, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer2542;
	bSizer2542 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText1242 = new wxStaticText( this, wxID_ANY, wxT("Stock Maximo"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText1242->Wrap( -1 );
	bSizer2542->Add( m_staticText1242, 0, wxALL, 5 );

	m_stockmax = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2542->Add( m_stockmax, 0, wxALL, 5 );


	bSizer21->Add( bSizer2542, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer36;
	bSizer36 = new wxBoxSizer( wxHORIZONTAL );

	m_button22 = new wxButton( this, wxID_ANY, wxT("Guardar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer36->Add( m_button22, 0, wxALL, 5 );

	m_button23 = new wxButton( this, wxID_ANY, wxT("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer36->Add( m_button23, 0, wxALL, 5 );


	bSizer21->Add( bSizer36, 1, wxEXPAND, 5 );


	this->SetSizer( bSizer21 );
	this->Layout();
	bSizer21->Fit( this );

	this->Centre( wxBOTH );

	// Connect Events
	m_cod->Connect( wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( AgorMdDialog::OnTextCod ), NULL, this );
	m_proveedor->Connect( wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( AgorMdDialog::OnProveedorChanged ), NULL, this );
	m_button22->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( AgorMdDialog::ClickAceptar ), NULL, this );
	m_button23->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( AgorMdDialog::ClickCancelar ), NULL, this );
}

AgorMdDialog::~AgorMdDialog()
{
	// Disconnect Events
	m_cod->Disconnect( wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( AgorMdDialog::OnTextCod ), NULL, this );
	m_proveedor->Disconnect( wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( AgorMdDialog::OnProveedorChanged ), NULL, this );
	m_button22->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( AgorMdDialog::ClickAceptar ), NULL, this );
	m_button23->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( AgorMdDialog::ClickCancelar ), NULL, this );

}

ModificarEntidadDialog::ModificarEntidadDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer89;
	bSizer89 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer90;
	bSizer90 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText74 = new wxStaticText( this, wxID_ANY, wxT("Limite de credito"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText74->Wrap( -1 );
	bSizer90->Add( m_staticText74, 0, wxALL, 5 );

	m_textCtrl32 = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer90->Add( m_textCtrl32, 0, wxALL, 5 );


	bSizer89->Add( bSizer90, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer901;
	bSizer901 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText741 = new wxStaticText( this, wxID_ANY, wxT("Nombre"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText741->Wrap( -1 );
	bSizer901->Add( m_staticText741, 0, wxALL, 5 );

	m_textCtrl321 = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer901->Add( m_textCtrl321, 0, wxALL, 5 );


	bSizer89->Add( bSizer901, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer902;
	bSizer902 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText742 = new wxStaticText( this, wxID_ANY, wxT("Condicion de pago"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText742->Wrap( -1 );
	bSizer902->Add( m_staticText742, 0, wxALL, 5 );

	m_textCtrl322 = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer902->Add( m_textCtrl322, 0, wxALL, 5 );

	m_staticText77 = new wxStaticText( this, wxID_ANY, wxT("dias"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText77->Wrap( -1 );
	bSizer902->Add( m_staticText77, 0, wxALL, 5 );


	bSizer89->Add( bSizer902, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer903;
	bSizer903 = new wxBoxSizer( wxHORIZONTAL );

	m_aceptar = new wxButton( this, wxID_ANY, wxT("Aceptar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer903->Add( m_aceptar, 1, wxALL|wxALIGN_BOTTOM, 5 );


	bSizer89->Add( bSizer903, 1, wxEXPAND|wxALIGN_CENTER_HORIZONTAL, 5 );


	this->SetSizer( bSizer89 );
	this->Layout();
	bSizer89->Fit( this );

	this->Centre( wxBOTH );

	// Connect Events
	m_aceptar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ModificarEntidadDialog::onAceptar ), NULL, this );
}

ModificarEntidadDialog::~ModificarEntidadDialog()
{
	// Disconnect Events
	m_aceptar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ModificarEntidadDialog::onAceptar ), NULL, this );

}

AgregarPagoDialog::AgregarPagoDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer85;
	bSizer85 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer86;
	bSizer86 = new wxBoxSizer( wxVERTICAL );

	m_fechatext = new wxStaticText( this, wxID_ANY, wxT("Fecha"), wxDefaultPosition, wxDefaultSize, 0 );
	m_fechatext->Wrap( -1 );
	bSizer86->Add( m_fechatext, 0, wxALL, 5 );


	bSizer85->Add( bSizer86, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer87;
	bSizer87 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText76 = new wxStaticText( this, wxID_ANY, wxT("Aporte"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText76->Wrap( -1 );
	bSizer87->Add( m_staticText76, 0, wxALL, 5 );

	m_textCtrl34 = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer87->Add( m_textCtrl34, 0, wxALL, 5 );


	bSizer85->Add( bSizer87, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer88;
	bSizer88 = new wxBoxSizer( wxHORIZONTAL );

	m_button50 = new wxButton( this, wxID_ANY, wxT("Aceptar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer88->Add( m_button50, 0, wxALL, 5 );

	m_button51 = new wxButton( this, wxID_ANY, wxT("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer88->Add( m_button51, 0, wxALL, 5 );


	bSizer85->Add( bSizer88, 1, wxEXPAND, 5 );


	this->SetSizer( bSizer85 );
	this->Layout();
	bSizer85->Fit( this );

	this->Centre( wxBOTH );

	// Connect Events
	m_button50->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( AgregarPagoDialog::OnAceptar ), NULL, this );
	m_button51->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( AgregarPagoDialog::OnCancelar ), NULL, this );
}

AgregarPagoDialog::~AgregarPagoDialog()
{
	// Disconnect Events
	m_button50->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( AgregarPagoDialog::OnAceptar ), NULL, this );
	m_button51->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( AgregarPagoDialog::OnCancelar ), NULL, this );

}

RegVDialog::RegVDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer56;
	bSizer56 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer57;
	bSizer57 = new wxBoxSizer( wxHORIZONTAL );

	m_staticTextVenta = new wxStaticText( this, wxID_ANY, wxT("Venta N° "), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextVenta->Wrap( -1 );
	bSizer57->Add( m_staticTextVenta, 1, wxALL, 5 );


	bSizer56->Add( bSizer57, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer58;
	bSizer58 = new wxBoxSizer( wxVERTICAL );

	m_grillaventas = new wxGrid( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_grillaventas->CreateGrid( 0, 8 );
	m_grillaventas->EnableEditing( true );
	m_grillaventas->EnableGridLines( true );
	m_grillaventas->EnableDragGridSize( false );
	m_grillaventas->SetMargins( 0, 0 );

	// Columns
	m_grillaventas->SetColSize( 0, 80 );
	m_grillaventas->SetColSize( 1, 132 );
	m_grillaventas->SetColSize( 2, 80 );
	m_grillaventas->SetColSize( 3, 80 );
	m_grillaventas->SetColSize( 4, 94 );
	m_grillaventas->SetColSize( 5, 80 );
	m_grillaventas->EnableDragColMove( false );
	m_grillaventas->EnableDragColSize( true );
	m_grillaventas->SetColLabelValue( 0, wxT("ID") );
	m_grillaventas->SetColLabelValue( 1, wxT("Producto") );
	m_grillaventas->SetColLabelValue( 2, wxT("Precio Unit.") );
	m_grillaventas->SetColLabelValue( 3, wxT("Cantidad") );
	m_grillaventas->SetColLabelValue( 4, wxT("Subtotal") );
	m_grillaventas->SetColLabelValue( 5, wxT("Color") );
	m_grillaventas->SetColLabelValue( 6, wxT("Talle") );
	m_grillaventas->SetColLabelValue( 7, wxT("Eliminar ") );
	m_grillaventas->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_grillaventas->EnableDragRowSize( true );
	m_grillaventas->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_grillaventas->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	m_grillaventas->SetMinSize( wxSize( -1,100 ) );

	bSizer58->Add( m_grillaventas, 1, wxALL, 5 );


	bSizer56->Add( bSizer58, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer60;
	bSizer60 = new wxBoxSizer( wxVERTICAL );

	m_btnAgregar = new wxButton( this, wxID_ANY, wxT("Agregar producto"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer60->Add( m_btnAgregar, 0, wxALL, 5 );


	bSizer56->Add( bSizer60, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer61;
	bSizer61 = new wxBoxSizer( wxHORIZONTAL );

	m_lblPago = new wxStaticText( this, wxID_ANY, wxT("Metodo De Pago:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblPago->Wrap( -1 );
	bSizer61->Add( m_lblPago, 0, wxALL, 5 );

	wxString m_choicePagoChoices[] = { wxT("Efectivo"), wxT("Transferencia"), wxT("Debito"), wxT("Credito 1P"), wxT("Credito 3P"), wxT("Credito 6P"), wxT("Credito 12P"), wxT("Cheque"), wxT("Cuenta corriente"), wxT("Otros") };
	int m_choicePagoNChoices = sizeof( m_choicePagoChoices ) / sizeof( wxString );
	m_choicePago = new wxChoice( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choicePagoNChoices, m_choicePagoChoices, 0 );
	m_choicePago->SetSelection( 0 );
	bSizer61->Add( m_choicePago, 0, wxALL, 5 );

	m_txtOtroMetodo = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer61->Add( m_txtOtroMetodo, 0, wxALL, 5 );


	bSizer56->Add( bSizer61, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer62;
	bSizer62 = new wxBoxSizer( wxHORIZONTAL );

	m_lblFecha = new wxStaticText( this, wxID_ANY, wxT("Fecha:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblFecha->Wrap( -1 );
	bSizer62->Add( m_lblFecha, 0, wxALL, 5 );

	m_datePickerVenta = new wxDatePickerCtrl( this, wxID_ANY, wxDefaultDateTime, wxDefaultPosition, wxSize( 100,25 ), wxDP_DROPDOWN );
	bSizer62->Add( m_datePickerVenta, 0, wxALL, 5 );


	bSizer56->Add( bSizer62, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer63;
	bSizer63 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText48 = new wxStaticText( this, wxID_ANY, wxT("Subtotal:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText48->Wrap( -1 );
	bSizer63->Add( m_staticText48, 0, wxALL, 5 );

	m_lblSubtotalVal = new wxStaticText( this, wxID_ANY, wxT("$ 0.00"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblSubtotalVal->Wrap( -1 );
	bSizer63->Add( m_lblSubtotalVal, 0, wxALL, 5 );


	bSizer56->Add( bSizer63, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer64;
	bSizer64 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText50 = new wxStaticText( this, wxID_ANY, wxT("Descuento/Aumento:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText50->Wrap( -1 );
	bSizer64->Add( m_staticText50, 0, wxALL, 5 );

	wxString m_choiceAjusteChoices[] = { wxT("Ninguno"), wxT("Descuento (%)"), wxT("Aumento (%)") };
	int m_choiceAjusteNChoices = sizeof( m_choiceAjusteChoices ) / sizeof( wxString );
	m_choiceAjuste = new wxChoice( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceAjusteNChoices, m_choiceAjusteChoices, 0 );
	m_choiceAjuste->SetSelection( 0 );
	bSizer64->Add( m_choiceAjuste, 0, wxALL, 5 );

	m_spinAjusteVal = new wxSpinCtrlDouble( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 0, 100, 0, 1 );
	m_spinAjusteVal->SetDigits( 0 );
	bSizer64->Add( m_spinAjusteVal, 0, wxALL, 5 );


	bSizer56->Add( bSizer64, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer65;
	bSizer65 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText51 = new wxStaticText( this, wxID_ANY, wxT("TOTAL FINAL:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText51->Wrap( -1 );
	bSizer65->Add( m_staticText51, 0, wxALL, 5 );

	m_lblTotalFinalVal = new wxStaticText( this, wxID_ANY, wxT("$ 0.00"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblTotalFinalVal->Wrap( -1 );
	bSizer65->Add( m_lblTotalFinalVal, 0, wxALL, 5 );


	bSizer56->Add( bSizer65, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer66;
	bSizer66 = new wxBoxSizer( wxHORIZONTAL );

	m_button23 = new wxButton( this, wxID_ANY, wxT("Guardar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer66->Add( m_button23, 0, wxALL, 5 );

	m_button24 = new wxButton( this, wxID_ANY, wxT("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer66->Add( m_button24, 0, wxALL, 5 );


	bSizer56->Add( bSizer66, 0, wxEXPAND, 5 );


	this->SetSizer( bSizer56 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_btnAgregar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( RegVDialog::OnBtnAgregar ), NULL, this );
	m_choicePago->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( RegVDialog::OnCambioMetodoPago ), NULL, this );
	m_choiceAjuste->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( RegVDialog::OnCambioAjuste ), NULL, this );
	m_spinAjusteVal->Connect( wxEVT_COMMAND_SPINCTRLDOUBLE_UPDATED, wxSpinDoubleEventHandler( RegVDialog::OnCambioAjusteVal ), NULL, this );
	m_button23->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( RegVDialog::OnBotonGuardar ), NULL, this );
	m_button24->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( RegVDialog::OnBotonCancelar ), NULL, this );
}

RegVDialog::~RegVDialog()
{
	// Disconnect Events
	m_btnAgregar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( RegVDialog::OnBtnAgregar ), NULL, this );
	m_choicePago->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( RegVDialog::OnCambioMetodoPago ), NULL, this );
	m_choiceAjuste->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( RegVDialog::OnCambioAjuste ), NULL, this );
	m_spinAjusteVal->Disconnect( wxEVT_COMMAND_SPINCTRLDOUBLE_UPDATED, wxSpinDoubleEventHandler( RegVDialog::OnCambioAjusteVal ), NULL, this );
	m_button23->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( RegVDialog::OnBotonGuardar ), NULL, this );
	m_button24->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( RegVDialog::OnBotonCancelar ), NULL, this );

}

BusqDialog::BusqDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer67;
	bSizer67 = new wxBoxSizer( wxVERTICAL );

	m_staticText53 = new wxStaticText( this, wxID_ANY, wxT("Buscar por codigo (opcional):"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText53->Wrap( -1 );
	bSizer67->Add( m_staticText53, 0, wxALL, 5 );

	wxBoxSizer* bSizer68;
	bSizer68 = new wxBoxSizer( wxHORIZONTAL );

	m_txtCodigo = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer68->Add( m_txtCodigo, 0, wxALL, 5 );

	m_btnBuscar = new wxButton( this, wxID_ANY, wxT("Buscar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer68->Add( m_btnBuscar, 0, wxALL, 5 );


	bSizer67->Add( bSizer68, 0, wxEXPAND, 5 );

	m_staticText54 = new wxStaticText( this, wxID_ANY, wxT("Seleccionar Producto"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText54->Wrap( -1 );
	bSizer67->Add( m_staticText54, 0, wxALL, 5 );

	wxArrayString m_choiceProductoChoices;
	m_choiceProducto = new wxChoice( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceProductoChoices, 0 );
	m_choiceProducto->SetSelection( 0 );
	bSizer67->Add( m_choiceProducto, 0, wxALL, 5 );

	m_staticline2 = new wxStaticLine( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
	bSizer67->Add( m_staticline2, 0, wxEXPAND | wxALL, 5 );

	m_lblPrecio = new wxStaticText( this, wxID_ANY, wxT("Precio: $ 0.00"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblPrecio->Wrap( -1 );
	bSizer67->Add( m_lblPrecio, 0, wxALL, 5 );

	m_lblStock = new wxStaticText( this, wxID_ANY, wxT("Stock Disponible: -"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblStock->Wrap( -1 );
	bSizer67->Add( m_lblStock, 0, wxALL, 5 );

	m_lblEtiquetaCant = new wxStaticText( this, wxID_ANY, wxT("Cantidad:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblEtiquetaCant->Wrap( -1 );
	bSizer67->Add( m_lblEtiquetaCant, 0, wxALL, 5 );

	m_spinCantidad = new wxSpinCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 1, 100000, 0 );
	bSizer67->Add( m_spinCantidad, 0, wxALL, 5 );

	wxBoxSizer* bSizer69;
	bSizer69 = new wxBoxSizer( wxHORIZONTAL );

	m_button26 = new wxButton( this, wxID_ANY, wxT("Agregar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer69->Add( m_button26, 0, wxALL, 5 );

	m_button27 = new wxButton( this, wxID_CANCEL, wxT("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer69->Add( m_button27, 0, wxALL, 5 );


	bSizer67->Add( bSizer69, 0, wxEXPAND, 5 );


	this->SetSizer( bSizer67 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_txtCodigo->Connect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( BusqDialog::OnBusqCodigo ), NULL, this );
	m_btnBuscar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( BusqDialog::OnBtnBuscar ), NULL, this );
	m_choiceProducto->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( BusqDialog::OnCambioProducto ), NULL, this );
	m_button26->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( BusqDialog::OnAceptar ), NULL, this );
}

BusqDialog::~BusqDialog()
{
	// Disconnect Events
	m_txtCodigo->Disconnect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( BusqDialog::OnBusqCodigo ), NULL, this );
	m_btnBuscar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( BusqDialog::OnBtnBuscar ), NULL, this );
	m_choiceProducto->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( BusqDialog::OnCambioProducto ), NULL, this );
	m_button26->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( BusqDialog::OnAceptar ), NULL, this );

}

CuentaCorrienteDialog::CuentaCorrienteDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer70;
	bSizer70 = new wxBoxSizer( wxVERTICAL );

	m_staticText58 = new wxStaticText( this, wxID_ANY, wxT("CUENTA CORRIENTE"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText58->Wrap( -1 );
	bSizer70->Add( m_staticText58, 0, wxALL, 5 );

	wxBoxSizer* bSizer71;
	bSizer71 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText59 = new wxStaticText( this, wxID_ANY, wxT("Cliente:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText59->Wrap( -1 );
	bSizer71->Add( m_staticText59, 0, wxALL, 5 );

	m_txtCliente = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer71->Add( m_txtCliente, 0, wxALL, 5 );


	bSizer70->Add( bSizer71, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer72;
	bSizer72 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText60 = new wxStaticText( this, wxID_ANY, wxT("DNI:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText60->Wrap( -1 );
	bSizer72->Add( m_staticText60, 0, wxALL, 5 );

	m_txtCuit = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer72->Add( m_txtCuit, 0, wxALL, 5 );


	bSizer70->Add( bSizer72, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer73;
	bSizer73 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText61 = new wxStaticText( this, wxID_ANY, wxT("Condición de Pago:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText61->Wrap( -1 );
	bSizer73->Add( m_staticText61, 0, wxALL, 5 );

	m_txtCondicion = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer73->Add( m_txtCondicion, 0, wxALL, 5 );


	bSizer70->Add( bSizer73, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer74;
	bSizer74 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText62 = new wxStaticText( this, wxID_ANY, wxT("Fecha de Vencimiento:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText62->Wrap( -1 );
	bSizer74->Add( m_staticText62, 0, wxALL, 5 );

	m_dateVencimiento = new wxDatePickerCtrl( this, wxID_ANY, wxDefaultDateTime, wxDefaultPosition, wxDefaultSize, wxDP_DROPDOWN );
	bSizer74->Add( m_dateVencimiento, 0, wxALL, 5 );


	bSizer70->Add( bSizer74, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer75;
	bSizer75 = new wxBoxSizer( wxHORIZONTAL );

	m_button28 = new wxButton( this, wxID_ANY, wxT("Guardar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer75->Add( m_button28, 0, wxALL, 5 );

	m_button29 = new wxButton( this, wxID_CANCEL, wxT("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer75->Add( m_button29, 0, wxALL, 5 );


	bSizer70->Add( bSizer75, 0, wxEXPAND, 5 );


	this->SetSizer( bSizer70 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_button28->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( CuentaCorrienteDialog::OnAceptar ), NULL, this );
}

CuentaCorrienteDialog::~CuentaCorrienteDialog()
{
	// Disconnect Events
	m_button28->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( CuentaCorrienteDialog::OnAceptar ), NULL, this );

}

DetalleVentaBase::DetalleVentaBase( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer76;
	bSizer76 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer77;
	bSizer77 = new wxBoxSizer( wxVERTICAL );

	m_lblNumVenta = new wxStaticText( this, wxID_ANY, wxT("N° de Venta:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblNumVenta->Wrap( -1 );
	bSizer77->Add( m_lblNumVenta, 0, wxALL, 5 );


	bSizer76->Add( bSizer77, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer78;
	bSizer78 = new wxBoxSizer( wxVERTICAL );

	m_lblFecha = new wxStaticText( this, wxID_ANY, wxT("Fecha:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblFecha->Wrap( -1 );
	bSizer78->Add( m_lblFecha, 0, wxALL, 5 );


	bSizer76->Add( bSizer78, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer79;
	bSizer79 = new wxBoxSizer( wxVERTICAL );

	m_lblVendedor = new wxStaticText( this, wxID_ANY, wxT("Vendedor:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblVendedor->Wrap( -1 );
	bSizer79->Add( m_lblVendedor, 0, wxALL, 5 );


	bSizer76->Add( bSizer79, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer80;
	bSizer80 = new wxBoxSizer( wxVERTICAL );

	m_lblPago = new wxStaticText( this, wxID_ANY, wxT("Método de Pago:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblPago->Wrap( -1 );
	bSizer80->Add( m_lblPago, 0, wxALL, 5 );


	bSizer76->Add( bSizer80, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer81;
	bSizer81 = new wxBoxSizer( wxVERTICAL );

	m_staticText67 = new wxStaticText( this, wxID_ANY, wxT("Articulos:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText67->Wrap( -1 );
	bSizer81->Add( m_staticText67, 0, wxALL, 5 );

	m_gridDetalle = new wxGrid( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_gridDetalle->CreateGrid( 0, 5 );
	m_gridDetalle->EnableEditing( true );
	m_gridDetalle->EnableGridLines( true );
	m_gridDetalle->EnableDragGridSize( false );
	m_gridDetalle->SetMargins( 0, 0 );

	// Columns
	m_gridDetalle->SetColSize( 0, 80 );
	m_gridDetalle->SetColSize( 1, 132 );
	m_gridDetalle->SetColSize( 2, 80 );
	m_gridDetalle->SetColSize( 3, 80 );
	m_gridDetalle->SetColSize( 4, 94 );
	m_gridDetalle->SetColSize( 5, 80 );
	m_gridDetalle->EnableDragColMove( false );
	m_gridDetalle->EnableDragColSize( true );
	m_gridDetalle->SetColLabelValue( 0, wxT("Codigo") );
	m_gridDetalle->SetColLabelValue( 1, wxT("Descripcion") );
	m_gridDetalle->SetColLabelValue( 2, wxT("Precio Unit.") );
	m_gridDetalle->SetColLabelValue( 3, wxT("Cantidad") );
	m_gridDetalle->SetColLabelValue( 4, wxT("Subtotal") );
	m_gridDetalle->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_gridDetalle->EnableDragRowSize( true );
	m_gridDetalle->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_gridDetalle->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	m_gridDetalle->SetMinSize( wxSize( -1,100 ) );

	bSizer81->Add( m_gridDetalle, 0, wxALL, 5 );


	bSizer76->Add( bSizer81, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer82;
	bSizer82 = new wxBoxSizer( wxVERTICAL );

	m_subt = new wxStaticText( this, wxID_ANY, wxT("Subtotal:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_subt->Wrap( -1 );
	bSizer82->Add( m_subt, 0, wxALL, 5 );

	m_descau = new wxStaticText( this, wxID_ANY, wxT("Descuento/Aumento aplicado:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_descau->Wrap( -1 );
	bSizer82->Add( m_descau, 0, wxALL, 5 );

	m_totaal = new wxStaticText( this, wxID_ANY, wxT("Total Final:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_totaal->Wrap( -1 );
	bSizer82->Add( m_totaal, 0, wxALL, 5 );

	m_ganancia = new wxStaticText( this, wxID_ANY, wxT("Ganancia Neta:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_ganancia->Wrap( -1 );
	bSizer82->Add( m_ganancia, 0, wxALL, 5 );


	bSizer76->Add( bSizer82, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer83;
	bSizer83 = new wxBoxSizer( wxVERTICAL );

	m_staticline3 = new wxStaticLine( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
	bSizer83->Add( m_staticline3, 0, wxEXPAND | wxALL, 5 );

	m_btnCerrar = new wxButton( this, wxID_ANY, wxT("Cerrar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer83->Add( m_btnCerrar, 0, wxALL, 5 );


	bSizer76->Add( bSizer83, 0, wxEXPAND, 5 );


	this->SetSizer( bSizer76 );
	this->Layout();

	this->Centre( wxBOTH );
}

DetalleVentaBase::~DetalleVentaBase()
{
}

VerPrDialog::VerPrDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer49;
	bSizer49 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer69;
	bSizer69 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer62;
	bSizer62 = new wxBoxSizer( wxHORIZONTAL );

	m_staticcod = new wxStaticText( this, wxID_ANY, wxT("Codigo"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticcod->Wrap( -1 );
	bSizer62->Add( m_staticcod, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer62->Add( 20, 0, 1, wxALIGN_CENTER_VERTICAL, 5 );

	m_statictipo = new wxStaticText( this, wxID_ANY, wxT("Tipo"), wxDefaultPosition, wxDefaultSize, 0 );
	m_statictipo->Wrap( -1 );
	bSizer62->Add( m_statictipo, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer62->Add( 20, 0, 1, wxEXPAND, 5 );

	m_staticmod = new wxStaticText( this, wxID_ANY, wxT("Modelo"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticmod->Wrap( -1 );
	bSizer62->Add( m_staticmod, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer62->Add( 20, 0, 1, wxEXPAND, 5 );


	bSizer69->Add( bSizer62, 1, wxALIGN_CENTER_HORIZONTAL|wxEXPAND, 5 );

	wxBoxSizer* bSizer621;
	bSizer621 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText331 = new wxStaticText( this, wxID_ANY, wxT("Color/es:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText331->Wrap( -1 );
	bSizer621->Add( m_staticText331, 0, wxALL, 5 );

	wxArrayString m_choiceColorChoices;
	m_choiceColor = new wxChoice( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceColorChoices, 0 );
	m_choiceColor->SetSelection( 0 );
	m_choiceColor->SetMinSize( wxSize( 120,-1 ) );

	bSizer621->Add( m_choiceColor, 0, wxALL, 5 );


	bSizer621->Add( 20, 0, 1, wxALIGN_CENTER_VERTICAL, 5 );

	m_staticprecio = new wxStaticText( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	m_staticprecio->Wrap( -1 );
	bSizer621->Add( m_staticprecio, 0, wxALL, 5 );


	bSizer621->Add( 20, 0, 1, wxEXPAND, 5 );

	m_staticcosto = new wxStaticText( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	m_staticcosto->Wrap( -1 );
	bSizer621->Add( m_staticcosto, 0, wxALL, 5 );


	bSizer621->Add( 20, 0, 1, wxEXPAND, 5 );


	bSizer69->Add( bSizer621, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer70;
	bSizer70 = new wxBoxSizer( wxHORIZONTAL );

	m_staticText3311 = new wxStaticText( this, wxID_ANY, wxT("Talle/s:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText3311->Wrap( -1 );
	bSizer70->Add( m_staticText3311, 0, wxALL, 5 );

	wxArrayString m_choiceTalleChoices;
	m_choiceTalle = new wxChoice( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceTalleChoices, 0 );
	m_choiceTalle->SetSelection( 0 );
	m_choiceTalle->SetMinSize( wxSize( 50,-1 ) );

	bSizer70->Add( m_choiceTalle, 0, wxALL, 5 );


	bSizer70->Add( 20, 0, 1, wxEXPAND, 5 );

	m_staticcant = new wxStaticText( this, wxID_ANY, wxT("Cant"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticcant->Wrap( -1 );
	bSizer70->Add( m_staticcant, 1, wxALL, 5 );


	bSizer70->Add( 20, 0, 0, 0, 5 );

	m_staticpro = new wxStaticText( this, wxID_ANY, wxT("Proveedor"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticpro->Wrap( -1 );
	bSizer70->Add( m_staticpro, 1, wxALL, 5 );


	bSizer69->Add( bSizer70, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer6211;
	bSizer6211 = new wxBoxSizer( wxHORIZONTAL );

	m_staticstockmin = new wxStaticText( this, wxID_ANY, wxT("Stock Min"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticstockmin->Wrap( -1 );
	bSizer6211->Add( m_staticstockmin, 0, wxALL, 5 );


	bSizer6211->Add( 20, 0, 1, wxEXPAND, 5 );

	m_staticstockmax = new wxStaticText( this, wxID_ANY, wxT("Stock Max"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticstockmax->Wrap( -1 );
	bSizer6211->Add( m_staticstockmax, 0, wxALL, 5 );


	bSizer6211->Add( 20, 0, 1, wxEXPAND, 5 );

	m_button21 = new wxButton( this, wxID_ANY, wxT("Modificar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer6211->Add( m_button21, 0, wxALL|wxALIGN_BOTTOM, 5 );

	m_button17 = new wxButton( this, wxID_ANY, wxT("Eliminar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer6211->Add( m_button17, 0, wxALL|wxALIGN_BOTTOM, 5 );


	bSizer69->Add( bSizer6211, 1, wxEXPAND, 5 );


	bSizer49->Add( bSizer69, 1, wxEXPAND, 5 );

	m_staticline1 = new wxStaticLine( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
	bSizer49->Add( m_staticline1, 0, wxEXPAND | wxALL, 5 );

	wxBoxSizer* bSizer71;
	bSizer71 = new wxBoxSizer( wxVERTICAL );

	m_staticText86 = new wxStaticText( this, wxID_ANY, wxT("MOVIMIENTOS"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText86->Wrap( -1 );
	bSizer71->Add( m_staticText86, 0, wxALL, 5 );

	m_grillamov = new wxGrid( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_grillamov->CreateGrid( 0, 6 );
	m_grillamov->EnableEditing( false );
	m_grillamov->EnableGridLines( true );
	m_grillamov->EnableDragGridSize( false );
	m_grillamov->SetMargins( 0, 0 );

	// Columns
	m_grillamov->SetColSize( 0, 90 );
	m_grillamov->SetColSize( 1, 90 );
	m_grillamov->SetColSize( 2, 91 );
	m_grillamov->SetColSize( 3, 87 );
	m_grillamov->SetColSize( 4, 80 );
	m_grillamov->SetColSize( 5, 80 );
	m_grillamov->SetColSize( 6, 110 );
	m_grillamov->EnableDragColMove( false );
	m_grillamov->EnableDragColSize( true );
	m_grillamov->SetColLabelValue( 0, wxT("Fecha") );
	m_grillamov->SetColLabelValue( 1, wxT("Detalle") );
	m_grillamov->SetColLabelValue( 2, wxT("Descripcion") );
	m_grillamov->SetColLabelValue( 3, wxT("Cant") );
	m_grillamov->SetColLabelValue( 4, wxT("Vendido por") );
	m_grillamov->SetColLabelValue( 5, wxT("Costo") );
	m_grillamov->SetColLabelValue( 6, wxEmptyString );
	m_grillamov->SetColLabelValue( 7, wxEmptyString );
	m_grillamov->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_grillamov->EnableDragRowSize( true );
	m_grillamov->SetRowLabelSize( 0 );
	m_grillamov->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_grillamov->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	bSizer71->Add( m_grillamov, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxEXPAND, 5 );


	bSizer49->Add( bSizer71, 1, wxEXPAND, 5 );


	this->SetSizer( bSizer49 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_choiceColor->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( VerPrDialog::FiltrarColor ), NULL, this );
	m_choiceTalle->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( VerPrDialog::FiltrarTalle ), NULL, this );
	m_button21->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VerPrDialog::ModItem ), NULL, this );
	m_button17->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VerPrDialog::EliminarItem ), NULL, this );
}

VerPrDialog::~VerPrDialog()
{
	// Disconnect Events
	m_choiceColor->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( VerPrDialog::FiltrarColor ), NULL, this );
	m_choiceTalle->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( VerPrDialog::FiltrarTalle ), NULL, this );
	m_button21->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VerPrDialog::ModItem ), NULL, this );
	m_button17->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( VerPrDialog::EliminarItem ), NULL, this );

}

FichaCuentaCorriente::FichaCuentaCorriente( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer49;
	bSizer49 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer96;
	bSizer96 = new wxBoxSizer( wxHORIZONTAL );

	m_CPtext = new wxStaticText( this, wxID_ANY, wxT("Cliente:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_CPtext->Wrap( -1 );
	bSizer96->Add( m_CPtext, 1, wxALL, 5 );

	m_condPago = new wxStaticText( this, wxID_ANY, wxT("Condicion de pago:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_condPago->Wrap( -1 );
	bSizer96->Add( m_condPago, 1, wxALL, 5 );

	m_limCredito = new wxStaticText( this, wxID_ANY, wxT("Limite Credito:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_limCredito->Wrap( -1 );
	bSizer96->Add( m_limCredito, 1, wxALL, 5 );


	bSizer49->Add( bSizer96, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizer97;
	bSizer97 = new wxBoxSizer( wxHORIZONTAL );

	m_cuilcuit = new wxStaticText( this, wxID_ANY, wxT("DNI:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_cuilcuit->Wrap( -1 );
	bSizer97->Add( m_cuilcuit, 1, wxALL, 5 );

	m_button48 = new wxButton( this, wxID_ANY, wxT("Modificar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer97->Add( m_button48, 0, wxALL, 5 );


	bSizer49->Add( bSizer97, 0, wxEXPAND, 5 );

	m_grillaCC = new wxGrid( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_grillaCC->CreateGrid( 0, 5 );
	m_grillaCC->EnableEditing( true );
	m_grillaCC->EnableGridLines( true );
	m_grillaCC->EnableDragGridSize( false );
	m_grillaCC->SetMargins( 0, 0 );

	// Columns
	m_grillaCC->SetColSize( 0, 90 );
	m_grillaCC->SetColSize( 1, 90 );
	m_grillaCC->SetColSize( 2, 91 );
	m_grillaCC->SetColSize( 3, 87 );
	m_grillaCC->SetColSize( 4, 80 );
	m_grillaCC->SetColSize( 5, 80 );
	m_grillaCC->SetColSize( 6, 110 );
	m_grillaCC->EnableDragColMove( false );
	m_grillaCC->EnableDragColSize( true );
	m_grillaCC->SetColLabelValue( 0, wxT("Fecha") );
	m_grillaCC->SetColLabelValue( 1, wxT("Detalle ") );
	m_grillaCC->SetColLabelValue( 2, wxT("Debe") );
	m_grillaCC->SetColLabelValue( 3, wxT("Haber") );
	m_grillaCC->SetColLabelValue( 4, wxT("Saldo") );
	m_grillaCC->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_grillaCC->EnableDragRowSize( true );
	m_grillaCC->SetRowLabelSize( 0 );
	m_grillaCC->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_grillaCC->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	bSizer49->Add( m_grillaCC, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxEXPAND, 5 );

	wxBoxSizer* bSizer62;
	bSizer62 = new wxBoxSizer( wxVERTICAL );

	m_button49 = new wxButton( this, wxID_ANY, wxT("Agregar Pago"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer62->Add( m_button49, 0, wxALL, 5 );


	bSizer49->Add( bSizer62, 0, wxALIGN_CENTER_HORIZONTAL|wxEXPAND, 5 );


	this->SetSizer( bSizer49 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_button48->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( FichaCuentaCorriente::OnModificar ), NULL, this );
	m_button49->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( FichaCuentaCorriente::OnAgregarPago ), NULL, this );
}

FichaCuentaCorriente::~FichaCuentaCorriente()
{
	// Disconnect Events
	m_button48->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( FichaCuentaCorriente::OnModificar ), NULL, this );
	m_button49->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( FichaCuentaCorriente::OnAgregarPago ), NULL, this );

}

#include "HijaVentanaLogIn.h"
#include "HijaRegistro.h"

HijaVentanaLogIn::HijaVentanaLogIn(wxWindow *parent,
								   GestorStock* stock,
								   GestorVentas* ventas,
								   GestorUsuario* usuarios,
								   GestorMovimiento* mov)
	: VentanaLogIn(parent),
	m_stock(stock),
	m_ventas(ventas),
	m_usuarios(usuarios), 
	m_movimientos(mov)
{}

void HijaVentanaLogIn::BotonInicioSesion( wxCommandEvent& event )  {
	wxString usuario = m_textomail->GetValue();
	wxString contrasenia = m_textopin->GetValue();
	
	string user = usuario.ToStdString();
	
	long passLong;
	if (!contrasenia.ToLong(&passLong)) {
		wxMessageBox("Error: La contraseña es un PIN, por lo que debe ser numérica.", "Error de ingreso", wxOK | wxICON_ERROR);
		return; 
	}
	int pass = static_cast<int>(passLong);
	
	if (!m_usuarios->iniciarSesion(user, pass)) {
		wxMessageBox("Email o contraseña incorrectos", "Error", wxOK | wxICON_ERROR);
		return;
	}
	
	HijaPrincipal* principal = new HijaPrincipal(nullptr, m_stock, m_ventas, m_usuarios, m_movimientos);
	principal->Show();
	this->Close();
}

void HijaVentanaLogIn::ClickBotonRegistro(wxCommandEvent& event){
	HijaRegistro reg(this, m_usuarios);

	int r = reg.ShowModal();
	
	if (r == 1)
	{
		HijaPrincipal* principal = new HijaPrincipal(nullptr, m_stock, m_ventas, m_usuarios, m_movimientos);
		principal->Show();
		
		this->Close();  
	}
}


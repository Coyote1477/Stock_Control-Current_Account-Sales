#ifndef HIJAPANELCUENTACORRIENTE_H
#define HIJAPANELCUENTACORRIENTE_H

#include "GestorEntidades.h"
#include <string>
#include <vector>

class HijaPanelCuentaCorriente : public PanelCuentaCorriente {
protected:
	void OnVerFichaCC( wxCommandEvent& event ) override;
	void OnEliminar( wxCommandEvent& event )   override;
	
public:
	HijaPanelCuentaCorriente(wxWindow* parent);
	virtual ~HijaPanelCuentaCorriente();
	
private:
	enum class ModoGrilla { Ninguno, Clientes, Proveedores };
	ModoGrilla m_modoActual = ModoGrilla::Ninguno;
	
	struct FilaGrilla {
		int    cuil;
		std::string nombre;
		int    saldo;
		int    fmax;
		int    id;
	};
	
	std::vector<FilaGrilla> m_listaCompleta;
	
private:
	void PrepararGrilla();
	void LimpiarGrilla();
	

	void CargarEntidadesEnGrilla(const std::string& archivo, ModoGrilla modo);
	
	void MostrarGrilla();
	
	void OnBtnClientes(wxCommandEvent& event);
	void OnBtnProveedores(wxCommandEvent& event);
	
	void OnBuscar(wxCommandEvent& event);
	
	void OnOrdenar(wxCommandEvent& event);
};

#endif

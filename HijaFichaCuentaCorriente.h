#ifndef HIJAFICHACUENTACORRIENTE_H
#define HIJAFICHACUENTACORRIENTE_H

#include "wxfb_project.h"
#include "GestorEntidades.h"
#include "GestorMovimientosCC.h"
#include <vector>

class HijaFichaCuentaCorriente : public FichaCuentaCorriente {
public:
	HijaFichaCuentaCorriente(wxWindow* parent);
	
	void SetContext(int entidadId, bool esCliente);
	void CargarMovimientos(const std::vector<MovimientoCC>& lista);
	void CargarCabecera(const Entidad& e);
	void RefrescarDesdeArchivo();
	
private:
	int  m_entidadId = -1;
	bool m_esCliente = true;
	
private:
	void PrepararGrilla();
	void LimpiarGrilla();
	
	void OnAgregarPago(wxCommandEvent& event);  
	void OnModificar(wxCommandEvent& event);    
};

#endif

#include "GestorMovimientosCC.h"

void GestorMovimientos::recalcularCantidad(){
	m_archivo.clear();
	m_archivo.seekg(0, ios::end);
	m_cant = m_archivo.tellg() / sizeof(MovimientoCC);
}

MovimientoCC GestorMovimientos::leer(int pos){
	MovimientoCC m;
	m_archivo.clear();
	m_archivo.seekg(pos * sizeof(MovimientoCC), ios::beg);
	m_archivo.read(reinterpret_cast<char*>(&m), sizeof(MovimientoCC));
	return m;
}

void GestorMovimientos::escribir(const MovimientoCC &m, int pos){
	m_archivo.clear();
	
	if(pos >= 0){
		m_archivo.seekp(pos * sizeof(MovimientoCC), ios::beg);
	}else{
		m_archivo.seekp(0, ios::end);
	}
	
	m_archivo.write(reinterpret_cast<const char*>(&m), sizeof(MovimientoCC));
	m_archivo.flush();
}

int GestorMovimientos::buscarPos(int movId){
	recalcularCantidad();
	
	for(int i = 0; i < m_cant; i++){
		MovimientoCC m = leer(i);
		if(m.eliminado) continue;
		if(m.movId == movId) return i;
	}
	return -1;
}

int GestorMovimientos::calcularNuevoMovId(){
	recalcularCantidad();
	int mayor = 0;
	for(int i = 0; i < m_cant; i++){
		MovimientoCC m = leer(i);
		if(m.movId > mayor) mayor = m.movId;
	}
	return mayor + 1;
}

GestorMovimientos::GestorMovimientos(const string &nombreArch){
	m_archivo.open(nombreArch, ios::binary | ios::in | ios::out);
	
	if(!m_archivo.is_open()){
		ofstream crear(nombreArch, ios::binary);
		crear.close();
		
		m_archivo.open(nombreArch, ios::binary | ios::in | ios::out);
		if(!m_archivo.is_open()){
			throw runtime_error("Error al abrir/crear archivo de movimientos: " + nombreArch);
		}
	}
	
	recalcularCantidad();
}

GestorMovimientos::~GestorMovimientos(){
	if(m_archivo.is_open()) m_archivo.close();
}
	
	bool GestorMovimientos::agregar(int fecha, int entidadId, int debe, int haber, const string &detalle){
		MovimientoCC m;
		
		memset(&m, 0, sizeof(MovimientoCC));
		
		m.movId     = calcularNuevoMovId();
		m.fecha     = fecha;
		m.entidadId = entidadId;
		m.debe      = debe;
		m.haber     = haber;
		m.saldo     = 0; 
		m.eliminado = false;
		
		strncpy(m.detalle, detalle.c_str(), sizeof(m.detalle) - 1);
		m.detalle[sizeof(m.detalle) - 1] = '\0';
		
		escribir(m, -1);
		recalcularCantidad();
		return true;
	}
	
	bool GestorMovimientos::eliminar(int movId){
		int pos = buscarPos(movId);
		if(pos == -1) return false;
		
		MovimientoCC m = leer(pos);
		m.eliminado = true;
		escribir(m, pos);
		return true;
	}
	
	vector<MovimientoCC> GestorMovimientos::obtenerLista(int entidadId) {
		recalcularCantidad(); 
		vector<MovimientoCC> lista;
		
		for(int i = 0; i < m_cant; i++){
			MovimientoCC m = leer(i);
			if(m.eliminado) continue;
			
			if(m.entidadId == entidadId){ 
				lista.push_back(m);
			}
		}
		return lista;
	}
	


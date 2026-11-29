#include "GestorEntidades.h"
#include <string>
#include "Funciones.h"
using namespace std;

// averigua cuántos registros exactos hay en el archivo.
// mueve el cursor al final para ver cuánto pesa el archivo en bytes, 
// y luego lo divide por lo que pesa la entidad
void GestorEntidades::recalcularCantidad(){
	m_archivo.clear();
	m_archivo.seekg(0, ios::end);
	m_cant = m_archivo.tellg() / sizeof(Entidad);
}

GestorEntidades::GestorEntidades(const string &nombreArch){
	m_archivo.open(nombreArch, ios::binary | ios::in | ios::out);
	
	if(!m_archivo.is_open()){
		ofstream crear(nombreArch, ios::binary);
		crear.close();
		
		m_archivo.open(nombreArch, ios::binary | ios::in | ios::out);
		if(!m_archivo.is_open()){
			throw runtime_error("Error al abrir/crear archivo de entidades");
		}
	}
	recalcularCantidad();
}

GestorEntidades::~GestorEntidades(){
	if(m_archivo.is_open()) m_archivo.close();
}
	
	void GestorEntidades::escribir(const Entidad &e, int pos){
		m_archivo.clear();
		
		// si se le pasa una posición válida, mueve el cursor ahí 
		if(pos >= 0){
			m_archivo.seekp(pos * sizeof(Entidad), ios::beg);
		}else{
			// si se le pasa -1, mueve el cursor al final
			m_archivo.seekp(0, ios::end);
		}
		
		m_archivo.write(reinterpret_cast<const char*>(&e), sizeof(Entidad));
		m_archivo.flush();
	}
	
	// lee un registro específico usando su posición
	Entidad GestorEntidades::leer(int pos){
		Entidad e;
		m_archivo.clear();
		m_archivo.seekg(pos * sizeof(Entidad), ios::beg);
		m_archivo.read(reinterpret_cast<char*>(&e), sizeof(Entidad));
		return e;
	}
	
	// busca el renglón donde está guardado un id
	int GestorEntidades::buscarPosPorId(int id){
		recalcularCantidad();
		for(int i = 0; i < m_cant; i++){
			Entidad e = leer(i);
			if(e.eliminado) continue;
			if(e.id == id) return i;
		}
		return -1;
	}
	
	Entidad GestorEntidades::obtener(int id){
		int pos = buscarPosPorId(id);
		if(pos == -1) throw runtime_error("Entidad no encontrada");
		return leer(pos);
	}
	
	bool GestorEntidades::eliminar(int id){
		int pos = buscarPosPorId(id);
		if(pos == -1) return false;
		
		Entidad e = leer(pos);
		e.eliminado = true;
		escribir(e, pos);
		return true;
	}
	
	bool GestorEntidades::agregar(int id, int cuil, int fmax, int saldo, const string &nombre){
		recalcularCantidad();
		Entidad nuevo;
		nuevo.id = id;
		nuevo.cuil = cuil;
		nuevo.fmax = fmax;
		nuevo.saldo = saldo;
		nuevo.eliminado = false;
		
		memset(nuevo.nombre, 0, sizeof(nuevo.nombre));
		strncpy(nuevo.nombre, nombre.c_str(), sizeof(nuevo.nombre) - 1);
		
		for(int i = 0; i < m_cant; i++){
			Entidad e = leer(i);
			if(e.eliminado){
				escribir(nuevo, i);
				return true;
			}
		}
		
		escribir(nuevo, -1);
		recalcularCantidad();
		return true;
	}
	
	vector<Entidad> GestorEntidades::obtenerTodos(){
		recalcularCantidad();
		vector<Entidad> lista;
		for(int i = 0; i < m_cant; i++){
			Entidad e = leer(i);
			if(e.eliminado) continue;
			lista.push_back(e);
		}
		return lista;
	}
	
	// busca por DNI
	int GestorEntidades::buscarIdPorCuil(int cuil){
		recalcularCantidad();
		
		for(int i = 0; i < m_cant; i++){
			Entidad e = leer(i);
			if(e.eliminado) continue;
			
			if(e.cuil == cuil){
				return e.id;
			}
		}
		return -1;
	}
	

	int GestorEntidades::asignarNuevoId(){
		recalcularCantidad();
		int mayor = 0;
		
		for(int i = 0; i < m_cant; i++){
			Entidad e = leer(i);
			if(e.eliminado) continue;
			
			if(e.id > mayor) mayor = e.id;
		}
		
		return mayor + 1;
	}
	
	// modificar entidad
	bool GestorEntidades::actualizar(const Entidad &e){
		int pos = buscarPosPorId(e.id);
		if(pos == -1) return false;
		
		escribir(e, pos);
		return true;
	}
	
	int GestorEntidades::buscarIdPorNombre(const string& nombre){
		recalcularCantidad();
		
		// pasa el nombre a minúsculas para la búsqueda
		string nombreBuscado = AMin(nombre);
		
		for(int i = 0; i < m_cant; i++){
			Entidad e = leer(i);
			if(e.eliminado) continue;
			
			string nombreGuardado=AMin(string(e.nombre));
			
			if(nombreGuardado == nombreBuscado){
				return e.id;
			}
		}
		return -1;
	}

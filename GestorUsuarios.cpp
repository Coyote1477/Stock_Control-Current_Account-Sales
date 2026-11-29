#include "GestorUsuarios.h"
using namespace std;

int GestorUsuario::m_posActivo = -1; 
string GestorUsuario::NombreActivo = "";
string GestorUsuario::ApeActivo = "";

GestorUsuario::GestorUsuario(string nombrArch) {
	m_archi.open(nombrArch, ios::binary | ios::in | ios::out | ios::ate);
	
	if (!m_archi.is_open()) {
		m_archi.open(nombrArch, ios::binary | ios::out); 
		m_archi.close();
		m_archi.open(nombrArch, ios::binary | ios::in | ios::out | ios::ate);
		if (!m_archi.is_open()) throw runtime_error("Error critico con archivo usuarios");
	}
	
	m_cantU = m_archi.tellg() / sizeof(Usuario);
}

void GestorUsuario::asignarCampo(Usuario &u, int valor, char campo) {
	if (campo == 't') u.telefono = valor;
	if (campo == 'c') u.contrasenia = valor;
}

void GestorUsuario::asignarCampo(Usuario &u, string valor, char campo) {
	if (campo == 'e') strcpy(u.email, valor.c_str());
}

// busca por nombre y apellido
int GestorUsuario::buscarnombre(char nombre[20], char apellido[20]) {
	m_archi.clear(); 
	m_archi.seekg(0, ios::beg);
	for (int i = 0; i < m_cantU; i++) {
		Usuario aux;
		m_archi.read(reinterpret_cast<char*>(&aux), sizeof(Usuario));
		
		if (!aux.borrado and string(aux.nombre) == nombre and string(aux.apellido) == apellido) {
			return i; 
		}
	}
	return -1;
}

bool GestorUsuario::registrarUsuario(Usuario &u) {
	int posborrado = -1;
	
	if (buscarnombre(u.nombre, u.apellido) != -1){
		return false;
	}
	
	m_archi.clear();
	m_archi.seekg(0, ios::beg);
	for (int i = 0; i < m_cantU; i++) {
		Usuario aux;
		m_archi.read(reinterpret_cast<char*>(&aux), sizeof(Usuario));
		if (aux.borrado) {
			posborrado = i;
			break;
		}
	}
	
	if (posborrado != -1) {
		m_archi.seekp(posborrado * sizeof(Usuario));
		m_archi.write(reinterpret_cast<char*>(&u), sizeof(Usuario));
		return true;
	} else {
		m_archi.seekp(0, ios::end);
		m_archi.write(reinterpret_cast<char*>(&u), sizeof(Usuario));
		m_cantU++;
		return true;
	}
}

void GestorUsuario::eliminar(string nombre, string apellido) {
	char nombreC[20], apellidoC[20];
	strcpy(nombreC, nombre.c_str());
	strcpy(apellidoC, apellido.c_str());
	
	int pos = buscarnombre(nombreC, apellidoC);
	if (pos == -1) return;
	
	Usuario aux;
	m_archi.seekg(pos * sizeof(Usuario));
	m_archi.read(reinterpret_cast<char*>(&aux), sizeof(Usuario));
	
	aux.borrado = true;
	
	m_archi.seekp(pos * sizeof(Usuario));
	m_archi.write(reinterpret_cast<char*>(&aux), sizeof(Usuario));
}

bool GestorUsuario::iniciarSesion(string email, int contra) {
	m_archi.clear();
	m_archi.seekg(0, ios::beg);
	for (int i = 0; i < m_cantU; i++) {
		Usuario aux;
		m_archi.read(reinterpret_cast<char*>(&aux), sizeof(Usuario));
		
		// valida q el usuario esté activo, que el mail sea exacto y que el pin coincida
		if (!aux.borrado and string(aux.email) == email and aux.contrasenia == contra) {
			NombreActivo = aux.nombre;
			ApeActivo = aux.apellido;
			m_posActivo = i;
			return true;
		}
	}
	return false;
}

void GestorUsuario::cerrarSesion() {
	m_posActivo = -1;
	NombreActivo = "";
	ApeActivo = "";
}

int GestorUsuario::obtenerCantidad() {
	return m_cantU;
}

Usuario GestorUsuario::consultarDatos(int i) {
	Usuario aux;
	m_archi.clear();
	m_archi.seekg(i * sizeof(Usuario));
	m_archi.read(reinterpret_cast<char*>(&aux), sizeof(Usuario));
	return aux;
}

// se usa para saber quien esta activo
string GestorUsuario::GetNomAct() { return NombreActivo; }
string GestorUsuario::GetApeAct() { return ApeActivo; }
int GestorUsuario::GetIdAct() { return m_posActivo; }

// retorna la cantidad total de ventas que realizó el usuario
int GestorUsuario::GetCantVentasU() {
	if (m_posActivo == -1) return 0; 
	Usuario aux;
	m_archi.clear();
	m_archi.seekg(m_posActivo * sizeof(Usuario));
	m_archi.read(reinterpret_cast<char*>(&aux), sizeof(Usuario));
	return aux.ventasRealizadas;
}

// muestra todos los empleados activos
vector<Usuario> GestorUsuario::listarUsuarios(){
	vector<Usuario>v;
	m_archi.clear();
	for(int i=0; i<m_cantU; i++){
		Usuario aux;
		m_archi.seekg(i*sizeof(Usuario));
		m_archi.read(reinterpret_cast<char*>(&aux),sizeof(Usuario));
		if(aux.borrado != true){
			v.push_back(aux);
		} 
	}
	return v;
}

// cada vez  que un usuario realiza una venta se le suma a su registro
void GestorUsuario::ModVenta(int i){
	if (m_posActivo == -1) return; 
	Usuario aux;
	
	m_archi.clear();
	m_archi.seekg(m_posActivo*sizeof(Usuario));
	m_archi.read(reinterpret_cast<char*>(&aux),sizeof(Usuario));
	
	aux.ventasRealizadas+=i;
	
	m_archi.seekp(m_posActivo*sizeof(Usuario));
	m_archi.write(reinterpret_cast<char*>(&aux),sizeof(Usuario));
}


#ifndef CLASEGESTORUSUARIOS_H
#define CLASEGESTORUSUARIOS_H
#include <iostream>
#include <fstream>
#include <cstring>
#include <vector>
using namespace std;

struct Usuario {
	char nombre[20];
	char apellido[20];
	double telefono;
	char email[30];
	int contrasenia;
	bool borrado = false;
	int ventasRealizadas;
};

class GestorUsuario {
	fstream m_archi;
	int m_cantU;
	
	static string NombreActivo;
	static string ApeActivo;
	static int m_posActivo;
	
	void asignarCampo(Usuario &u, int valor, char campo);
	void asignarCampo(Usuario &u, string valor, char campo);
	
public:
	GestorUsuario(string nombrArch);
	
	int buscarnombre(char nombre[20], char apellido[20]);
	bool registrarUsuario(Usuario &u);
	void eliminar(string nombre, string apellido);
	bool iniciarSesion(string email, int contra);
	
	template <typename T>
	void escribir_leer(int pos, T argumento, char campo) {
		Usuario aux;
		m_archi.clear();
		m_archi.seekg(pos * sizeof(Usuario));
		m_archi.read(reinterpret_cast<char*>(&aux), sizeof(Usuario));
		
		asignarCampo(aux, argumento, campo);
		
		m_archi.seekp(pos * sizeof(Usuario));
		m_archi.write(reinterpret_cast<char*>(&aux), sizeof(Usuario));
		m_archi.flush();
	}
	
	template <typename T>
		void editarPerfil(T argumento, char typ) {
		escribir_leer<T>(m_posActivo, argumento, typ);
	}
		
		void cerrarSesion();
		int obtenerCantidad();
		
		string GetNomAct();
		string GetApeAct();
		int GetIdAct(); 
		
		int GetCantVentasU();
		Usuario consultarDatos(int i);
		void ModVenta(int i);
		vector<Usuario> listarUsuarios();
};

#endif

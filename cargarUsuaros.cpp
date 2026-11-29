#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;
//
//struct Usuario {
//	char nombre[20];
//	char apellido[20];
//	int telefono;
//	char email[30];
//	int contrasenia;
//	bool borrado = false;
//};
//
//void copiarSeguro(char destino[], const string& origen, int tamMax){
//	if (origen.size() >= tamMax){
//		// copiar solo hasta tamMax-1 caracteres
//		strncpy(destino, origen.c_str(), tamMax - 1);
//		destino[tamMax - 1] = '\0';
//	} else {
//		strcpy(destino, origen.c_str());
//	}
//}
	
	int main() {
		
		fstream archi("empleados.dat", ios::binary | ios::out|ios::trunc);
		
		if (!archi.is_open()) {
			cout << "No se pudo abrir el archivo.\n";
			return 1;
		}	
//		int cantidad;
//		cout << "¿Cuantos usuarios desea cargar? ";
//		cin >> cantidad;
//		
//		for (int i = 0; i < cantidad; i++){
//			Usuario u;
//			string aux;
//			
//			cout << "\n=== Usuario " << i+1 << " ===\n";
//			
//			cout << "Nombre: ";
//			cin >> aux;
//			copiarSeguro(u.nombre, aux, 20);
//			
//			cout << "Apellido: ";
//			cin >> aux;
//			copiarSeguro(u.apellido, aux, 20);
//			
//			cout << "Telefono: ";
//			cin >> u.telefono;
//			
//			cout << "Email: ";
//			cin >> aux;
//			copiarSeguro(u.email, aux, 30);
//			
//			cout << "Contrasenia (numero): ";
//			cin >> u.contrasenia;
//			
//			u.borrado = false;
//			
//			archi.write(reinterpret_cast<char*>(&u), sizeof(Usuario));
//		}
//		
//		cout << "\nUsuarios cargados correctamente en empleados.dat\n";
		
		archi.close();
		return 0;
	}
	

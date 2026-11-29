#include "Producto.h"
#include <cstring> 

using namespace std;


Producto::Producto() {
	codigo = 0;
	
	strcpy(tipo, "");
	strcpy(modelo, "");
	strcpy(color, "");
	
	precio = 0;
	costo = 0;
	
	strcpy(talle, "");
}


Producto::Producto(int c, string tipo, string m, string co, float p, float costo, string t) {
	codigo = c;
	
	strncpy(this->tipo, tipo.c_str(), 29); 
	this->tipo[29] = '\0'; 
	
	strncpy(this->modelo, m.c_str(), 49); 
	this->modelo[49] = '\0';
	
	strncpy(this->color, co.c_str(), 29); 
	this->color[29] = '\0';
	
	precio = p;
	this->costo = costo;
	
	strncpy(this->talle, t.c_str(), 19); 
	this->talle[19] = '\0';
}

int Producto::VerCodigo() const { return codigo; }

string Producto::VerTipo() const { return string(tipo); }
string Producto::VerModelo() const { return string(modelo); }
string Producto::VerColor() const { return string(color); }
float Producto::VerPrecio() const { return precio; }
float Producto::VerCosto() const { return costo; }
string Producto::VerTalle() const { return string(talle); }

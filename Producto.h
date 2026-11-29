#ifndef PRODUCTO_H
#define PRODUCTO_H
#include <iostream>
#include <string>
#include <cstring> 

using namespace std;

class Producto {
private: 
	int codigo;
	
	char tipo[30];
	char modelo[50];
	char color[30];
	
	float precio;
	float costo;
	
	char talle[20];
	
public: 
	Producto();
	Producto(int c, string tipo, string m, string co, float p, float costo, string t); 
	
	int VerCodigo() const;
	
	string VerTipo() const;
	string VerColor() const;
	string VerModelo() const;
	float VerPrecio() const;
	float VerCosto() const;
	string VerTalle() const;
};
#endif

#ifndef MOVIMIENTO_H
#define MOVIMIENTO_H
#include <string>
#include "Producto.h"
using namespace std;

class Movimiento {
int codigo;
char color[20];
char talle[10];
long fecha; 
char detalle[20]; 
int cant;
double precioUnit;
double costoUnit;


public:
	Movimiento() {};
	Movimiento(int cod,
			   const string& col,
			   const string& tal, const char* tipoMov, int cant, long fecha, double precio, double costo);
	//Getters
	int ObtCodigo() const;
	const char* ObtColor() const;
	const char* ObtTalle() const; 
	long ObtFecha() const;
	const char* ObtDetalle() const;
	int ObtCantTrabajada() const;
	
	double ObtTotalPrecio() const;
	double ObtTotalCosto() const;

};

#endif


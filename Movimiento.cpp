#include "Movimiento.h"
#include <cstring>
using namespace std;

Movimiento::Movimiento(int cod, const string& col, const string& tal, const char* tipoMov, int cant, long fecha, double precio, double costo) {
	codigo=cod;
	strncpy(color, col.c_str(), sizeof(color));
	color[sizeof(color)-1] = '\0';
	strncpy(talle, tal.c_str(), sizeof(talle));
	talle[sizeof(talle)-1] = '\0';
	strncpy(detalle, tipoMov, sizeof(detalle));
	detalle[sizeof(detalle)-1] = '\0';
	this->cant=cant;
	this->fecha=fecha;
	precioUnit = precio;
	costoUnit = costo;
}

//Getters
long Movimiento::ObtFecha() const{ return fecha; }
int Movimiento::ObtCodigo() const { return codigo; }
const char* Movimiento::ObtColor() const { return color; }
const char* Movimiento::ObtTalle() const { return talle; }
const char* Movimiento::ObtDetalle() const { return detalle; }
int Movimiento::ObtCantTrabajada() const { return cant; }

double Movimiento::ObtTotalPrecio() const { return precioUnit*cant; }
double Movimiento::ObtTotalCosto() const { return costoUnit*cant; }


#ifndef ARCHIVOS_H
#define ARCHIVOS_H
#include "vehiculo.h"

void guardarVehiculo(Vehiculo *v);
void listarVehiculos();
void buscarVehiculos(char *marca, float presupuesto);
void venderVehiculo(int idBuscado);

#endif

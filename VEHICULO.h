#ifndef VEHICULO_H
#define VEHICULO_H

typedef struct {
    int id;
    char marca[30];
    char modelo[30];
    char tipo[20];      // camioneta, auto, etc.
    int anio;
    float precio;
    int usado;          // 1 = usado, 0 = nuevo
    int disponible;    // 1 = disponible, 0 = vendido
} Vehiculo;

#endif

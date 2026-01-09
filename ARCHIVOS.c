#include <stdio.h>
#include <string.h>
#include "archivos.h"

void guardarVehiculo(Vehiculo *v) {
    // Guardar en archivo binario
    FILE *f = fopen("vehiculos.dat", "ab");
    if (f != NULL) {
        fwrite(v, sizeof(Vehiculo), 1, f);
        fclose(f);
    }
    
    // Guardar en archivo de texto
    FILE *ftxt = fopen("vehiculos.txt", "a");
    if (ftxt != NULL) {
        fprintf(ftxt, "ID: %d | Marca: %s | Modelo: %s | Tipo: %s | Anio: %d | Precio: $%.2f | Estado: %s | Disponible: %s\n",
                v->id, v->marca, v->modelo, v->tipo, v->anio, v->precio,
                v->usado ? "Usado" : "Nuevo",
                v->disponible ? "Si" : "No");
        fclose(ftxt);
    }
}

void listarVehiculos() {
    FILE *f = fopen("vehiculos.dat", "rb");
    Vehiculo v;
    if (f != NULL) {
        printf("\n--- INVENTARIO ---\n");
        while (fread(&v, sizeof(Vehiculo), 1, f)) {
            printf("ID: %d | %s %s | %s | $%.2f | %s | %s\n",
                v.id, v.marca, v.modelo, v.tipo, v.precio,
                v.usado ? "Usado" : "Nuevo",
                v.disponible ? "Disponible" : "Vendido");
        }
        fclose(f);
    }
}

void buscarVehiculos(char *marca, float presupuesto) {
    FILE *f = fopen("vehiculos.dat", "rb");
    Vehiculo v;
    if (f != NULL) {
        printf("\n--- RESULTADOS DE BUSQUEDA ---\n");
        while (fread(&v, sizeof(Vehiculo), 1, f)) {
            if (v.disponible == 1 &&
                v.usado == 1 &&
                strcmp(v.marca, marca) == 0 &&
                v.precio <= presupuesto &&
                strcmp(v.tipo, "camioneta") == 0) {

                printf("ID:%d | %s %s | $%.2f\n",
                       v.id, v.marca, v.modelo, v.precio);
            }
        }
        fclose(f);
    }
}

void venderVehiculo(int idBuscado) {
    FILE *f = fopen("vehiculos.dat", "rb+");
    Vehiculo v;

    if (f != NULL) {
        while (fread(&v, sizeof(Vehiculo), 1, f)) {
            if (v.id == idBuscado && v.disponible == 1) {
                v.disponible = 0;
                fseek(f, -(long)sizeof(Vehiculo), SEEK_CUR);
                fwrite(&v, sizeof(Vehiculo), 1, f);
                printf("Venta registrada correctamente.\n");
                fclose(f);
                return;
            }
        }
        printf("Vehiculo no encontrado o no disponible.\n");
        fclose(f);
    }
}

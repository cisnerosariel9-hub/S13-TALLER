#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "vehiculo.h"
#include "validaciones.h"
#include "archivos.h"

int main() {
    setlocale(LC_ALL, "");
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    int opcion;
    Vehiculo v;

    do {
        printf("\n--- CONCESIONARIA RUEDAS DE ORO ---\n");
        printf("1. Registrar vehiculo\n");
        printf("2. Listar inventario\n");
        printf("3. Buscar camionetas usadas por marca y presupuesto\n");
        printf("4. Vender vehiculo\n");
        printf("0. Salir\n");

        opcion = leerEntero("Seleccione una opcion: ");

        switch(opcion) {
        case 1:
            v.id = leerEntero("ID: ");
            limpiarBuffer();
            leerCadena("Marca: ", v.marca, 30);
            leerCadena("Modelo: ", v.modelo, 30);
            leerCadena("Tipo (camioneta, auto...): ", v.tipo, 20);
            v.anio = leerEntero("Año: ");
            v.precio = leerFlotante("Precio: ");
            v.usado = leerEntero("Usado (1=si, 0=no): ");
            v.disponible = 1;

            guardarVehiculo(&v);
            printf("Vehiculo guardado.\n");
            break;

        case 2:
            listarVehiculos();
            break;

        case 3: {
            char marca[30];
            float presupuesto;

            limpiarBuffer();
            leerCadena("Marca: ", marca, 30);
            presupuesto = leerFlotante("Presupuesto: ");

            buscarVehiculos(marca, presupuesto);
            break;
        }

        case 4: {
            int id = leerEntero("ID del vehiculo a vender: ");
            venderVehiculo(id);
            break;
        }

        case 0:
            printf("Saliendo del sistema...\n");
            break;

        default:
            printf("Opción inválida.\n");
        }

    } while(opcion != 0);

    return 0;
}

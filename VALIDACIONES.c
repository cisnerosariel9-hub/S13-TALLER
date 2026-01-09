#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "validaciones.h"

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int leerEntero(const char *mensaje) {
    int num;
    char c;
    do {
        printf("%s", mensaje);
        if (scanf("%d%c", &num, &c) != 2 || c != '\n') {
            printf("❌ Error: ingrese un número válido.\n");
            limpiarBuffer();
        } else {
            return num;
        }
    } while (1);
}

float leerFlotante(const char *mensaje) {
    float num;
    char c;
    do {
        printf("%s", mensaje);
        if (scanf("%f%c", &num, &c) != 2 || c != '\n') {
            printf("❌ Error: ingrese un número válido.\n");
            limpiarBuffer();
        } else {
            return num;
        }
    } while (1);
}

void leerCadena(const char *mensaje, char *cadena, int tam) {
    printf("%s", mensaje);
    fgets(cadena, tam, stdin);
    cadena[strcspn(cadena, "\n")] = '\0';
}

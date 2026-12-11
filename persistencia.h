/* persistencia.h
   Funcion que carga equipos desde el archivo equipos.txt. */

#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include <stdio.h>
#include "mediciones.h"

/* Carga equipos desde equipos.txt. Cada linea tiene:
   nombre tipo voltaje corriente horas
   El codigo se asigna automaticamente segun el orden.
   Devuelve cuantos equipos se cargaron. */
int cargarDesdeArchivo(struct Medicion lista[], int *total) {
    FILE *f;
    int n = *total;
    int leidos = 0;

    f = fopen("equipos.txt", "r");
    if (f == NULL) {
        printf("No se pudo abrir equipos.txt\n");
        return 0;
    }

    while (n < MAX_MEDICIONES &&
           fscanf(f, "%49s %79s %f %f %f",
                  lista[n].nombre, lista[n].detalle,
                  &lista[n].voltaje, &lista[n].corriente, &lista[n].horas) == 5) {
        generarCodigoUnico(lista[n].nombre, lista[n].codigoUnico);
        calcularTodo(&lista[n]);
        n++;
        leidos++;
    }
    fclose(f);

    *total = n;
    printf("Se cargaron %d equipos desde equipos.txt.\n", leidos);
    return leidos;
}

/* Exporta a exportacion.txt la misma lista que muestra la opcion 2
   (codigo unico y nombre de cada equipo). Devuelve cuantos se exportaron. */
int exportarMediciones(struct Medicion lista[], int total) {
    FILE *f;
    int i;

    f = fopen("exportacion.txt", "w");
    if (f == NULL) {
        printf("No se pudo crear exportacion.txt\n");
        return 0;
    }

    fprintf(f, "LISTA DE MEDICIONES\n");
    for (i = 0; i < total; i++) {
        fprintf(f, "Codigo unico: %s | Nombre: %s\n", lista[i].codigoUnico, lista[i].nombre);
    }
    fclose(f);

    printf("Se exportaron %d mediciones a exportacion.txt.\n", total);
    return total;
}

#endif

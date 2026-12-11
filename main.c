/* main.c
   Programa principal: menu y uso de punteros para recorrer los datos. */

#include <stdio.h>
#include <string.h>
#include "mediciones.h"
#include "persistencia.h"

int main(void) {
    struct Medicion lista[MAX_MEDICIONES];
    struct Medicion *ptr;
    char buscado[80];
    int total = 0;
    int opcion = 0;
    int forma = 0;
    int pos;

    do {
        printf("\n1. Registrar medicion\n");
        printf("2. Listar mediciones\n");
        printf("3. Buscar equipo por codigo unico\n");
        printf("4. Resumen\n");
        printf("5. Diagnostico electrico\n");
        printf("6. Exportar mediciones a exportacion.txt\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                if (total >= MAX_MEDICIONES) {
                    printf("Ya no hay espacio (maximo %d).\n", MAX_MEDICIONES);
                    break;
                }
                printf("1. Por consola\n2. Desde archivo equipos.txt\nElija: ");
                scanf("%d", &forma);
                limpiarLinea();

                if (forma == 1) {
                    ptr = &lista[total];      /* puntero al lugar libre */
                    ingresarMedicion(ptr);
                    total++;
                    printf("Medicion registrada.\n");
                } else if (forma == 2) {
                    cargarDesdeArchivo(lista, &total);
                } else {
                    printf("Opcion no valida.\n");
                }
                break;

            case 2:
                if (total == 0) {
                    printf("No hay mediciones.\n");
                }
                /* recorre el arreglo con un puntero */
                for (ptr = lista; ptr < lista + total; ptr++) {
                    mostrarCodigoNombre(ptr);
                }
                break;

            case 3:
                printf("Codigo unico a buscar: ");
                scanf("%19s", buscado);
                pos = buscarPorCodigo(lista, total, buscado);
                if (pos == -1) {
                    printf("No se encontro el codigo '%s'.\n", buscado);
                } else {
                    mostrarMedicion(&lista[pos]);
                }
                break;

            case 4:
                mostrarResumen(lista, total);
                break;

            case 5:
                mostrarDiagnosticos(lista, total);
                break;
            case 6:
                exportarMediciones(lista, total);
                break;

            case 0:
                printf("Hasta luego.\n");
                break;

            default:
                printf("Opcion no valida.\n");
                break;
        }
    } while (opcion != 0);

    return 0;
}

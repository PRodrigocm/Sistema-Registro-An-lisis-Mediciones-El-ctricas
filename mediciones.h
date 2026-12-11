/* mediciones.h
   Estructura, tarifa, formulas y funciones para trabajar con los datos.
   Las funciones estan en el encabezado para que el programa se
   compile solo con main.c. */

#ifndef MEDICIONES_H
#define MEDICIONES_H

#include <stdio.h>
#include <string.h>
#include "mediciones_prototipos.h"

#define MAX_MEDICIONES 50

/* Variable global: precio de un kilovatio-hora */
float TARIFA = 0.75;

/* Variable global: potencia (W) a partir de la cual un equipo es de consumo alto */
float LIMITE_CONSUMO = 1000;

/* Variables globales para el diagnostico: rango normal de voltaje y horas maximas */
float VOLTAJE_MIN = 210;
float VOLTAJE_MAX = 230;
float HORAS_MAX = 12;

/* Estructura: los datos de un equipo */
struct Medicion {
    char  nombre[50];     /* texto de hasta 49 caracteres (sin espacios) */
    char  detalle[80];    /* texto de hasta 79 caracteres (sin espacios) */
    char  codigoUnico[20]; /* codigo generado a partir del nombre */
    float voltaje;
    float corriente;
    float potencia;
    float resistencia;
    float horas;
    float energia;
    float costo;
};

/* P = V * I */
float calcularPotencia(float voltaje, float corriente) {
    return voltaje * corriente;
}

/* R = V / I (si la corriente es 0, devuelve 0) */
float calcularResistencia(float voltaje, float corriente) {
    if (corriente == 0) {
        return 0;
    }
    return voltaje / corriente;
}

/* E = P * horas / 1000 (kWh) */
float calcularEnergia(float potencia, float horas) {
    return potencia * horas / 1000;
}

/* costo = energia * tarifa */
float calcularCosto(float energia) {
    return energia * TARIFA;
}

/* Ahorro (soles) si el equipo usa 'horasMenos' horas menos.
   Se calcula el costo por hora y se multiplica por las horas ahorradas. */
float calcularAhorro(float costo, float horas, float horasMenos) {
    float costoPorHora;

    if (horas == 0) {
        return 0;
    }
    costoPorHora = costo / horas;
    return costoPorHora * horasMenos;
}

/* Devuelve 1 si la potencia supera LIMITE_CONSUMO (consumo alto), o 0 si no */
int clasificarConsumo(float potencia) {
    if (potencia > LIMITE_CONSUMO) {
        return 1;
    }
    return 0;
}

/* Calcula todos los valores derivados del equipo */
void calcularTodo(struct Medicion *m) {
    m->potencia    = calcularPotencia(m->voltaje, m->corriente);
    m->resistencia = calcularResistencia(m->voltaje, m->corriente);
    m->energia     = calcularEnergia(m->potencia, m->horas);
    m->costo       = calcularCosto(m->energia);
}

/* Genera un codigo unico a partir del nombre: las 3 primeras letras en
   mayuscula, un guion y la suma de los codigos de todas las letras
   (modulo 1000, con 3 digitos). Ejemplo: "Bomba" -> "BOM-xxx" */
void generarCodigoUnico(char nombre[], char salida[]) {
    char prefijo[4];
    int largo = strlen(nombre);
    int suma = 0;
    int i;

    /* Copia las primeras 3 letras, convirtiendolas a mayuscula */
    for (i = 0; i < 3 && i < largo; i++) {
        if (nombre[i] >= 'a' && nombre[i] <= 'z') {
            prefijo[i] = nombre[i] - 32;
        } else {
            prefijo[i] = nombre[i];
        }
    }
    prefijo[i] = '\0';

    /* Suma los codigos ASCII de todas las letras */
    for (i = 0; i < largo; i++) {
        suma += nombre[i];
    }

    sprintf(salida, "%s-%03d", prefijo, suma % 1000);
}

/* Descarta lo que quede en la linea (incluido el salto de linea) */
void limpiarLinea(void) {
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
        /* no hace nada: solo avanza hasta el fin de la linea */
    }
}

/* Lee una linea completa de texto, con espacios, y quita el salto de linea.
   Si la linea es mas larga que el arreglo, descarta el resto. */
void leerLinea(char texto[], int largo) {
    int i;
    int hayFin = 0;

    fgets(texto, largo, stdin);
    for (i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == '\n') {
            texto[i] = '\0';
            hayFin = 1;
        }
    }
    if (!hayFin) {
        limpiarLinea();
    }
}

/* Pide los datos de un equipo y guarda en la estructura.
   Nombre y tipo de carga pueden tener espacios. */
void ingresarMedicion(struct Medicion *m) {
    printf("Nombre (puede tener espacios): ");
    leerLinea(m->nombre, 50);

    printf("Tipo de carga (puede tener espacios): ");
    leerLinea(m->detalle, 80);

    printf("Voltaje (V): ");
    scanf("%f", &m->voltaje);
    limpiarLinea();

    printf("Corriente (A): ");
    scanf("%f", &m->corriente);
    limpiarLinea();

    printf("Horas de uso: ");
    scanf("%f", &m->horas);
    limpiarLinea();

    generarCodigoUnico(m->nombre, m->codigoUnico);
    calcularTodo(m);
}

/* Muestra los datos de un equipo */
void mostrarMedicion(const struct Medicion *m) {
    printf("\nCodigo unico: %s\n", m->codigoUnico);
    printf("Nombre    : %s (%d caracteres)\n", m->nombre, (int) strlen(m->nombre));
    printf("Codigo unico: %s\n", m->codigoUnico);
    printf("Tipo      : %s\n", m->detalle);
    printf("Voltaje   : %.2f V\n", m->voltaje);
    printf("Corriente : %.2f A\n", m->corriente);
    printf("Potencia  : %.2f W\n", m->potencia);
    printf("Resistencia: %.2f ohmios\n", m->resistencia);
    printf("Horas     : %.2f h\n", m->horas);
    printf("Energia   : %.4f kWh\n", m->energia);
    printf("Costo     : %.2f s/\n", m->costo);
    printf("Consumo   : %s\n", clasificarConsumo(m->potencia) ? "ALTO" : "BAJO");
    printf("Ahorro si usa 1 hora menos al dia: %.2f\n", calcularAhorro(m->costo, m->horas, 1));
}

/* Muestra solo el codigo unico y el nombre de un equipo (para listar) */
void mostrarCodigoNombre(const struct Medicion *m) {
    printf("Codigo unico: %s | Nombre: %s\n", m->codigoUnico, m->nombre);
}

/* Busca un equipo por su codigo unico. Devuelve la posicion o -1 */
int buscarPorCodigo(struct Medicion lista[], int total, char codigo[]) {
    int i;

    for (i = 0; i < total; i++) {
        if (strcmp(lista[i].codigoUnico, codigo) == 0) {
            return i;
        }
    }
    return -1;
}

/* Resumen: totales, promedio, mayor potencia y porcentaje de energia */
void mostrarResumen(struct Medicion lista[], int total) {
    float potenciaTotal = 0;
    float energiaTotal = 0;
    float costoTotal = 0;
    int mayor = 0;
    int i;

    if (total == 0) {
        printf("No hay mediciones.\n");
        return;
    }

    for (i = 0; i < total; i++) {
        potenciaTotal += lista[i].potencia;
        energiaTotal  += lista[i].energia;
        costoTotal    += lista[i].costo;
        if (lista[i].potencia > lista[mayor].potencia) {
            mayor = i;
        }
    }

    printf("\n=== RESUMEN ===\n");
    printf("Equipos registrados : %d\n", total);
    printf("Potencia total      : %.2f W\n", potenciaTotal);
    printf("Potencia promedio   : %.2f W\n", potenciaTotal / total);
    printf("Energia total       : %.4f kWh\n", energiaTotal);
    printf("Costo total         : %.2f\n", costoTotal);
    printf("Mayor potencia      : %s (%.2f W)\n", lista[mayor].nombre, lista[mayor].potencia);

    printf("\nPorcentaje de energia por equipo:\n");
    for (i = 0; i < total; i++) {
        float porcentaje = 0;
        if (energiaTotal > 0) {
            porcentaje = lista[i].energia / energiaTotal * 100;
        }
        printf("  %s: %.2f %%\n", lista[i].nombre, porcentaje);
    }
}

/* Diagnostico de un equipo: escribe en 'texto' las observaciones y devuelve
   el nivel: 0 = normal, 1 = alerta, 2 = critico. */
int diagnosticarMedicion(const struct Medicion *m, char texto[]) {
    char linea[120];
    int nivel = 0;

    texto[0] = '\0';   /* deja el texto vacio antes de agregar lineas */

    /* Voltaje: fuera del rango es alerta; mas de 10 % fuera es critico */
    if (m->voltaje < VOLTAJE_MIN * 0.9 || m->voltaje > VOLTAJE_MAX * 1.1) {
        nivel = 2;
        sprintf(linea, "- Voltaje critico: %.2f V, muy fuera del rango %.0f-%.0f V.\n",
                m->voltaje, VOLTAJE_MIN, VOLTAJE_MAX);
        strcat(texto, linea);
    } else if (m->voltaje < VOLTAJE_MIN || m->voltaje > VOLTAJE_MAX) {
        nivel = 1;
        sprintf(linea, "- Voltaje fuera del rango normal: %.2f V (rango %.0f-%.0f V).\n",
                m->voltaje, VOLTAJE_MIN, VOLTAJE_MAX);
        strcat(texto, linea);
    }

    /* Consumo: potencia por encima del limite */
    if (m->potencia > LIMITE_CONSUMO) {
        if (nivel < 1) {
            nivel = 1;
        }
        sprintf(linea, "- Consumo alto: %.2f W supera el limite de %.0f W.\n",
                m->potencia, LIMITE_CONSUMO);
        strcat(texto, linea);
    }

    /* Horas de uso: demasiadas horas al dia */
    if (m->horas > HORAS_MAX) {
        if (nivel < 1) {
            nivel = 1;
        }
        sprintf(linea, "- Uso prolongado: %.1f h, mas de %.0f h al dia.\n",
                m->horas, HORAS_MAX);
        strcat(texto, linea);
    }

    /* Si no hubo observaciones, se indica que todo esta bien */
    if (nivel == 0) {
        strcpy(texto, "- Sin observaciones. El equipo opera dentro de los rangos.\n");
    }
    return nivel;
}

/* Muestra el estado y el diagnostico de todos los equipos */
void mostrarDiagnosticos(struct Medicion lista[], int total) {
    char texto[300];
    int nivel;
    int i;

    if (total == 0) {
        printf("No hay mediciones.\n");
        return;
    }

    for (i = 0; i < total; i++) {
        nivel = diagnosticarMedicion(&lista[i], texto);
        if (nivel == 2) {
            printf("\n%s [CRITICO]\n", lista[i].nombre);
        } else if (nivel == 1) {
            printf("\n%s [ALERTA]\n", lista[i].nombre);
        } else {
            printf("\n%s [NORMAL]\n", lista[i].nombre);
        }
        printf("%s", texto);
    }
}

#endif

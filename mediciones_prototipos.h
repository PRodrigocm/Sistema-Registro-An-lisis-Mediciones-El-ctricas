/* mediciones_prototipos.h
   Prototipos de las funciones que estan en mediciones.h.
   Se declaran aqui para que el orden de las funciones no importe. */

#ifndef MEDICIONES_PROTOTIPOS_H
#define MEDICIONES_PROTOTIPOS_H

/* Declaracion anticipada de la estructura (su definicion esta en mediciones.h) */
struct Medicion;

float calcularPotencia(float voltaje, float corriente);
float calcularResistencia(float voltaje, float corriente);
float calcularEnergia(float potencia, float horas);
float calcularCosto(float energia);
float calcularAhorro(float costo, float horas, float horasMenos);
int clasificarConsumo(float potencia);
void calcularTodo(struct Medicion *m);
void generarCodigoUnico(char nombre[], char salida[]);
void limpiarLinea(void);
void leerLinea(char texto[], int largo);
void ingresarMedicion(struct Medicion *m);
void mostrarMedicion(const struct Medicion *m);
void mostrarCodigoNombre(const struct Medicion *m);
int buscarPorCodigo(struct Medicion *lista, int total, char codigo[]);
void mostrarResumen(struct Medicion *lista, int total);
int diagnosticarMedicion(const struct Medicion *m, char texto[]);
void mostrarDiagnosticos(struct Medicion *lista, int total);

#endif

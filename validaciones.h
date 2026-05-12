#ifndef VALIDACIONES_H
#define VALIDACIONES_H

#include <stdio.h>
#include <ctype.h>

/** Limpia el buffer del teclado (evita lecturas sucias) */
void limpiarBuffer(void);

/** Valida que el nombre no esté vacío y contenga caracteres alfanuméricos */
int esNombreValido(const char *nombre);

/** Lee un entero asegurando que sea mayor a 0 y manejando errores de entrada */
int leerEnteroPositivo(const char *mensaje);

/** Lee un entero asegurando que sea mayor o igual a 0 (para edición) */
int leerEnteroMayorIgualCero(const char *mensaje);

/** Lee un flotante asegurando que sea mayor a 0 y manejando errores de entrada */
float leerFlotantePositivo(const char *mensaje);

/** Lee un flotante asegurando que sea mayor o igual a 0 (para edición) */
float leerFlotanteMayorIgualCero(const char *mensaje);

/** Lee la opción del menú principal con un rango especificado */
int leerOpcionMenu(int min, int max);

/** Lee un nombre por consola y lo valida (repite hasta que sea válido) */
void leerNombreValidado(const char *mensaje, char *buffer, int maxLen);

#endif /* VALIDACIONES_H */

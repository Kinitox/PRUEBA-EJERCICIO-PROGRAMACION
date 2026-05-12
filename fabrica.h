/*
 * ============================================================
 *  fabrica.h
 *  Prototipos de funciones, constantes y declaraciones globales
 *  del sistema de optimización de producción.
 * ============================================================
 *  Restricciones aplicadas:
 *    - Sin structs ni archivos
 *    - Arreglos paralelos para los datos de productos
 *    - Punteros para paso por referencia en cálculos
 *    - Búsqueda lineal propia (sin funciones predefinidas)
 * ============================================================
 */

#ifndef FABRICA_H
#define FABRICA_H

#include <stdio.h>
#include <string.h>
#include "validaciones.h"

/* ── Constantes del sistema ─────────────────────────────── */
#define MAX_PRODUCTOS    5      /* Número fijo de productos   */
#define MAX_NOMBRE       50     /* Longitud máxima del nombre */

/* Límites de la línea de producción */
#define TIEMPO_DISPONIBLE    480.0f  /* minutos/día (8 h × 60) */
#define RECURSOS_DISPONIBLES 1000.0f /* unidades de recurso    */

/* ── Prototipos: Ingreso y validación ───────────────────── */

/**
 * ingresarProductos
 * Solicita al usuario los datos de los MAX_PRODUCTOS productos.
 *
 * @param nombres        Arreglo de cadenas con los nombres
 * @param cantidades     Arreglo con las cantidades demandadas
 * @param tiemposFab     Arreglo con el tiempo de fabricación por unidad (min)
 * @param recursosProd   Arreglo con los recursos por unidad
 * @param ingresados     Puntero al contador de productos ingresados
 */
void ingresarProductos(char   nombres[][MAX_NOMBRE],
                       int    cantidades[],
                       float  tiemposFab[],
                       float  recursosProd[],
                       int   *ingresados);

/* ── Prototipos: Búsqueda ───────────────────────────────── */

/**
 * buscarProducto
 * Búsqueda lineal por nombre (implementación propia).
 *
 * @param nombres    Arreglo de nombres
 * @param ingresados Cantidad de productos válidos
 * @param objetivo   Nombre a buscar
 * @return           Índice encontrado, o -1 si no existe
 */
int buscarProducto(char  nombres[][MAX_NOMBRE],
                   int   ingresados,
                   const char *objetivo);

/* ── Prototipos: Edición y eliminación ──────────────────── */

/**
 * editarProducto
 * Busca un producto y permite modificar sus datos.
 */
void editarProducto(char  nombres[][MAX_NOMBRE],
                    int   cantidades[],
                    float tiemposFab[],
                    float recursosProd[],
                    int   ingresados);

/**
 * eliminarProducto
 * Busca un producto y lo elimina desplazando el arreglo.
 *
 * @param ingresados  Puntero al contador (se decrementa al eliminar)
 */
void eliminarProducto(char  nombres[][MAX_NOMBRE],
                      int   cantidades[],
                      float tiemposFab[],
                      float recursosProd[],
                      int  *ingresados);

/* ── Prototipos: Cálculos (usan punteros por referencia) ── */

/**
 * calcularTotales
 * Calcula el tiempo total y los recursos totales necesarios.
 * Usa punteros para devolver los resultados por referencia.
 *
 * @param cantidades      Arreglo de cantidades demandadas
 * @param tiemposFab      Arreglo de tiempos por unidad
 * @param recursosProd    Arreglo de recursos por unidad
 * @param ingresados      Cantidad de productos válidos
 * @param tiempoTotal     Puntero donde se escribe el tiempo total
 * @param recursosTotal   Puntero donde se escriben los recursos totales
 */
void calcularTotales(int    cantidades[],
                     float  tiemposFab[],
                     float  recursosProd[],
                     int    ingresados,
                     float *tiempoTotal,
                     float *recursosTotal);

/**
 * verificarCapacidad
 * Determina si la fábrica puede satisfacer la demanda.
 *
 * @param tiempoTotal    Tiempo total requerido
 * @param recursosTotal  Recursos totales requeridos
 */
void verificarCapacidad(float tiempoTotal, float recursosTotal);

/* ── Prototipos: Visualización ──────────────────────────── */

/**
 * mostrarProductos
 * Muestra en tabla todos los productos y sus datos actuales.
 */
void mostrarProductos(char  nombres[][MAX_NOMBRE],
                      int   cantidades[],
                      float tiemposFab[],
                      float recursosProd[],
                      int   ingresados);

/**
 * mostrarResumen
 * Muestra el reporte completo de producción.
 */
void mostrarResumen(char  nombres[][MAX_NOMBRE],
                    int   cantidades[],
                    float tiemposFab[],
                    float recursosProd[],
                    int   ingresados);

/* ── Prototipos: Utilidades ─────────────────────────────── */

/** Imprime una línea separadora decorativa */
void imprimirSeparador(void);

#endif /* FABRICA_H */

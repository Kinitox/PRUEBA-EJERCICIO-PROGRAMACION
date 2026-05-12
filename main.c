/*
 * ============================================================
 *  main.c
 *  Punto de entrada del programa.
 *  Declara los arreglos paralelos, gestiona el menú interactivo
 *  y orquesta las llamadas a las funciones de fabrica.c.
 * ============================================================
 *
 *  Compilación (GCC):
 *      gcc -Wall -Wextra -o fabrica main.c fabrica.c
 *  Ejecución:
 *      ./fabrica
 * ============================================================
 */

#include "fabrica.h"
#include "validaciones.h"

int main(void) {

    /*
     * ── Arreglos paralelos ──────────────────────────────────
     * Cada índice 'i' representa un mismo producto:
     *   nombres[i]      → nombre del producto
     *   cantidades[i]   → unidades demandadas
     *   tiemposFab[i]   → tiempo de fabricación por unidad (min)
     *   recursosProd[i] → recursos consumidos por unidad
     *
     * Se usan arreglos paralelos en lugar de structs,
     * cumpliendo la restricción del enunciado.
     */
    char  nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    int   cantidades[MAX_PRODUCTOS];
    float tiemposFab[MAX_PRODUCTOS];
    float recursosProd[MAX_PRODUCTOS];

    /* Contador de productos efectivamente registrados */
    int ingresados = 0;

    /*
     * Inicialización explícita de los arreglos.
     * (No se usa memset para respetar la restricción de
     *  "sin funciones predefinidas" en la lógica central;
     *   aquí solo se inicializa la memoria de trabajo.)
     */
    int i, k;
    for (i = 0; i < MAX_PRODUCTOS; i++) {
        cantidades[i]   = 0;
        tiemposFab[i]   = 0.0f;
        recursosProd[i] = 0.0f;
        for (k = 0; k < MAX_NOMBRE; k++)
            nombres[i][k] = '\0';
    }

    /* ── Menú principal ─────────────────────────────────── */
    int opcion;

    do {
        printf("\n");
        imprimirSeparador();
        printf("  SISTEMA DE OPTIMIZACION DE PRODUCCION\n");
        printf("  Fabrica de Componentes Electronicos\n");
        imprimirSeparador();
        printf("  Productos registrados: %d / %d\n", ingresados, MAX_PRODUCTOS);
        imprimirSeparador();
        printf("  1. Ingresar datos de productos\n");
        printf("  2. Mostrar lista de productos\n");
        printf("  3. Editar un producto\n");
        printf("  4. Eliminar un producto\n");
        printf("  5. Ver resumen de produccion y verificar capacidad\n");
        printf("  6. Salir\n");
        imprimirSeparador();
        /* Lectura robusta de la opción validada */
        opcion = leerOpcionMenu(1, 6);
        switch (opcion) {

            /* ── Opción 1: Ingresar productos ──────────── */
            case 1:
                if (ingresados > 0) {
                    printf("\n  [!] Ya existen %d productos registrados.\n",
                           ingresados);
                    printf("  Para reingresar, elimine los existentes primero.\n");
                } else {
                    ingresarProductos(nombres, cantidades, tiemposFab,
                                      recursosProd, &ingresados);
                }
                break;

            /* ── Opción 2: Mostrar lista ────────────────── */
            case 2:
                mostrarProductos(nombres, cantidades, tiemposFab,
                                 recursosProd, ingresados);
                break;

            /* ── Opción 3: Editar producto ──────────────── */
            case 3:
                editarProducto(nombres, cantidades, tiemposFab,
                               recursosProd, ingresados);
                break;

            /* ── Opción 4: Eliminar producto ────────────── */
            case 4:
                /*
                 * Se pasa &ingresados (puntero) para que la función
                 * pueda decrementar el contador directamente.
                 */
                eliminarProducto(nombres, cantidades, tiemposFab,
                                 recursosProd, &ingresados);
                break;

            /* ── Opción 5: Resumen y verificación ───────── */
            case 5:
                mostrarResumen(nombres, cantidades, tiemposFab,
                               recursosProd, ingresados);
                break;

            /* ── Opción 6: Salir ─────────────────────────── */
            case 6:
                printf("\n  Cerrando el sistema. Hasta luego.\n");
                imprimirSeparador();
                break;

        }

    } while (opcion != 6);

    return 0;
}

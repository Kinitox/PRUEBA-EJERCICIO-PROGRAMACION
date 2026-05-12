/*
 * ============================================================
 *  fabrica.c
 *  Implementación de todas las funciones del sistema de
 *  optimización de producción de componentes electrónicos.
 * ============================================================
 */

#include "fabrica.h"

/* ============================================================
 *  UTILIDADES
 * ============================================================ */

/**
 * imprimirSeparador
 * Dibuja una línea de guiones para separar secciones en pantalla.
 */
void imprimirSeparador(void) {
    printf("------------------------------------------------------------\n");
}




/* ============================================================
 *  INGRESO DE DATOS
 * ============================================================ */

/**
 * ingresarProductos
 * Itera sobre los MAX_PRODUCTOS slots y solicita al usuario:
 *   - Nombre del producto
 *   - Cantidad demandada (unidades)
 *   - Tiempo de fabricación por unidad (minutos)
 *   - Recursos consumidos por unidad
 *
 * Al finalizar, actualiza el contador *ingresados.
 */
void ingresarProductos(char   nombres[][MAX_NOMBRE],
                       int    cantidades[],
                       float  tiemposFab[],
                       float  recursosProd[],
                       int   *ingresados) {

    int i;
    printf("\n");
    imprimirSeparador();
    printf("  INGRESO DE DATOS DE PRODUCTOS\n");
    imprimirSeparador();
    printf("  Se registraran %d productos.\n\n", MAX_PRODUCTOS);

    for (i = 0; i < MAX_PRODUCTOS; i++) {
        printf("--- Producto %d ---\n", i + 1);

        /* ── Nombre ─────────────────────────────────────────── */
        leerNombreValidado("  Nombre: ", nombres[i], MAX_NOMBRE);

        /* ── Cantidad demandada ──────────────────────────────── */
        cantidades[i] = leerEnteroPositivo("  Cantidad demandada (unidades): ");

        /* ── Tiempo de fabricación ───────────────────────────── */
        tiemposFab[i] = leerFlotantePositivo("  Tiempo de fabricacion por unidad (min): ");

        /* ── Recursos por unidad ─────────────────────────────── */
        recursosProd[i] = leerFlotantePositivo("  Recursos por unidad: ");

        printf("\n");
    }

    /* Actualiza el contador por referencia */
    *ingresados = MAX_PRODUCTOS;

    printf("  [OK] Datos de %d productos registrados correctamente.\n",
           *ingresados);
    imprimirSeparador();
}


/* ============================================================
 *  BÚSQUEDA LINEAL (implementación propia, sin funciones estándar)
 * ============================================================ */

/**
 * compararNombres  (función auxiliar interna, no expuesta en .h)
 * Compara dos cadenas carácter a carácter.
 * Devuelve 1 si son iguales, 0 si difieren.
 * No usa strcmp —cumple la restricción de "sin funciones predefinidas
 * para búsqueda/ordenamiento".
 */
static int compararNombres(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    /* Ambas deben terminar al mismo tiempo para ser iguales */
    return (a[i] == '\0' && b[i] == '\0');
}

/**
 * buscarProducto
 * Búsqueda lineal: recorre el arreglo de nombres desde el índice 0
 * hasta ingresados-1 y retorna el primer índice cuyo nombre coincida
 * con 'objetivo'. Retorna -1 si no se encontró.
 */
int buscarProducto(char  nombres[][MAX_NOMBRE],
                   int   ingresados,
                   const char *objetivo) {
    int i;
    for (i = 0; i < ingresados; i++) {
        if (compararNombres(nombres[i], objetivo)) {
            return i;   /* encontrado */
        }
    }
    return -1;          /* no encontrado */
}


/* ============================================================
 *  EDICIÓN
 * ============================================================ */

/**
 * editarProducto
 * Pide al usuario el nombre del producto a editar, lo busca
 * con buscarProducto (búsqueda lineal) y, si lo encuentra,
 * permite actualizar todos sus campos.
 */
void editarProducto(char  nombres[][MAX_NOMBRE],
                    int   cantidades[],
                    float tiemposFab[],
                    float recursosProd[],
                    int   ingresados) {

    char objetivo[MAX_NOMBRE];
    int  idx;

    if (ingresados == 0) {
        printf("\n  [!] No hay productos registrados.\n");
        return;
    }

    printf("\n");
    imprimirSeparador();
    printf("  EDICION DE PRODUCTO\n");
    imprimirSeparador();

    leerNombreValidado("  Ingrese el nombre del producto a editar: ", objetivo, MAX_NOMBRE);

    /* Búsqueda lineal */
    idx = buscarProducto(nombres, ingresados, objetivo);

    if (idx == -1) {
        printf("  [!] Producto \"%s\" no encontrado.\n", objetivo);
        imprimirSeparador();
        return;
    }

    printf("\n  Producto encontrado en posicion %d.\n", idx + 1);
    printf("  Datos actuales: Cant=%d | TFab=%.2f min | RecProd=%.2f\n\n",
           cantidades[idx], tiemposFab[idx], recursosProd[idx]);

    /* ── Nuevo nombre ────────────────────────────────────── */
    printf("  Nuevo nombre (Enter para conservar \"%s\"): ", nombres[idx]);
    char nuevoNombre[MAX_NOMBRE];
    int nombreValido = 0;
    do {
        fgets(nuevoNombre, MAX_NOMBRE, stdin);
        int nlen = 0;
        while (nuevoNombre[nlen] != '\0') nlen++;
        if (nlen > 0 && nuevoNombre[nlen - 1] == '\n') {
            nuevoNombre[nlen - 1] = '\0';
        } else if (nlen == MAX_NOMBRE - 1) {
            limpiarBuffer();
        }

        if (nuevoNombre[0] == '\0') {
            nombreValido = 1; /* Conservar */
        } else if (!esNombreValido(nuevoNombre)) {
            printf("  [!] Error: El nombre no puede contener solo espacios. Intente de nuevo: ");
        } else {
            nombreValido = 1;
            /* Solo actualiza si el usuario escribió algo válido */
            int k = 0;
            while (nuevoNombre[k] != '\0' && k < MAX_NOMBRE - 1) {
                nombres[idx][k] = nuevoNombre[k];
                k++;
            }
            nombres[idx][k] = '\0';
        }
    } while (!nombreValido);

    /* ── Nueva cantidad ──────────────────────────────────── */
    char msjCant[100];
    sprintf(msjCant, "  Nueva cantidad (0 para conservar %d): ", cantidades[idx]);
    int nuevaCant = leerEnteroMayorIgualCero(msjCant);
    if (nuevaCant > 0) cantidades[idx] = nuevaCant;

    /* ── Nuevo tiempo de fabricación ─────────────────────── */
    char msjTiempo[150];
    sprintf(msjTiempo, "  Nuevo tiempo fabricacion/unidad (0 para conservar %.2f): ", tiemposFab[idx]);
    float nuevoTiempo = leerFlotanteMayorIgualCero(msjTiempo);
    if (nuevoTiempo > 0) tiemposFab[idx] = nuevoTiempo;

    /* ── Nuevo recurso por unidad ────────────────────────── */
    char msjRecurso[150];
    sprintf(msjRecurso, "  Nuevo recurso/unidad (0 para conservar %.2f): ", recursosProd[idx]);
    float nuevoRecurso = leerFlotanteMayorIgualCero(msjRecurso);
    if (nuevoRecurso > 0) recursosProd[idx] = nuevoRecurso;

    printf("\n  [OK] Producto \"%s\" actualizado correctamente.\n",
           nombres[idx]);
    imprimirSeparador();
}


/* ============================================================
 *  ELIMINACIÓN
 * ============================================================ */

/**
 * eliminarProducto
 * Busca el producto por nombre y lo elimina desplazando hacia
 * la izquierda todos los elementos posteriores en cada arreglo
 * paralelo. Decrementa *ingresados.
 *
 * El desplazamiento se implementa manualmente (sin memmove)
 * para cumplir la restricción de no usar funciones predefinidas
 * de manipulación de datos.
 */
void eliminarProducto(char  nombres[][MAX_NOMBRE],
                      int   cantidades[],
                      float tiemposFab[],
                      float recursosProd[],
                      int  *ingresados) {

    char objetivo[MAX_NOMBRE];
    int  idx, i, k;

    if (*ingresados == 0) {
        printf("\n  [!] No hay productos registrados.\n");
        return;
    }

    printf("\n");
    imprimirSeparador();
    printf("  ELIMINACION DE PRODUCTO\n");
    imprimirSeparador();

    leerNombreValidado("  Ingrese el nombre del producto a eliminar: ", objetivo, MAX_NOMBRE);

    idx = buscarProducto(nombres, *ingresados, objetivo);

    if (idx == -1) {
        printf("  [!] Producto \"%s\" no encontrado.\n", objetivo);
        imprimirSeparador();
        return;
    }

    printf("  Producto \"%s\" encontrado. Eliminando...\n", nombres[idx]);

    /*
     * Desplazamiento manual: cada elemento i recibe el valor
     * del elemento i+1, "pisando" el registro eliminado.
     */
    for (i = idx; i < *ingresados - 1; i++) {
        /* Copiar nombre carácter a carácter */
        k = 0;
        while (nombres[i + 1][k] != '\0' && k < MAX_NOMBRE - 1) {
            nombres[i][k] = nombres[i + 1][k];
            k++;
        }
        nombres[i][k] = '\0';

        cantidades[i]   = cantidades[i + 1];
        tiemposFab[i]   = tiemposFab[i + 1];
        recursosProd[i] = recursosProd[i + 1];
    }

    /* Limpia el último slot (ahora duplicado) */
    nombres[*ingresados - 1][0] = '\0';
    cantidades[*ingresados - 1]   = 0;
    tiemposFab[*ingresados - 1]   = 0.0f;
    recursosProd[*ingresados - 1] = 0.0f;

    (*ingresados)--;  /* actualiza contador por referencia */

    printf("  [OK] Producto eliminado. Total de productos: %d\n",
           *ingresados);
    imprimirSeparador();
}


/* ============================================================
 *  CÁLCULOS  (uso de punteros para retorno por referencia)
 * ============================================================ */

/**
 * calcularTotales
 * Recorre los arreglos paralelos y acumula:
 *   tiempoTotal   = Σ (cantidades[i] × tiemposFab[i])
 *   recursosTotal = Σ (cantidades[i] × recursosProd[i])
 *
 * Los resultados se escriben a través de los punteros recibidos,
 * cumpliendo el requisito de paso de parámetros por referencia.
 */
void calcularTotales(int    cantidades[],
                     float  tiemposFab[],
                     float  recursosProd[],
                     int    ingresados,
                     float *tiempoTotal,
                     float *recursosTotal) {
    int i;
    *tiempoTotal   = 0.0f;   /* inicializa a través del puntero */
    *recursosTotal = 0.0f;

    for (i = 0; i < ingresados; i++) {
        *tiempoTotal   += (float)cantidades[i] * tiemposFab[i];
        *recursosTotal += (float)cantidades[i] * recursosProd[i];
    }
}

/**
 * verificarCapacidad
 * Compara los totales calculados con los límites de la fábrica
 * (constantes definidas en fabrica.h) e informa si la demanda
 * puede cubrirse.
 */
void verificarCapacidad(float tiempoTotal, float recursosTotal) {
    int tiempoOk    = (tiempoTotal    <= TIEMPO_DISPONIBLE);
    int recursosOk  = (recursosTotal  <= RECURSOS_DISPONIBLES);

    printf("\n");
    imprimirSeparador();
    printf("  VERIFICACION DE CAPACIDAD\n");
    imprimirSeparador();

    printf("  Tiempo total requerido : %8.2f min   |  Disponible: %.2f min   -> %s\n",
           tiempoTotal,
           TIEMPO_DISPONIBLE,
           tiempoOk ? "[OK] SUFICIENTE" : "[!!] INSUFICIENTE");

    printf("  Recursos totales req.  : %8.2f u.    |  Disponible: %.2f u.   -> %s\n",
           recursosTotal,
           RECURSOS_DISPONIBLES,
           recursosOk ? "[OK] SUFICIENTE" : "[!!] INSUFICIENTE");

    printf("\n");
    if (tiempoOk && recursosOk) {
        printf("  *** La fabrica PUEDE cumplir con la demanda. ***\n");
    } else {
        printf("  *** La fabrica NO PUEDE cumplir con la demanda. ***\n");
        if (!tiempoOk)
            printf("      Exceso de tiempo   : %.2f min\n",
                   tiempoTotal - TIEMPO_DISPONIBLE);
        if (!recursosOk)
            printf("      Exceso de recursos : %.2f u.\n",
                   recursosTotal - RECURSOS_DISPONIBLES);
    }
    imprimirSeparador();
}


/* ============================================================
 *  VISUALIZACIÓN
 * ============================================================ */

/**
 * mostrarProductos
 * Presenta en pantalla una tabla con todos los productos
 * registrados y sus datos individuales.
 */
void mostrarProductos(char  nombres[][MAX_NOMBRE],
                      int   cantidades[],
                      float tiemposFab[],
                      float recursosProd[],
                      int   ingresados) {
    int i;

    printf("\n");
    imprimirSeparador();
    printf("  LISTA DE PRODUCTOS REGISTRADOS  (%d / %d)\n",
           ingresados, MAX_PRODUCTOS);
    imprimirSeparador();

    if (ingresados == 0) {
        printf("  (Sin productos ingresados)\n");
        imprimirSeparador();
        return;
    }

    printf("  %-3s  %-20s  %8s  %10s  %10s\n",
           "#", "Nombre", "Cantidad", "T.Fab(min)", "Recursos");
    imprimirSeparador();

    for (i = 0; i < ingresados; i++) {
        printf("  %-3d  %-20s  %8d  %10.2f  %10.2f\n",
               i + 1,
               nombres[i],
               cantidades[i],
               tiemposFab[i],
               recursosProd[i]);
    }
    imprimirSeparador();
}

/**
 * mostrarResumen
 * Calcula los totales mediante calcularTotales y luego muestra
 * tanto la tabla de productos como el reporte de capacidad.
 */
void mostrarResumen(char  nombres[][MAX_NOMBRE],
                    int   cantidades[],
                    float tiemposFab[],
                    float recursosProd[],
                    int   ingresados) {

    float tiempoTotal   = 0.0f;
    float recursosTotal = 0.0f;
    int   i;

    if (ingresados == 0) {
        printf("\n  [!] No hay productos registrados para generar el resumen.\n");
        return;
    }

    /* Llama a calcularTotales pasando punteros (&) para recibir resultados */
    calcularTotales(cantidades, tiemposFab, recursosProd,
                    ingresados, &tiempoTotal, &recursosTotal);

    /* ── Tabla de detalle por producto ───────────────────── */
    printf("\n");
    imprimirSeparador();
    printf("  RESUMEN DETALLADO DE PRODUCCION\n");
    imprimirSeparador();
    printf("  %-20s  %8s  %12s  %12s\n",
           "Producto", "Cant.", "T.Total(min)", "Rec.Total");
    imprimirSeparador();

    for (i = 0; i < ingresados; i++) {
        float tProd = (float)cantidades[i] * tiemposFab[i];
        float rProd = (float)cantidades[i] * recursosProd[i];
        printf("  %-20s  %8d  %12.2f  %12.2f\n",
               nombres[i], cantidades[i], tProd, rProd);
    }

    imprimirSeparador();
    printf("  %-20s  %8s  %12.2f  %12.2f\n",
           "TOTALES", "---", tiempoTotal, recursosTotal);
    imprimirSeparador();

    /* ── Verificación de capacidad ───────────────────────── */
    verificarCapacidad(tiempoTotal, recursosTotal);
}

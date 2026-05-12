#include "validaciones.h"

void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int esNombreValido(const char *nombre) {
    int i = 0;
    int tieneAlfanumerico = 0;
    while (nombre[i] != '\0') {
        if (isalnum((unsigned char)nombre[i])) {
            tieneAlfanumerico = 1;
            break;
        }
        i++;
    }
    return tieneAlfanumerico;
}

void leerNombreValidado(const char *mensaje, char *buffer, int maxLen) {
    int valido = 0;
    do {
        printf("%s", mensaje);
        fgets(buffer, maxLen, stdin);

        /* Elimina el salto de línea al final si existe */
        int len = 0;
        while (buffer[len] != '\0') len++;
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else if (len == maxLen - 1) {
            /* Si no hay salto de línea y se llenó el buffer, limpiar el resto */
            limpiarBuffer();
        }

        if (!esNombreValido(buffer)) {
            printf("  [!] Error: El nombre no puede estar vacio ni contener solo espacios.\n");
        } else {
            valido = 1;
        }
    } while (!valido);
}

int leerEnteroPositivo(const char *mensaje) {
    char linea[64];
    int  valor;
    int  i;
    int  valido;
    do {
        printf("%s", mensaje);
        if (fgets(linea, sizeof(linea), stdin) == NULL) continue;

        /* Verificar que la línea no contenga punto decimal ni letra */
        valido = 1;
        for (i = 0; linea[i] != '\0' && linea[i] != '\n'; i++) {
            if (linea[i] == '.' || linea[i] == ',') { valido = 0; break; }
            if (linea[i] != '-' && (linea[i] < '0' || linea[i] > '9')) { valido = 0; break; }
        }

        if (!valido || sscanf(linea, "%d", &valor) != 1 || valor <= 0) {
            printf("  [!] Error: Debe ingresar un numero entero estrictamente mayor a 0.\n");
        } else {
            break;
        }
    } while (1);
    return valor;
}

int leerEnteroMayorIgualCero(const char *mensaje) {
    char linea[64];
    int  valor;
    int  i;
    int  valido;
    do {
        printf("%s", mensaje);
        if (fgets(linea, sizeof(linea), stdin) == NULL) continue;

        /* Verificar que la línea no contenga punto decimal ni letra */
        valido = 1;
        for (i = 0; linea[i] != '\0' && linea[i] != '\n'; i++) {
            if (linea[i] == '.' || linea[i] == ',') { valido = 0; break; }
            if (linea[i] != '-' && (linea[i] < '0' || linea[i] > '9')) { valido = 0; break; }
        }

        if (!valido || sscanf(linea, "%d", &valor) != 1 || valor < 0) {
            printf("  [!] Error: Debe ingresar un numero entero mayor o igual a 0.\n");
        } else {
            break;
        }
    } while (1);
    return valor;
}

float leerFlotantePositivo(const char *mensaje) {
    float valor;
    int leidos;
    do {
        printf("%s", mensaje);
        leidos = scanf("%f", &valor);
        if (leidos != 1 || valor <= 0.0f) {
            printf("  [!] Error: Debe ingresar un numero mayor a 0.\n");
            limpiarBuffer();
        } else {
            limpiarBuffer(); /* Consumir el salto de línea residual */
            break;
        }
    } while (1);
    return valor;
}

float leerFlotanteMayorIgualCero(const char *mensaje) {
    float valor;
    int leidos;
    do {
        printf("%s", mensaje);
        leidos = scanf("%f", &valor);
        if (leidos != 1 || valor < 0.0f) {
            printf("  [!] Error: Debe ingresar un numero flotante mayor o igual a 0.\n");
            limpiarBuffer();
        } else {
            limpiarBuffer(); /* Consumir el salto de línea residual */
            break;
        }
    } while (1);
    return valor;
}

int leerOpcionMenu(int min, int max) {
    char linea[64];
    int  opcion;
    int  i;
    int  valido;
    do {
        printf("  Seleccione una opcion: ");
        if (fgets(linea, sizeof(linea), stdin) == NULL) continue;

        valido = 1;
        for (i = 0; linea[i] != '\0' && linea[i] != '\n'; i++) {
            if (linea[i] == '.' || linea[i] == ',') { valido = 0; break; }
            if (linea[i] < '0' || linea[i] > '9') { valido = 0; break; }
        }

        if (!valido || sscanf(linea, "%d", &opcion) != 1 || opcion < min || opcion > max) {
            printf("\n  [!] Opcion invalida. Ingrese un numero del %d al %d.\n", min, max);
        } else {
            break;
        }
    } while (1);
    return opcion;
}

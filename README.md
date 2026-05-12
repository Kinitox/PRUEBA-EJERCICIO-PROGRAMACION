# PRUEBA-EJERCICIO-PROGRAMACION
# Optimización de Producción - Fábrica de Componentes Electrónicos 🏭

Este proyecto consiste en un sistema computacional desarrollado en **Lenguaje C** diseñado para gestionar la producción de una fábrica de componentes electrónicos. El objetivo principal es determinar la viabilidad de fabricar cinco productos distintos bajo restricciones estrictas de tiempo y recursos.

Este software fue desarrollado como parte de la evaluación práctica para la materia de **Programación 1** en la **Universidad de las Américas (UDLA)**.

## 🛠️ Características Técnicas

El código sigue estándares estrictos de ingeniería de software y cumple con las siguientes restricciones académicas:
* **Sin Estructuras (structs):** Los datos se gestionan mediante **arreglos paralelos**, lo que requiere una manipulación precisa de los índices de memoria.
* **Sin Persistencia de Archivos:** Todo el procesamiento ocurre en la memoria RAM durante la ejecución.
* **Paso por Referencia:** Se utilizan **punteros** para que las funciones de cálculo puedan devolver múltiples valores (tiempo total y recursos totales) de forma eficiente.
* **Algoritmos Propios:** Se implementó una **búsqueda lineal manual** (carácter por carácter) y lógica de eliminación por desplazamiento, sin el uso de funciones de librerías estándar como `strcmp`.
* **Descomposición Modular:** El código está organizado en archivos de cabecera (`.h`) e implementación (`.c`) para facilitar su mantenimiento.

## 📁 Estructura del Proyecto

* `main.c`: Orquestador del menú principal y flujo del programa.
* `fabrica.c`: Implementación de la lógica de negocio (CRUD, cálculos y búsqueda).
* `fabrica.h`: Definición de constantes, prototipos de funciones y contratos del sistema.
* `validaciones.c`: Funciones defensivas para asegurar ingresos de datos correctos (utilizando `<ctype.h>`).
* `validaciones.h`: Interfaz del módulo de validación.

## 🚀 Instalación y Ejecución

Para compilar y ejecutar este proyecto, asegúrate de tener instalado el compilador `gcc`.

1. Clona el repositorio:
   ```bash
   git clone (https://github.com/Kinitox/PRUEBA-EJERCICIO-PROGRAMACION.git)

2. Compila el programa:
   ```bash
   gcc main.c fabrica.c validaciones.c -o main.exe

3. Ejecuta el sistema:
   ```bash
   .\main.exe
   

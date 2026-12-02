/** @description: Programa de prueba unitaria simple para verificar el funcionamiento de suma_lenta. */

/*
 * Trabajo Practico 1 - Ejercicio
 * Profesor Martín René Vilugrón - mrvilugron@unrn.edu.ar
 * Programación 1 - Ingenieria en Computación - UNRN Andina
 * Cohorte 2024
 */

// Incluye el prototipo de suma_lenta
#include "ejercicio.h"
#include <stdio.h>

int main()
{
    int valor_uno;
    int valor_dos;
    int resultado;

    // Caso de prueba básico con operandos positivos
    valor_uno = 10;
    valor_dos = 5;

    resultado = suma_lenta(valor_uno, valor_dos);
    printf("%d+%d=%d\n", valor_uno, valor_dos, resultado);
    return 0;
}

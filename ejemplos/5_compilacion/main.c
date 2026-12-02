/** @description: Programa principal que ejercita la función suma_lenta con distintos signos de operandos. */

/*
 * Trabajo Practico 1 - Ejercicio
 * Profesor Martín René Vilugrón - mrvilugron@unrn.edu.ar
 * Programación 1 - Ingenieria en Computación - UNRN Andina
 * Cohorte 2024
 */

// Incluye la declaración de suma_lenta desde su cabecera
#include "ejercicio.h"
#include <stdio.h>

int main()
{
    printf("Ejercicio 1\n");
    int valor_uno;
    int valor_dos;
    int resultado;

    // Caso 1: ambos positivos
    valor_uno = 10;
    valor_dos = 5;

    resultado = suma_lenta(valor_uno, valor_dos);
    printf("%d+%d=%d\n", valor_uno, valor_dos, resultado);

    // Caso 2: ambos negativos
    valor_uno = -10;
    valor_dos = -5;

    resultado = suma_lenta(valor_uno, valor_dos);
    printf("%d+%d=%d\n", valor_uno, valor_dos, resultado);

    // Caso 3: opuestos (resultado cero)
    valor_uno = 10;
    valor_dos = -10;

    resultado = suma_lenta(valor_uno, valor_dos);
    printf("%d+%d=%d\n", valor_uno, valor_dos, resultado);

    // Caso 4: negativo mayor en módulo más positivo
    valor_uno = -10;
    valor_dos = 5;

    resultado = suma_lenta(valor_uno, valor_dos);
    printf("%d+%d=%d\n", valor_uno, valor_dos, resultado);
    return 0;
}

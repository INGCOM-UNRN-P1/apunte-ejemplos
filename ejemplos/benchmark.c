/** @description: Programa de benchmark con bucles anidados (10^9 iteraciones) que acumula un entero pasado por argumento en un arreglo de 10.000 elementos para medir rendimiento y optimizaciones del compilador. */
#include "stdint.h"
#include "stdio.h"
#include "stdlib.h"
int main(int argc, char **argv)
{
    int u = atoi(argv[1]);  // Get an input number from the command line
    int r = rand() % 10000; // Get a random integer 0 <= r < 10k
    int32_t a[10000] = {0}; // Array of 10k elements initialized to 0
    // Bucle externo de 10.000 iteraciones x bucle interno de 100.000 = 10^9 sumas
    for (int i = 0; i < 10000; i++)
    { // 10k outer loop iterations
        for (int j = 0; j < 100000; j++)
        { // 100k inner loop iterations, per outer loop iteration
            a[i] = a[i] + u; // Simple sum
        }
        a[i] += r; // Add a random value to each element in array
    }
    // Se imprime un elemento aleatorio para evitar que el compilador elimine el cálculo por código muerto
    printf("%d\n", a[r]); // Print out a single element from the array
}

/** @description: Programa con lazos sobre un arreglo para observar optimizaciones del compilador en ensamblador (-O0 vs -O3). */

#include <stdio.h>
// Macro que define la cantidad de elementos del arreglo
#define TAMAÑO 100

int main()
{
    int arreglo[TAMAÑO];
    // Inicializa cada posición del arreglo con su índice
    for (int i = 0; i < TAMAÑO; i++)
    {
        arreglo[i] = i;
    }
    // Acumula la suma de todos los elementos
    int suma = 0;
    for (int i = 0; i < TAMAÑO; i++)
    {
        suma += arreglo[i];
    }
    printf("Suma: %d\n", suma);
    return 0;
}

/*
Y para compilar:
gcc -S -O0 loop.c -o normal.s
gcc -S -O3 loop.c -o expandido.s
*/

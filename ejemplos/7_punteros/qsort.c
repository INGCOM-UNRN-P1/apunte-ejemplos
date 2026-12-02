/** @description: Ordenamiento de un arreglo de enteros con qsort usando punteros genéricos (const void *) y funciones comparadoras como callbacks. */

#include <stdio.h>
#include <stdlib.h>

// Comparador para orden ascendente: recibe punteros genéricos const void * y los castea a int *
int compara_menor_mayor(const void *_a, const void *_b)
{
    int a = *(int *)_a;
    int b = *(int *)_b;

    return a - b;
}

// Comparador para orden descendente: invierte el signo del comparador ascendente
int compara_mayor_menor(const void *_a, const void *_b)
{
    return -compara_menor_mayor(_a, _b);
}

void muestra(int largo, int *arreglo)
{
    for (int i = 0; i < largo; i++)
    {
        printf("%d ", arreglo[i]);
    }
    putchar('\n');
}

int main()
{
    int arreglo[10] = {15, 23, 32, 14, 15, 46, 67, 898, 49, 340};
    muestra(10, arreglo);
    // Pasa el puntero a la función comparadora como último argumento de qsort
    qsort(arreglo, 10, sizeof(int), &compara_mayor_menor);
    muestra(10, arreglo);
    return 0;
}

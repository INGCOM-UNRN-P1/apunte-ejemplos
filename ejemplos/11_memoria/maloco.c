/** @description: Uso de calloc para reservar memoria inicializada en cero y realloc para redimensionar dinámicamente el bloque. */

#include <stdio.h>
#include <stdlib.h>

// Rellena el arreglo dinámico con valores consecutivos a partir de 10
void rellena(int largo, int arreglo[])
{
    int i = 0;
    while (i < largo)
    {
        arreglo[i] = i + 10;
        i++;
    }
}

// Imprime los elementos del arreglo separado por comas
void imprime(int largo, int arreglo[])
{
    int i = 0;
    while (i < largo)
    {
        printf("%d, ", arreglo[i]);
        i++;
    }
    printf("\n");
}

int main()
{
    const int patron[] = {1, 2, 3, 4, 5, 6, 7, 8};

    // calloc reserva memoria para 10 enteros e inicializa todos los bytes en 0
    int *ptr_4 = (int *)calloc(10, sizeof(int));
    rellena(10, ptr_4);
    imprime(10, ptr_4);

    // realloc amplía el bloque a 30 enteros; el contenido nuevo queda sin inicializar
    ptr_4 = (int *)realloc(ptr_4, sizeof(int) * 30);
    printf("realocado\n");
    imprime(30, ptr_4);

    // realloc reduce el bloque a 5 enteros conservando los primeros elementos
    ptr_4 = (int *)realloc(ptr_4, sizeof(int) * 5);
    printf("realocado\n");
    imprime(5, ptr_4);

    // realloc vuelve a expandir a 30 enteros
    ptr_4 = (int *)realloc(ptr_4, sizeof(int) * 30);
    printf("realocado\n");
    imprime(30, ptr_4);
}

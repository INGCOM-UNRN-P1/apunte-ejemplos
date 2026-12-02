/** @description: Copia de un arreglo estático a un bloque dinámico en el heap usando malloc y memcpy. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{

    const int origen[] = {1, 2, 3, 4, 5, 6, 7, 8};
    const int largo_origen = sizeof(origen) / sizeof(int);
    // Reserva memoria dinámica en el heap para almacenar la copia del arreglo
    int *destino = (int *)malloc(largo_origen * sizeof(int));

    for (int i = 0; i < largo_origen; i++)
    {
        printf("%d, %d\t", i, origen[i]);
    }
    printf("\n");
    // Verifica que malloc no haya devuelto NULL antes de copiar
    if ((destino != NULL))
    {
        // memcpy copia exactamente sizeof(origen) bytes desde origen hacia destino
        destino = memcpy(destino, origen, sizeof(origen));
    }
    else
    {
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < largo_origen; i++)
    {

        printf("%d, %d -> %d\t", i, origen[i], destino[i]);
    }
    printf("\n");
    return 0;
}

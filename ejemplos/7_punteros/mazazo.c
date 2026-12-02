/** @description: Demostración de acceso fuera de límites (out-of-bounds) sobre memoria dinámica reservada con malloc. */

#include <stdio.h>
#include <stdlib.h>

int main()
{
    printf("tamanio de un double %llu\n", sizeof(double));
    // Reserva un único byte en el heap
    char *arreglo = (char *)malloc(1);
    *arreglo = 'h';
    // Acceso inválido: lee mucho más allá del único byte reservado (comportamiento indefinido / posible segfault)
    for (int i = -20000; i < 100000; i++)
    {
        printf("%c", arreglo[i]);
    }
    free(arreglo);
    return 0;
}

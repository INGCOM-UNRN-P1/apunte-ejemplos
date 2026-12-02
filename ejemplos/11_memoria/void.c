/** @description: Uso de punteros genéricos (void *), casteo a tipos concretos, fugas de memoria y error al liberar un puntero desplazado con free(). */

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int numero = 10;
    // malloc devuelve void *, que luego se castea al tipo de puntero deseado
    void *ptr = malloc(sizeof(int) * numero);
    double *arr_largo = (double *)malloc(sizeof(double) * numero);

    int *ptr_numero = (int *)ptr;
    int i = 0;
    while (i < numero)
    {
        // Fuga de memoria intencional: se reserva 1 KB en cada iteración sin guardar el puntero ni liberarlo
        malloc(1024);
        ptr_numero[i] = i;
        i++;
    }
    i = 0;
    printf("i: %d / %p\n", i, &i);
    while (i < numero)
    {
        printf("%d / %d / %p\n", i, ptr_numero[i], &ptr_numero[i]);
        i++;
    }

    // ERROR: free() debe recibir exactamente el puntero devuelto por malloc, nunca una dirección desplazada
    free(ptr_numero + 1);
}

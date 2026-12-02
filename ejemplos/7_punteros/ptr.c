/** @description: Ejemplo básico de punteros e indirección que incluye intencionalmente una operación inválida (multiplicar un puntero). */

#include <stdio.h>

int main()
{
    int valor = 10;
    // Puntero que almacena la dirección de memoria de 'valor'
    int *puntero = &valor;
    //    int **holy_cow = &puntero;
    printf("A: %x - %p\n", valor, puntero);

    // Error intencional: no se puede multiplicar un puntero por un escalar en C
    *puntero = *(puntero * 2);

    //    *puntero = *puntero + 10;

    printf("B: %d - %p\n", valor, puntero);
    printf("C: %d - %p\n", *puntero, &puntero);
    //    printf("D: %d\n", sizeof(puntero));
    //    printf("E: %d\n", sizeof(holy_cow));
}

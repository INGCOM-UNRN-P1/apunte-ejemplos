/** @description: Demostración de puntero colgante (dangling pointer): retornar la dirección de un arreglo local en el stack produce comportamiento indefinido. */
#include <stdio.h>

char *puntero_a_cadena()
{
    // Arreglo local alojado en el stack frame de puntero_a_cadena()
    char cadena[] = "hola mundo";
    // Al retornar, la memoria de 'cadena' deja de ser válida (puntero colgante / UB)
    return cadena;
}

int main()
{
    // 'puntero' apunta a memoria del stack ya liberada; imprimirlo es comportamiento indefinido
    char *puntero = puntero_a_cadena();
    printf("<%s>\n", puntero);
}

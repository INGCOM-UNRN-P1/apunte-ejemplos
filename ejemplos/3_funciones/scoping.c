/** @description: Ejemplo de sombreado (shadowing) dentro de un lazo for donde una variable interna oculta a la externa tras su declaración. */
#include <stdio.h>

int main()
{
    int a = 10;
    printf("1 - %d\n", a);
    for (int i = 0; i < 3; i++)
    {
        // Antes de redeclarar 'a', modifica la 'a' externa de main
        a++;
        printf("A - %d\n", a);
        // Sombra a la 'a' externa por el resto de esta iteración del bloque
        int a = 15;
        printf("B - %d\n", a);
        a++; // Incrementa solo la 'a' interna (se descarta al terminar la iteración)
    }
    printf("2 - %d\n", a);
    return 0;
}
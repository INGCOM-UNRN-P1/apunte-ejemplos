/** @description: Demostración de degradación de arreglo a puntero (char cad[] -> char *) y modificación in-place del arreglo original. */
#include <stdio.h>

#define CAPACIDAD 200

int generador(int capacidad, char cad[])
{
    // cad decae a char *, por lo que sizeof(cad) mide el puntero y no CAPACIDAD
    printf("%ld\n", sizeof(cad));
    // Modifica el primer carácter del arreglo original en main
    cad[0] = 'X';
}

int main(int argc, char *argv[])
{
    char cadena[CAPACIDAD] = "Hola Mundo";
    printf("%s\n", cadena);
    generador(CAPACIDAD, cadena);
    printf("%s\n", cadena);
    return 0;
}

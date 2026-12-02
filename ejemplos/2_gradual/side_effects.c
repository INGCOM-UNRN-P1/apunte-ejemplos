/** @description: Ejemplo que ilustra código inalcanzable: toda instrucción posterior a un return dentro de una función no se ejecuta. */

#include <stdio.h>

int suma(int op1, int op2)
{
    return op1 + op2;
    // Código inalcanzable: la función termina en el return anterior y este printf nunca se ejecuta
    printf("Hola mundo!!\n");
}

int main(int argc, char *argv[])
{
    printf("Hola mundo C. \n");
    printf("%d\n", suma(10, 20));
    return 0;
}

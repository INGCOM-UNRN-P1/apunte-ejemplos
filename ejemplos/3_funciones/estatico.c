/** @description: Uso de variables locales static que conservan su valor entre invocaciones sucesivas de la función. */
#include <stdio.h>

int incremento(int numero)
{
    // Se inicializa una sola vez y persiste durante toda la ejecución del programa
    static int veces = 0;
    veces = (veces * 10) + 1;
    printf("estatico: %d\n", veces);
    return numero + 1;
}

int main(int argc, char *argv[])
{
    for (int i = 0; i < 4; i++)
    {
        printf("valor i %d \n", incremento(i));
    }
    //    printf("Hola i %d \n", i);
    return 0;
}

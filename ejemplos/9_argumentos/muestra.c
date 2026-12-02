/** @description: Muestra el total de argumentos recibidos (argc) y el contenido de cada elemento de argv. */

#include <stdio.h>

int main(int argc, char *argv[])
{
    // argc siempre vale al menos 1 (el nombre del propio programa en argv[0])
    printf("Número total de argumentos: %d\n\n", argc);

    // Recorre todos los argumentos recibidos por línea de comandos
    for (int i = 0; i < argc; i++)
    {
        printf("argv[%d]: %s\n", i, argv[i]);
    }

    return 0;
}

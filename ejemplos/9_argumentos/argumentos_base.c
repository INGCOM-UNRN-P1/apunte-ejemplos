/** @description: Ejemplo mínimo de lectura y listado de argumentos de línea de comandos usando argc y argv. */

#include <stdio.h>

// argc indica la cantidad de argumentos; argv contiene las cadenas (argv[0] es el nombre del ejecutable)
int main(int argc, char *argv[])
{
    int i = 0;
    // Recorre desde 0 hasta argc - 1 imprimiendo cada argumento
    while (i < argc)
    {
        printf("el argumento %d es <%s>\n", i, argv[i]);
        i = i + 1;
    }
    return 0;
}

/** @description: Uso de argc y argv para validar cantidad de argumentos, recorrer memoria e interpretar un entero con strtol. */

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Recorre una cantidad fija de bytes desde cadena mostrando caracteres alfanuméricos o '_'
void implacable(char *cadena, size_t capacidad)
{
    size_t i = 0;
    while (i < capacidad)
    {
        if (isalnum(*(cadena + i)))
        {
            putchar(*(cadena + i));
        }
        else
        {
            putchar('_');
        }
        i++;
    }
}

// argc: cantidad de argumentos recibidos; argv: arreglo de cadenas con cada argumento (argv[0] es el programa)
int main(int argc, char *argv[])
{
    int i = 0;
    implacable(argv[0], 500);
    // Verifica que se haya pasado al menos un argumento adicional al nombre del programa
    if (argc < 2)
    {
        printf("falta un argumento!, se esperan 2\n");
    }
    else
    {
        errno = 0;
        char *fin;
        // strtol convierte argv[1] a long en base 10 y guarda en 'fin' el primer carácter no convertido
        long numero = strtol(argv[1], &fin, 10);
        printf("el numero es %ld\n", numero);
        printf("--%s--\n", fin);
        // Si 'fin' coincide con el inicio de la cadena, no había dígitos válidos
        if (fin == argv[1])
        {
            printf("no convirtio nada\n");
        }
    }
    printf("hay %d argumentos\n", argc);
    // Lista todos los argumentos recibidos
    while (i < argc)
    {
        printf("%d - %s\n", i, argv[i]);
        i++;
    }
    return 0;
}

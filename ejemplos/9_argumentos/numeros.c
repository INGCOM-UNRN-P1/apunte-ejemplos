/** @description: Suma de dos enteros recibidos como argumentos de línea de comandos usando argc, argv y atoi. */

#include <stdio.h>
#include <stdlib.h> // Para atoi() y EXIT_FAILURE

int main(int argc, char *argv[])
{
    // Exige exactamente el nombre del programa y 2 operandos (argc == 3)
    if (argc != 3)
    {
        fprintf(stderr, "Uso: %s <número1> <número2>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Convertimos las cadenas a enteros
    int num1 = atoi(argv[1]);
    int num2 = atoi(argv[2]);

    int suma = num1 + num2;
    printf("El resultado de %d + %d es %d\n", num1, num2, suma);

    return 0;
}

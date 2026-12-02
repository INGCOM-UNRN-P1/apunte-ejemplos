/** @description: Uso de las constantes estándar EXIT_SUCCESS y EXIT_FAILURE de stdlib.h en main. */
#include <stdio.h>
#include <stdlib.h> // Define EXIT_SUCCESS y EXIT_FAILURE

int main()
{
    // EXIT_FAILURE suele valer 1; EXIT_SUCCESS vale 0 (portables entre sistemas operativos)
    printf("Hola Mundo <%d> \n", EXIT_FAILURE);
    return (EXIT_SUCCESS);
}

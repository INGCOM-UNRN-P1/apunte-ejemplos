/** @description: Ejemplo de definición de constantes simbólicas y compilación condicional con macros del preprocesador. */

#include <stdio.h>
// Define una constante simbólica mediante macro del preprocesador
#define MAXIMUS 10

// Compilación condicional: solo define MAX si no fue definida previamente (ej. por -DMAX=...)
#ifndef MAX
#define MAX 20
#endif

int main(int argc, char *argv[])
{
    printf("Hola mundo C. \n\tMAXIMUS:%d\n\tMAX:%d\n", MAXIMUS, MAX);
    return 0;
}

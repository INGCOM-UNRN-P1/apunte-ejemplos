/** @description: Ejemplo que demuestra el efecto de incluir una cabecera sin guardas (sin_guarda.h) dos veces, directa e indirectamente. */

// #include <stdio.h>

// guarda.h incluye internamente a sin_guarda.h
#include "guarda.h"

// Como sin_guarda.h no tiene guardas de inclusión, su contenido vuelve a copiarse acá
#include "sin_guarda.h"

int main(int argc, char *argv[])
{
    // printf("Hola mundo C.\n");
    return 0;
}

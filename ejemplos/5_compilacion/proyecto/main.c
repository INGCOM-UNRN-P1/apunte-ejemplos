/** @description: Archivo principal de ejemplo de proyecto que incluye guarda.h y sin_guarda.h para mostrar inclusión múltiple. */

// #include <stdio.h>

// guarda.h incluye internamente a sin_guarda.h
#include "guarda.h"

// Al volver a incluir sin_guarda.h (sin guardas), su contenido se procesa por segunda vez
#include "sin_guarda.h"

int main(int argc, char *argv[])
{
    // printf("Hola mundo C.\n");
    return 0;
}

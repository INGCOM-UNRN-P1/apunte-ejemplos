/** @description: Archivo fuente del subdirectorio proyecto que incluye guarda.h y sin_guarda.h para demostrar doble inclusión. */

// #include <stdio.h>

// guarda.h ya incluye a sin_guarda.h
#include "guarda.h"

// Segunda inclusión directa de sin_guarda.h
#include "sin_guarda.h"

int main(int argc, char *argv[])
{
    // printf("Hola mundo C.\n");
    return 0;
}

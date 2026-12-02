/** @description: Archivo de cabecera con guardas de inclusión que incluye a sin_guarda.h y declara suma_lenta. */

// Guarda de inclusión: previene la inclusión múltiple de este archivo
#ifndef GUARDA_H
#define GUARDA_H

// Al incluir sin_guarda.h desde acá, si otro archivo también lo incluye, se duplica su contenido
#include "sin_guarda.h"
/**
 * Suma de forma iterativa dos números enteros, de 1.
 */
int suma_lenta(int sumando, int sumador);

#endif // GUARDA_H

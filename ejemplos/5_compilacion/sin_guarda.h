/** @description: Archivo de cabecera sin guardas de inclusión (#ifndef/#define/#endif), usado para demostrar problemas de inclusión múltiple. */

// Intencionalmente carece de guardas de inclusión: si se incluye más de una vez,
// todo su contenido se duplica en la unidad de traducción.
#include "guarda.h"

int division(int sumando, int sumador);

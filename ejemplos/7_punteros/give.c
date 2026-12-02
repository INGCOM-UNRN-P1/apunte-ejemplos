/** @description: Reinterpretación de variables locales uint64_t en el stack como cadena de texto mediante cast de puntero a (char *). */

#include <stdint.h>
#include <stdio.h>
int main()
{
    // Variables locales de 64 bits; su orden real en el stack depende del compilador (comportamiento no portable)
    uint64_t a = 4610877184;
    uint64_t b = 752229920040515872ull;
    uint64_t c = 7311146936728383086ull;
    uint64_t d = 8027420536511817038ull;

    // Toma la dirección de 'd' y la reinterpreta como cadena de caracteres terminada en '\0'
    printf("%s", (char *)&d);
}

/** @description: Imprime el tamaño en bytes de los tipos primitivos char, int, float, double y long long usando sizeof. */
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // El especificador %zu corresponde al tipo size_t que retorna sizeof
    printf("Tamaño de char: %zu bytes", sizeof(char));
    printf("Tamaño de int: %zu bytes", sizeof(int));
    printf("Tamaño de float: %zu bytes", sizeof(float));
    printf("Tamaño de double: %zu bytes", sizeof(double));
    printf("Tamaño de long long: %zu bytes", sizeof(long long));
    return 0;
}

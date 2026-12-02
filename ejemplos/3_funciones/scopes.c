/** @description: Demostración de alcance de bloques independientes y lectura de una variable automática sin inicializar. */
#include <stdio.h>

int main()
{
    {
        int a = 10;
        printf("%d\n", a);
    } // 'a' deja de existir al salir del bloque
    {
        // Variable local sin inicializar: contiene un valor indeterminado ("basura")
        int a;
        printf("%d\n", a);
    }
    {
        int a = 20;
        printf("%d\n", a);
    }
}

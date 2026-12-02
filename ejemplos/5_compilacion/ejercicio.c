/** @description: Implementación de la función suma_lenta que suma dos enteros de forma iterativa de a uno. */

/*
 * Trabajo Practico 1 - Ejercicio
 * Profesor Martín René Vilugrón - mrvilugron@unrn.edu.ar
 * Programación 1 - Ingenieria en Computación - UNRN Andina
 * Cohorte 2024
 */

int suma_lenta(int numero, int otro_numero)
{
    // Caso positivo: decrementa otro_numero e incrementa numero hasta llegar a cero
    if (otro_numero > 0)
    {
        while (otro_numero)
        {
            otro_numero = otro_numero - 1;
            numero = numero + 1;
        }
    }
    // Caso negativo: incrementa otro_numero hacia cero y decrementa numero
    else if (otro_numero < 0)
    {
        while (otro_numero)
        {
            otro_numero = otro_numero + 1;
            numero = numero - 1;
        }
    }
    //    else
    //    {
    // no hay mucho que hacer cuando el otro_numero es cero
    //    }
    return numero;
}

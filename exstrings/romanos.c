/*
 * Converte um inteiro positivo menor que 4000 para algarismos romanos.
 *
 * Sugestao do enunciado: enquanto o valor couber, subtraia e concatene
 * a letra correspondente. 1998 vira MCMXCVIII.
 *
 *   M = 1000   D = 500   C = 100   L = 50   X = 10   V = 5   I = 1
 *   CM = 900   CD = 400  XC = 90   XL = 40  IX = 9   IV = 4
 *
 * A mesma letra repete no maximo tres vezes: 3 = III, mas 4 = IV.
 * Por isso 900, 400, 90, 40, 9 e 4 sao testados antes da letra simples.
 */

#include <stdio.h>
#include <string.h>

void converte(int n, char dest[])
{
    dest[0] = '\0';

    /* 1000 tambem vira M. Se o while fosse so "maior que 1000",
       o numero 1000 ficaria de fora. */
    while (n >= 1000)
    {
        strcat(dest, "M");
        n = n - 1000;
    }

    if (n >= 900)
    {
        strcat(dest, "CM");
        n = n - 900;
    }
    if (n >= 500)
    {
        strcat(dest, "D");
        n = n - 500;
    }
    if (n >= 400)
    {
        strcat(dest, "CD");
        n = n - 400;
    }

    while (n >= 100)
    {
        strcat(dest, "C");
        n = n - 100;
    }

    if (n >= 90)
    {
        strcat(dest, "XC");
        n = n - 90;
    }
    if (n >= 50)
    {
        strcat(dest, "L");
        n = n - 50;
    }
    if (n >= 40)
    {
        strcat(dest, "XL");
        n = n - 40;
    }

    while (n >= 10)
    {
        strcat(dest, "X");
        n = n - 10;
    }

    if (n >= 9)
    {
        strcat(dest, "IX");
        n = n - 9;
    }
    if (n >= 5)
    {
        strcat(dest, "V");
        n = n - 5;
    }
    if (n >= 4)
    {
        strcat(dest, "IV");
        n = n - 4;
    }

    while (n >= 1)
    {
        strcat(dest, "I");
        n = n - 1;
    }
}

int main()
{
    int n;
    char romano[20];

    scanf("%d", &n);

    if (n <= 0 || n >= 4000)
    {
        printf("Valor invalido.\n");
        return 1;
    }

    converte(n, romano);
    printf("%s\n", romano);
    return 0;
}

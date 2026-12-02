/*
 * Adequa um valor do formato americano para o nacional.
 *
 * Forma americana escolhida: 1234.23
 *   ponto so separa os centavos, sem virgula de milhar.
 * Forma nacional: 1.234,23
 *   ponto separa os milhares, virgula separa os centavos.
 * Sempre duas casas decimais.
 */

#include <stdio.h>
#include <string.h>
#define TF 100
#define TD 200

int adequa(char origem[], char destino[])
{
    int i, k, tam, ponto, casas;
    char inteiro[TF];

    ponto = -1;
    for (i = 0; origem[i] != '\0'; i++)
    {
        if (origem[i] == '.')
        {
            if (ponto != -1)
                return 0;
            ponto = i;
        }
        else if (origem[i] < '0' || origem[i] > '9')
            return 0;
    }

    /* Precisa de ao menos um digito antes do ponto e exatamente dois depois. */
    if (ponto <= 0)
        return 0;
    casas = i - ponto - 1;
    if (casas != 2)
        return 0;
    if (ponto >= TF)
        return 0;

    for (i = 0; i < ponto; i++)
        inteiro[i] = origem[i];
    inteiro[ponto] = '\0';
    tam = ponto;

    k = 0;
    for (i = 0; i < tam; i++)
    {
        /* A cada tres digitos que ainda faltam, entra um ponto de milhar.
           i > 0 evita ponto no comeco: 123.45 continua 123,45. */
        if (i > 0 && (tam - i) % 3 == 0)
        {
            if (k >= TD - 1)
                return 0;
            destino[k] = '.';
            k++;
        }
        if (k >= TD - 1)
            return 0;
        destino[k] = inteiro[i];
        k++;
    }

    if (k + 3 >= TD)
        return 0;
    destino[k] = ',';
    k++;
    destino[k] = origem[ponto + 1];
    k++;
    destino[k] = origem[ponto + 2];
    k++;
    destino[k] = '\0';
    return 1;
}

int main()
{
    char texto[TF], resultado[TD];
    int tl;

    if (fgets(texto, sizeof(texto), stdin) == NULL)
        return 1;

    tl = strlen(texto);
    if (tl > 0 && texto[tl - 1] == '\n')
    {
        texto[tl - 1] = '\0';
        tl--;
    }
    else if (tl == TF - 1)
        return 1;

    if (!adequa(texto, resultado))
    {
        printf("Valor invalido.\n");
        return 1;
    }

    printf("%s\n", resultado);
    return 0;
}

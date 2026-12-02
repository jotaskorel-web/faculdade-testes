/*
 * Forma americana: 1234.23
 * Forma nacional:  1.234,23
 *
 * O ponto americano fica sempre duas casas antes do fim,
 * isto e, em entrada[tl - 3].
 */

#include <stdio.h>
#include <string.h>

int main()
{
    char entrada[30];
    char saida[40];
    int tl, qtd_int;
    int j = 0; /* posicao em saida */
    int i = 0; /* posicao em entrada */

    printf("Entre com o valor americano: ");
    scanf("%29s", entrada); /* string nao leva & : o vetor ja e o endereco */

    tl = strlen(entrada);
    if (tl < 4 || entrada[tl - 3] != '.')
    {
        printf("Valor invalido.\n");
        return 1;
    }

    /* "1234.23" tem tl 7. Os 3 ultimos sao '.' e os dois centavos.
       qtd_int = 4, os digitos da parte inteira. */
    qtd_int = tl - 3;

    for (i = 0; i < tl; i++)
    {
        if (i != tl - 3 && (entrada[i] < '0' || entrada[i] > '9'))
        {
            printf("Valor invalido.\n");
            return 1;
        }
    }

    i = 0;
    while (i < qtd_int)
    {
        /* Ponto de milhar quando ainda faltam multiplos de 3 digitos. */
        if (i > 0 && (qtd_int - i) % 3 == 0)
        {
            saida[j] = '.';
            j++;
        }
        saida[j] = entrada[i];
        j++;
        i++;
    }

    saida[j] = ',';
    j++;
    saida[j] = entrada[tl - 2];
    j++;
    saida[j] = entrada[tl - 1];
    j++;
    saida[j] = '\0';

    printf("%s\n", saida);
    return 0;
}

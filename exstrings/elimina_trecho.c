/*
 * Apaga o trecho da cadeia entre pos1 e pos2, inclusive.
 *
 * Exemplo do enunciado (posicoes contadas a partir de 1):
 *   texto = "Em casa de ferreiro, espeto é de pau"
 *   pos1  = 8
 *   pos2  = 19
 *   resultado = "Em casa, espeto é de pau"
 *
 * O vetor comeca em 0, entao a posicao 1 do enunciado e texto[0].
 * Entrada: a frase numa linha, as duas posicoes na linha seguinte.
 */

#include <stdio.h>
#include <string.h>
#define TF 100

int main()
{
    char texto[TF], resultado[TF] = "";
    int pos1, pos2, i, j, tl, aux;

    fgets(texto, sizeof(texto), stdin);
    scanf("%d %d", &pos1, &pos2);

    /* fgets guarda o Enter. Tira esse '\n' para ele nao entrar na conta. */
    tl = strlen(texto);
    if (tl > 0 && texto[tl - 1] == '\n')
    {
        texto[tl - 1] = '\0';
        tl--;
    }

    /* O enunciado nao exige ordem. Fica pos1 a menor e pos2 a maior. */
    if (pos1 > pos2)
    {
        aux = pos1;
        pos1 = pos2;
        pos2 = aux;
    }

    /* Copia o que esta antes de pos1.
       pos1 = 8 -> indices 0 ate 6, que e "Em casa". */
    for (i = 0; i < pos1 - 1 && i < tl; i++)
        resultado[i] = texto[i];

    /* pos2 ainda e o ultimo caractere apagado.
       j = pos2 cai no primeiro caractere que fica (a virgula, no exemplo). */
    for (j = pos2; j < tl; j++)
    {
        resultado[i] = texto[j];
        i++;
    }
    resultado[i] = '\0';

    printf("%s\n", resultado);
    return 0;
}

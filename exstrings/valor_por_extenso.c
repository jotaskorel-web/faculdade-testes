/*
 * Valor em reais por extenso, ate R$ 99999999,99.
 *
 * A string comeca vazia (dest[0] = '\0') e cada palavra entra com strcat.
 * Entrada: 1234,56 ou 1234.56, sem ponto de milhar.
 *
 *   99 . 027 . 312 , 45
 *   milhoes | mil | unidades | centavos
 */

#include <stdio.h>
#include <string.h>

char unidades[20][20] = {
    "", "um", "dois", "três", "quatro",
    "cinco", "seis", "sete", "oito", "nove",
    "dez", "onze", "doze", "treze", "quatorze",
    "quinze", "dezesseis", "dezessete", "dezoito", "dezenove"
};

char dezenas[10][20] = {
    "", "", "vinte", "trinta", "quarenta",
    "cinquenta", "sessenta", "setenta", "oitenta", "noventa"
};

/* centenas[1] e "cento". "cem" so quando o grupo e exatamente 100. */
char centenas[10][20] = {
    "", "cento", "duzentos", "trezentos", "quatrocentos",
    "quinhentos", "seiscentos", "setecentos", "oitocentos", "novecentos"
};

/* Cola em dest o grupo n (1 a 999). dest ja tem que estar zerado. */
void extenso999(int n, char dest[]) {
    int centena, resto, dezena, unidade;

    if (n <= 0 || n > 999) {
        return;
    }

    centena = n / 100;
    resto = n % 100;

    if (centena == 1 && resto == 0) {
        strcat(dest, "cem");
    } else if (centena > 0) {
        strcat(dest, centenas[centena]);
    }

    if (centena > 0 && resto > 0) {
        strcat(dest, " e ");
    }

    if (resto >= 1 && resto <= 19) {
        strcat(dest, unidades[resto]);
    } else if (resto >= 20) {
        dezena = resto / 10;
        unidade = resto % 10;
        strcat(dest, dezenas[dezena]);
        if (unidade > 0) {
            strcat(dest, " e ");
            strcat(dest, unidades[unidade]);
        }
    }
}

/*
 * O "e" entre classes so entra antes da ultima, e so se ela
 * for menor que 100 ou centena redonda:
 *   1100 = "mil e cem"    1101 = "mil cento e um"
 * 1000 e "mil". 1 real e singular. Milhao exato: "um milhao de reais".
 */
void porExtenso(int reais, int centavos, char dest[]) {
    char parte[3][80];
    char cent[80];
    int valor[3];
    int n, i;
    int milhoes, milhares, uni;

    if (reais == 0 && centavos == 0) {
        strcpy(dest, "zero reais");
        return;
    }

    dest[0] = '\0';

    if (reais > 0) {
        n = 0;
        milhoes = reais / 1000000;
        milhares = (reais / 1000) % 1000;
        uni = reais % 1000;

        if (milhoes > 0) {
            parte[n][0] = '\0';
            extenso999(milhoes, parte[n]);
            if (milhoes == 1) {
                strcat(parte[n], " milhão");
            } else {
                strcat(parte[n], " milhões");
            }
            valor[n] = milhoes;
            n++;
        }

        if (milhares > 0) {
            parte[n][0] = '\0';
            if (milhares == 1) {
                strcpy(parte[n], "mil");
            } else {
                extenso999(milhares, parte[n]);
                strcat(parte[n], " mil");
            }
            valor[n] = milhares;
            n++;
        }

        if (uni > 0) {
            parte[n][0] = '\0';
            extenso999(uni, parte[n]);
            valor[n] = uni;
            n++;
        }

        for (i = 0; i < n; i++) {
            if (i > 0) {
                if (i == n - 1 && (valor[i] < 100 || valor[i] % 100 == 0)) {
                    strcat(dest, " e ");
                } else {
                    strcat(dest, " ");
                }
            }
            strcat(dest, parte[i]);
        }

        if (reais % 1000000 == 0) {
            strcat(dest, " de reais");
        } else if (reais == 1) {
            strcat(dest, " real");
        } else {
            strcat(dest, " reais");
        }
    }

    if (centavos > 0) {
        cent[0] = '\0';
        extenso999(centavos, cent);
        if (reais > 0) {
            strcat(dest, " e ");
        }
        strcat(dest, cent);
        if (centavos == 1) {
            strcat(dest, " centavo");
        } else {
            strcat(dest, " centavos");
        }
    }
}

/* Le 1234,56 ou 1234.56. Devolve 1 se o valor cabe em 99999999,99. */
int leValor(int *reais, int *centavos) {
    char linha[40];
    int i, ponto, parte, cents, nc, tem;

    if (fgets(linha, 40, stdin) == NULL) {
        return 0;
    }

    parte = 0;
    cents = 0;
    nc = 0;
    ponto = 0;
    tem = 0;

    for (i = 0; linha[i] != '\0' && linha[i] != '\n'; i++) {
        if (linha[i] == ',' || linha[i] == '.') {
            if (ponto == 1) {
                return 0;
            }
            ponto = 1;
        } else if (linha[i] >= '0' && linha[i] <= '9') {
            tem = 1;
            if (ponto == 0) {
                if (parte > 9999999) {
                    return 0;
                }
                parte = parte * 10 + (linha[i] - '0');
            } else {
                if (nc == 2) {
                    return 0;
                }
                cents = cents * 10 + (linha[i] - '0');
                nc++;
            }
        } else if (linha[i] != '\r') {
            return 0;
        }
    }

    if (tem == 0) {
        return 0;
    }
    if (nc == 1) {
        cents = cents * 10;
    }

    *reais = parte;
    *centavos = cents;
    return 1;
}

int main(void) {
    int reais, centavos;
    char extenso[512];

    if (!leValor(&reais, &centavos)) {
        printf("Valor invalido.\n");
        return 1;
    }

    porExtenso(reais, centavos, extenso);
    printf("%s\n", extenso);
    return 0;
}

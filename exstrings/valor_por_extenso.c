/*
 * Valor em reais por extenso (ate R$ 99999999,99).
 *
 * Padrao da prova: a string comeca vazia (dest[0] = '\0') e cada
 * palavra entra com strcpy (a primeira) ou strcat (as seguintes).
 *
 *   99 . 027 . 312 , 45
 *   milhoes | mil | unidades | centavos
 *
 * extenso999 concatena um grupo de 0 a 999.
 * valor_por_extenso quebra o numero com / e % e junta as classes com strcat.
 *
 * Entrada: 1234,56  1234.56  1234  R$ 10,50  1.234,56  99.999.999,99
 */

#include <stdio.h>
#include <string.h>

/* Indice 0 fica vazio: o numero 0 nao tem palavra, e "zero" so aparece
   quando o valor inteiro e os centavos sao 0. */
char unidades[20][20] = {
    "", "um", "dois", "três", "quatro",
    "cinco", "seis", "sete", "oito", "nove",
    "dez", "onze", "doze", "treze", "quatorze",
    "quinze", "dezesseis", "dezessete", "dezoito", "dezenove"
};

/* dezenas[2] == "vinte". Nao existe dezena para 0 e 1:
   0 nao e escrito, e 10..19 ja estao em unidades. */
char dezenas[10][20] = {
    "", "", "vinte", "trinta", "quarenta",
    "cinquenta", "sessenta", "setenta", "oitenta", "noventa"
};

/* centenas[1] e "cento", nao "cem".
   "cem" so vale para o grupo exato 100 (cem, cem mil, cem milhoes).
   101 ja e "cento e um". */
char centenas[10][20] = {
    "", "cento", "duzentos", "trezentos", "quatrocentos",
    "quinhentos", "seiscentos", "setecentos", "oitocentos", "novecentos"
};

/*
 * Cola em dest o grupo n (1 a 999), com strcat.
 * Quem chama zera antes: dest[0] = '\0'. Sem esse zero, strcat
 * nao sabe onde a string termina.
 * 251 fica: "duzentos" + " e " + "cinquenta" + " e " + "um".
 */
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

    /* "e" entre a centena e o resto: "duzentos e trinta", "cento e um". */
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
 * Junta as classes em dest usando strcat.
 * O "e" entre classes so entra antes da ultima, e so se ela
 * for menor que 100 ou centena redonda:
 *   1100 = "mil e cem"     1101 = "mil cento e um"
 * 1000 e "mil" (sem "um"). 1 real e singular.
 * Milhao exato: "um milhao de reais".
 */
void valor_por_extenso(int reais, int centavos, char dest[]) {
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

/* Devolve 1 se leu um valor dentro do limite, 0 se a linha e invalida. */
int ler_valor(int *reais, int *centavos) {
    char linha[100];
    char texto[40];
    int i, j, n;
    int pontos, virgulas, pos_sep, digitos_depois;
    int ignorar_ponto;
    int parte, cents, ndig, ncent, n_grupo, ja_ponto, na_fracao;
    char c;

    if (fgets(linha, 100, stdin) == NULL) {
        return 0;
    }

    n = 0;
    while (linha[n] != '\0') {
        n++;
    }
    if (n > 0 && linha[n - 1] == '\n') {
        linha[n - 1] = '\0';
        n--;
    } else if (n == 99) {
        return 0;
    }
    if (n > 0 && linha[n - 1] == '\r') {
        linha[n - 1] = '\0';
    }

    i = 0;
    while (linha[i] == ' ' || linha[i] == '\t') {
        i++;
    }
    if ((linha[i] == 'R' || linha[i] == 'r') && linha[i + 1] == '$') {
        i += 2;
        while (linha[i] == ' ' || linha[i] == '\t') {
            i++;
        }
    }

    j = 0;
    while (linha[i] != '\0') {
        c = linha[i];
        if (c == ' ' || c == '\t') {
            i++;
            while (linha[i] == ' ' || linha[i] == '\t') {
                i++;
            }
            if (linha[i] != '\0') {
                return 0;
            }
            break;
        }
        if (j >= 39) {
            return 0;
        }
        texto[j] = c;
        j++;
        i++;
    }
    texto[j] = '\0';
    if (j == 0) {
        return 0;
    }

    pontos = 0;
    virgulas = 0;
    pos_sep = -1;
    for (i = 0; i < j; i++) {
        if (texto[i] == '.') {
            pontos++;
        } else if (texto[i] == ',') {
            virgulas++;
            pos_sep = i;
        } else if (texto[i] < '0' || texto[i] > '9') {
            return 0;
        }
    }
    if (virgulas > 1) {
        return 0;
    }

    ignorar_ponto = 0;
    if (virgulas == 1) {
        ignorar_ponto = 1;
    } else if (pontos == 0) {
        pos_sep = -1;
    } else if (pontos == 1) {
        i = 0;
        while (texto[i] != '.') {
            i++;
        }
        digitos_depois = j - i - 1;
        if (digitos_depois == 1 || digitos_depois == 2) {
            pos_sep = i;
        } else if (digitos_depois == 3) {
            pos_sep = -1;
            ignorar_ponto = 1;
        } else {
            return 0;
        }
    } else {
        pos_sep = -1;
        ignorar_ponto = 1;
    }

    parte = 0;
    cents = 0;
    ndig = 0;
    ncent = 0;
    n_grupo = 0;
    ja_ponto = 0;
    na_fracao = 0;

    for (i = 0; texto[i] != '\0'; i++) {
        c = texto[i];
        if (i == pos_sep) {
            if (ja_ponto && n_grupo != 3) {
                return 0;
            }
            na_fracao = 1;
            continue;
        }
        if (c == '.') {
            if (!ignorar_ponto || na_fracao || n_grupo == 0) {
                return 0;
            }
            if (ja_ponto && n_grupo != 3) {
                return 0;
            }
            ja_ponto = 1;
            n_grupo = 0;
            continue;
        }
        if (c < '0' || c > '9') {
            return 0;
        }
        if (na_fracao) {
            if (ncent == 2) {
                return 0;
            }
            cents = cents * 10 + (c - '0');
            ncent++;
        } else {
            n_grupo++;
            if (ja_ponto && n_grupo > 3) {
                return 0;
            }
            ndig++;
            if (ndig > 8) {
                return 0;
            }
            parte = parte * 10 + (c - '0');
        }
    }

    if (!na_fracao && ja_ponto && n_grupo != 3) {
        return 0;
    }
    if (ndig == 0 && ncent == 0) {
        return 0;
    }
    if (ncent == 1) {
        cents = cents * 10;
    }

    *reais = parte;
    *centavos = cents;
    return 1;
}

int main(void) {
    int reais, centavos;
    char extenso[512];

    if (!ler_valor(&reais, &centavos)) {
        printf("Valor invalido.\n");
        return 1;
    }

    valor_por_extenso(reais, centavos, extenso);
    printf("%s\n", extenso);
    return 0;
}

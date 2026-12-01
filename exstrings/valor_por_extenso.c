/*
 * Valor em reais por extenso.
 *
 * Enunciado: ler um valor de no maximo R$ 99999999,99 e escreve-lo
 * por extenso, usando funcoes, vetores e strings.
 *
 * Caminho (e o que a funcao extenso999, sozinha, ainda nao resolve):
 *
 *   99 . 027 . 312 , 45
 *   |     |     |    |
 *   |     |     |    centavos (0 a 99) -> a mesma funcao do grupo
 *   |     |     unidades (0 a 999)
 *   |     milhares (0 a 999) + a palavra "mil"
 *   milhoes (0 a 99) + "milhao" ou "milhoes"
 *
 * 1. Os vetores guardam as palavras. O indice e o proprio numero:
 *    unidades[21] nao existe; 21 = dezenas[2] + unidades[1] = "vinte e um".
 *    De 0 a 19 a palavra e unica, por isso unidades tem 20 posicoes.
 * 2. extenso999 escreve UM grupo de 0 a 999 dentro de uma string.
 * 3. valor_por_extenso quebra o valor com / e % e chama extenso999
 *    tres vezes (milhoes, mil, unidades). Centavos sao so mais um grupo.
 * 4. copia grava o texto andando com ponteiros. strcat faria o mesmo,
 *    mas esconderia o ponteiro que a prova pede para voce enxergar.
 *
 * Entrada aceita (uma linha):
 *   1234,56     1234.56     1234     R$ 10,50
 *   1.234,56    1.000       99.999.999,99
 * O ponto so e centavo quando nao ha virgula e sobram 1 ou 2 digitos
 * (10.50). Com 3 digitos (1.000) ou com varios pontos, ele e milhar.
 */

#include <stdio.h>

/* Indice 0 fica vazio: o numero 0 nao tem palavra, e "zero" so aparece
   quando o valor inteiro e os centavos sao 0. */
const char unidades[20][20] = {
    "", "um", "dois", "três", "quatro",
    "cinco", "seis", "sete", "oito", "nove",
    "dez", "onze", "doze", "treze", "quatorze",
    "quinze", "dezesseis", "dezessete", "dezoito", "dezenove"
};

/* dezenas[2] == "vinte". Nao existe dezena para 0 e 1:
   0 nao e escrito, e 10..19 ja estao em unidades. */
const char dezenas[10][20] = {
    "", "", "vinte", "trinta", "quarenta",
    "cinquenta", "sessenta", "setenta", "oitenta", "noventa"
};

/* centenas[1] e "cento", nao "cem".
   "cem" so vale para o grupo exato 100 (cem, cem mil, cem milhoes).
   101 ja e "cento e um". */
const char centenas[10][20] = {
    "", "cento", "duzentos", "trezentos", "quatrocentos",
    "quinhentos", "seiscentos", "setecentos", "oitocentos", "novecentos"
};

/*
 * Copia origem para onde destino aponta.
 * destino e origem sao ponteiros: cada ++ anda um char.
 * No fim grava '\0' e devolve o ponteiro dessa posicao, para a
 * proxima palavra continuar exatamente depois desta.
 *
 * char destino[] no parametro e a mesma coisa que char *destino.
 * O vetor da main "decai" para o endereco do primeiro caractere.
 */
char *copia(char *destino, const char *origem) {
    while (*origem != '\0') {
        *destino = *origem;
        destino++;
        origem++;
    }
    *destino = '\0';
    return destino;
}

/*
 * Escreve n (0 a 999) em dest, sempre comecando do zero da string.
 * dest[0] = '\0' apaga o que havia: quem junta os pedacos e a outra funcao.
 * Devolve o ponteiro do '\0' final.
 */
char *extenso999(int n, char *dest) {
    int centena, resto, dezena, unidade;
    char *fim;

    dest[0] = '\0';
    fim = dest;
    if (n <= 0 || n > 999) {
        return fim;
    }

    centena = n / 100;
    resto = n % 100;

    if (centena == 1 && resto == 0) {
        fim = copia(fim, "cem");
    } else if (centena > 0) {
        fim = copia(fim, centenas[centena]);
    }

    /* "e" entre a centena e o que sobrou: duzentos e trinta, cento e um.
       Centena redonda (200, 300...) nao leva "e". */
    if (centena > 0 && resto > 0) {
        fim = copia(fim, " e ");
    }

    if (resto >= 1 && resto <= 19) {
        fim = copia(fim, unidades[resto]);
    } else if (resto >= 20) {
        dezena = resto / 10;
        unidade = resto % 10;
        fim = copia(fim, dezenas[dezena]);
        if (unidade > 0) {
            fim = copia(fim, " e ");
            fim = copia(fim, unidades[unidade]);
        }
    }

    return fim;
}

/*
 * Monta o valor completo em dest.
 * reais cabe em int: 99999999 < 2147483647.
 *
 * O "e" entre classes (milhao, mil, unidades) so entra antes da
 * ULTIMA classe, e so se ela for menor que 100 ou centena redonda:
 *   1001      mil e um
 *   1100      mil e cem
 *   1101      mil cento e um
 *   1234      mil duzentos e trinta e quatro
 *   1200300   um milhao duzentos mil e trezentos
 * "mil" nao leva "um" na frente. "um milhao" leva, porque milhao varia.
 * 1 real e singular. 1000001 reais continua no plural: "um milhao e um reais".
 * Milhao exato pede "de": "um milhao de reais".
 */
void valor_por_extenso(int reais, int centavos, char *dest) {
    char blocos[3][80];
    char bloco_cent[80];
    int valores[3];
    int nb, i;
    int milhoes, milhares, unidades;
    char *fim;
    char *fim_bloco;

    dest[0] = '\0';
    fim = dest;

    if (reais == 0 && centavos == 0) {
        copia(dest, "zero reais");
        return;
    }

    if (reais > 0) {
        nb = 0;
        milhoes = reais / 1000000;
        milhares = (reais / 1000) % 1000;
        unidades = reais % 1000;

        if (milhoes > 0) {
            fim_bloco = extenso999(milhoes, blocos[nb]);
            if (milhoes == 1) {
                copia(fim_bloco, " milhão");
            } else {
                copia(fim_bloco, " milhões");
            }
            valores[nb] = milhoes;
            nb++;
        }

        if (milhares > 0) {
            if (milhares == 1) {
                copia(blocos[nb], "mil");
            } else {
                fim_bloco = extenso999(milhares, blocos[nb]);
                copia(fim_bloco, " mil");
            }
            valores[nb] = milhares;
            nb++;
        }

        if (unidades > 0) {
            extenso999(unidades, blocos[nb]);
            valores[nb] = unidades;
            nb++;
        }

        for (i = 0; i < nb; i++) {
            if (i > 0) {
                if (i == nb - 1 && (valores[i] < 100 || valores[i] % 100 == 0)) {
                    fim = copia(fim, " e ");
                } else {
                    fim = copia(fim, " ");
                }
            }
            fim = copia(fim, blocos[i]);
        }

        if (reais % 1000000 == 0) {
            fim = copia(fim, " de reais");
        } else if (reais == 1) {
            fim = copia(fim, " real");
        } else {
            fim = copia(fim, " reais");
        }
    }

    if (centavos > 0) {
        if (reais > 0) {
            fim = copia(fim, " e ");
        }
        extenso999(centavos, bloco_cent);
        fim = copia(fim, bloco_cent);
        if (centavos == 1) {
            copia(fim, " centavo");
        } else {
            copia(fim, " centavos");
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

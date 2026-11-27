#include <stdio.h>
#include <string.h>
#include <ctype.h>

int comparar_sem_case(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        int ca = tolower((unsigned char)a[i]);
        int cb = tolower((unsigned char)b[i]);
        if (ca != cb) {
            return ca - cb;
        }
        i++;
    }
    return tolower((unsigned char)a[i]) - tolower((unsigned char)b[i]);
}

int nome_vazio(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (!isspace((unsigned char)s[i])) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    const char *criminosos[5] = {
        "Kurou Otoharada",
        "Takuo Shibuimaru",
        "Kiichiro Osoreda",
        "Kyosuke Higuchi",
        "Reiji Namikawa"
    };

    char nomes_lidos[6][100];
    char encontrados[6][100];
    int total_encontrados = 0;

    printf("Digite os 6 nomes encontrados no Death Note (um por linha):\n");

    for (int i = 0; i < 6; i++) {
        while (1) {
            printf("Nome %d: ", i + 1);
            if (fgets(nomes_lidos[i], sizeof(nomes_lidos[i]), stdin) == NULL) {
                return 1;
            }

            size_t len = strlen(nomes_lidos[i]);
            if (len > 0 && nomes_lidos[i][len - 1] == '\n') {
                nomes_lidos[i][len - 1] = '\0';
                len--;
            }
            if (len > 0 && nomes_lidos[i][len - 1] == '\r') {
                nomes_lidos[i][len - 1] = '\0';
            }

            if (nome_vazio(nomes_lidos[i])) {
                printf("Nome vazio nao e aceito! Digite novamente.\n");
            } else {
                break;
            }
        }

        int esta_na_lista = 0;
        for (int j = 0; j < 5; j++) {
            if (comparar_sem_case(nomes_lidos[i], criminosos[j]) == 0) {
                esta_na_lista = 1;
                break;
            }
        }

        if (esta_na_lista) {
            printf("Light: Este nome está na lista de criminosos!\n");
            strcpy(encontrados[total_encontrados], nomes_lidos[i]);
            total_encontrados++;
        } else {
            printf("Light: O L não perceberá caso eu coma mais uma batatinha\n");
        }
    }

    printf("\n");
    if (total_encontrados == 6) {
        printf("Todos os nomes são de criminosos conhecidos.\n");
    } else if (total_encontrados == 0) {
        printf("Nenhum dos nomes está na lista de criminosos.\n");
    }

    if (total_encontrados > 0) {
        printf("Nomes encontrados: ");
        for (int i = 0; i < total_encontrados; i++) {
            printf("%s", encontrados[i]);
            if (i < total_encontrados - 1) {
                printf(", ");
            }
        }
        printf(".\n");
    }

    printf("Total: %d de 6 nomes encontrados.\n", total_encontrados);

    return 0;
}

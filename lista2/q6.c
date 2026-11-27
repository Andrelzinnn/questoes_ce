#include <stdio.h>
#include <string.h>

#define TOTAL_PRODUTOS 7

struct Produto {
    char nome[50];
    int quantidade;
};

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

double calcular_media(const struct Produto produtos[], int n) {
    int soma = 0;
    for (int i = 0; i < n; i++) {
        soma += produtos[i].quantidade;
    }
    return (double)soma / n;
}

int main(void) {
    struct Produto entrada[TOTAL_PRODUTOS];

    printf("--- Registro de Vendas da Semana ---\n");
    for (int i = 0; i < TOTAL_PRODUTOS; i++) {
        printf("\nProduto %d:\n", i + 1);
        while (1) {
            printf("Nome do produto: ");
            if (fgets(entrada[i].nome, sizeof(entrada[i].nome), stdin) == NULL) {
                return 1;
            }
            size_t len = strlen(entrada[i].nome);
            if (len > 0 && entrada[i].nome[len - 1] == '\n') {
                entrada[i].nome[len - 1] = '\0';
                len--;
            } else {
                limpar_buffer();
            }
            if (len > 0) {
                break;
            }
            printf("Nome vazio! Tente novamente.\n");
        }

        while (1) {
            printf("Quantidade vendida: ");
            int res = scanf("%d", &entrada[i].quantidade);
            if (res == EOF) return 1;
            if (res == 1 && entrada[i].quantidade >= 0) {
                limpar_buffer();
                break;
            }
            limpar_buffer();
            printf("Quantidade invalida! Digite um numero inteiro nao negativo.\n");
        }
    }

    FILE *fp = fopen("vendas.txt", "w");
    if (fp == NULL) {
        printf("Erro ao abrir vendas.txt para escrita.\n");
        return 1;
    }

    for (int i = 0; i < TOTAL_PRODUTOS; i++) {
        fprintf(fp, "%s;%d\n", entrada[i].nome, entrada[i].quantidade);
    }
    fclose(fp);

    fp = fopen("vendas.txt", "r");
    if (fp == NULL) {
        printf("Erro ao abrir vendas.txt para leitura.\n");
        return 1;
    }

    struct Produto lidos[TOTAL_PRODUTOS];
    int count = 0;
    while (count < TOTAL_PRODUTOS &&
           fscanf(fp, " %49[^;];%d", lidos[count].nome, &lidos[count].quantidade) == 2) {
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("Nenhum produto encontrado no arquivo.\n");
        return 1;
    }

    int total_vendido = 0;
    int idx_maior = 0;
    int idx_menor = 0;
    int mais_de_30 = 0;

    for (int i = 0; i < count; i++) {
        total_vendido += lidos[i].quantidade;
        if (lidos[i].quantidade > lidos[idx_maior].quantidade) {
            idx_maior = i;
        }
        if (lidos[i].quantidade < lidos[idx_menor].quantidade) {
            idx_menor = i;
        }
        if (lidos[i].quantidade > 30) {
            mais_de_30++;
        }
    }

    double media = calcular_media(lidos, count);

    printf("\n--- Relatorio de Vendas ---\n");
    printf("Total de produtos vendidos: %d\n", total_vendido);
    printf("Media de vendas por produto: %.2f\n", media);
    printf("Produto mais vendido: %s (%d unidades)\n", lidos[idx_maior].nome, lidos[idx_maior].quantidade);
    printf("Produto menos vendido: %s (%d unidades)\n", lidos[idx_menor].nome, lidos[idx_menor].quantidade);
    printf("Produtos com mais de 30 unidades vendidas: %d\n", mais_de_30);

    return 0;
}

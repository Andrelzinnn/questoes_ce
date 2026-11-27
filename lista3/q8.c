#include <stdio.h>
#include <string.h>

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void) {
    int qtd;
    while (1) {
        printf("Quantos itens deseja cadastrar na lista de compras? ");
        int res = scanf("%d", &qtd);
        if (res == EOF) return 1;
        if (res == 1 && qtd > 0) {
            limpar_buffer();
            break;
        }
        limpar_buffer();
        printf("Quantidade invalida! Digite um numero inteiro positivo.\n");
    }

    FILE *fp_compras = fopen("compras.txt", "w");
    if (fp_compras == NULL) {
        printf("Erro ao abrir compras.txt para escrita.\n");
        return 1;
    }

    for (int i = 0; i < qtd; i++) {
        char nome[100];
        float preco;

        printf("\nItem %d:\n", i + 1);
        while (1) {
            printf("Nome do item: ");
            if (fgets(nome, sizeof(nome), stdin) == NULL) {
                fclose(fp_compras);
                return 1;
            }
            size_t len = strlen(nome);
            if (len > 0 && nome[len - 1] == '\n') {
                nome[len - 1] = '\0';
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
            printf("Preco: R$ ");
            int res = scanf("%f", &preco);
            if (res == EOF) {
                fclose(fp_compras);
                return 1;
            }
            if (res == 1 && preco >= 0.0f) {
                limpar_buffer();
                break;
            }
            limpar_buffer();
            printf("Preco invalido! Digite um valor nao negativo.\n");
        }

        fprintf(fp_compras, "%s;%.2f\n", nome, preco);
    }
    fclose(fp_compras);

    float orcamento;
    while (1) {
        printf("\nDigite o valor maximo disponivel para gastar: R$ ");
        int res = scanf("%f", &orcamento);
        if (res == EOF) return 1;
        if (res == 1 && orcamento >= 0.0f) {
            limpar_buffer();
            break;
        }
        limpar_buffer();
        printf("Valor invalido! Digite um orcamento nao negativo.\n");
    }

    fp_compras = fopen("compras.txt", "r");
    if (fp_compras == NULL) {
        printf("Erro ao abrir compras.txt para leitura.\n");
        return 1;
    }

    FILE *fp_possiveis = fopen("Compras_Possiveis.txt", "w");
    if (fp_possiveis == NULL) {
        printf("Erro ao abrir Compras_Possiveis.txt para escrita.\n");
        fclose(fp_compras);
        return 1;
    }

    char nome[100];
    float preco;
    while (fscanf(fp_compras, " %99[^;];%f", nome, &preco) == 2) {
        if (preco <= orcamento) {
            fprintf(fp_possiveis, "%s;%.2f\n", nome, preco);
        }
    }

    fclose(fp_compras);
    fclose(fp_possiveis);

    fp_possiveis = fopen("Compras_Possiveis.txt", "r");
    if (fp_possiveis == NULL) {
        printf("Erro ao abrir Compras_Possiveis.txt para leitura.\n");
        return 1;
    }

    printf("\n--- Compras Possiveis dentro do orcamento (R$ %.2f) ---\n", orcamento);
    int encontrou = 0;
    while (fscanf(fp_possiveis, " %99[^;];%f", nome, &preco) == 2) {
        printf("- %s: R$ %.2f\n", nome, preco);
        encontrou = 1;
    }

    if (!encontrou) {
        printf("Nenhum item cabe no orcamento informado.\n");
    }

    fclose(fp_possiveis);

    return 0;
}

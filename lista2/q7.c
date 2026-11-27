#include <stdio.h>
#include <string.h>

#define QTD_ITENS 6
#define LIMITE_PESO 10.0f

struct Item {
    char nome[50];
    float peso;
    int usado;
};

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void ler_nome_sem_espacos(const char *prompt, char *dest, int tam) {
    char buffer[128];
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            dest[0] = '\0';
            return;
        }
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
            len--;
        } else {
            limpar_buffer();
        }

        if (len == 0) {
            printf("Nome nao pode ser vazio! Tente novamente.\n");
        } else if (strchr(buffer, ' ') != NULL || strchr(buffer, '\t') != NULL) {
            printf("Nome deve ser uma palavra so (sem espacos)! Tente novamente.\n");
        } else if ((int)len >= tam) {
            printf("Nome muito longo! Tente novamente.\n");
        } else {
            strcpy(dest, buffer);
            return;
        }
    }
}

int main(void) {
    FILE *fp_mochila = fopen("mochila.txt", "w");
    if (fp_mochila == NULL) {
        printf("Erro ao abrir mochila.txt para escrita.\n");
        return 1;
    }

    printf("--- Montando a Mochila da Dora (6 itens) ---\n");
    for (int i = 0; i < QTD_ITENS; i++) {
        char nome[50];
        float peso;

        printf("\nItem %d:\n", i + 1);
        ler_nome_sem_espacos("Nome (sem espacos): ", nome, sizeof(nome));

        while (1) {
            printf("Peso em kg (1 a 5): ");
            int res = scanf("%f", &peso);
            if (res == EOF) {
                fclose(fp_mochila);
                return 1;
            }
            if (res == 1 && peso >= 1.0f && peso <= 5.0f) {
                limpar_buffer();
                break;
            }
            limpar_buffer();
            printf("Peso invalido! Digite um valor entre 1 e 5 kg.\n");
        }

        fprintf(fp_mochila, "%s %.2f\n", nome, peso);
    }
    fclose(fp_mochila);

    fp_mochila = fopen("mochila.txt", "r");
    if (fp_mochila == NULL) {
        printf("Erro ao abrir mochila.txt para leitura.\n");
        return 1;
    }

    struct Item mochila[QTD_ITENS];
    int qtd_atual = 0;
    float peso_total = 0.0f;

    while (qtd_atual < QTD_ITENS &&
           fscanf(fp_mochila, "%49s %f", mochila[qtd_atual].nome, &mochila[qtd_atual].peso) == 2) {
        mochila[qtd_atual].usado = 0;
        peso_total += mochila[qtd_atual].peso;
        qtd_atual++;
    }
    fclose(fp_mochila);

    printf("\n--- Verificando limite da Mochila (10 kg) ---\n");
    while (peso_total > LIMITE_PESO + 0.0001f && qtd_atual > 0) {
        int idx_mais_pesado = 0;
        for (int i = 1; i < qtd_atual; i++) {
            if (mochila[i].peso > mochila[idx_mais_pesado].peso) {
                idx_mais_pesado = i;
            }
        }

        printf("Mochila: Deixando %s para trás!\n", mochila[idx_mais_pesado].nome);
        peso_total -= mochila[idx_mais_pesado].peso;

        for (int i = idx_mais_pesado; i < qtd_atual - 1; i++) {
            mochila[i] = mochila[i + 1];
        }
        qtd_atual--;
    }

    FILE *fp_diario = fopen("diario.txt", "w");
    if (fp_diario == NULL) {
        printf("Erro ao abrir diario.txt para escrita.\n");
        return 1;
    }

    const char *obstaculos[3] = {"Rio", "Montanha", "Castelo"};
    int superados = 0;

    printf("\n--- Enfrentando os Obstaculos ---\n");
    for (int i = 0; i < 3; i++) {
        char escolha[50];
        printf("\nObstaculo: %s\n", obstaculos[i]);
        ler_nome_sem_espacos("Digite o item que Dora vai usar: ", escolha, sizeof(escolha));

        int encontrado = -1;
        for (int j = 0; j < qtd_atual; j++) {
            if (strcmp(mochila[j].nome, escolha) == 0) {
                encontrado = j;
                break;
            }
        }

        if (encontrado != -1 && mochila[encontrado].usado == 0) {
            printf("Dora usou %s. Obstáculo superado!\n", mochila[encontrado].nome);
            mochila[encontrado].usado = 1;
            superados++;
            fprintf(fp_diario, "%s: %s - superado\n", obstaculos[i], escolha);
        } else if (encontrado != -1 && mochila[encontrado].usado == 1) {
            printf("Mochila: Esse item já foi usado!\n");
            fprintf(fp_diario, "%s: %s - falhou\n", obstaculos[i], escolha);
        } else {
            printf("Mochila: Não encontrei esse item!\n");
            fprintf(fp_diario, "%s: %s - falhou\n", obstaculos[i], escolha);
        }
    }
    fclose(fp_diario);

    FILE *fp_relatorio = fopen("relatorio.txt", "w");
    if (fp_relatorio == NULL) {
        printf("Erro ao abrir relatorio.txt para escrita.\n");
        return 1;
    }

    fprintf(fp_relatorio, "Itens que permaneceram na mochila:\n");
    for (int i = 0; i < qtd_atual; i++) {
        fprintf(fp_relatorio, "- %s: %.2f kg\n", mochila[i].nome, mochila[i].peso);
    }
    fprintf(fp_relatorio, "Peso total da mochila: %.2f kg\n", peso_total);
    if (superados == 3) {
        fprintf(fp_relatorio, "Dora chegou ao Castelo!\n");
    } else {
        fprintf(fp_relatorio, "Dora não conseguiu chegar. Superou %d de 3 obstáculos.\n", superados);
    }
    fclose(fp_relatorio);

    fp_diario = fopen("diario.txt", "r");
    if (fp_diario == NULL) {
        printf("Erro ao abrir diario.txt para leitura.\n");
        return 1;
    }

    printf("\n--- Diario da Viagem ---\n");
    char linha[128];
    while (fgets(linha, sizeof(linha), fp_diario) != NULL) {
        printf("%s", linha);
    }
    fclose(fp_diario);

    return 0;
}

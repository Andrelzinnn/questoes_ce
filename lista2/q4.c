#include <stdio.h>
#include <string.h>

struct Funcionario {
    char nome[50];
    char cargo[30];
    double salario_base;
    int avaliacao;
};

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void ler_linha(const char *prompt, char *dest, int tam) {
    printf("%s", prompt);
    if (fgets(dest, tam, stdin) != NULL) {
        size_t len = strlen(dest);
        if (len > 0 && dest[len - 1] == '\n') {
            dest[len - 1] = '\0';
        } else {
            limpar_buffer();
        }
    }
}

double calcular_salario_final(struct Funcionario f) {
    if (f.avaliacao == 5) {
        return f.salario_base * 1.20;
    } else if (f.avaliacao == 4) {
        return f.salario_base * 1.10;
    } else {
        return f.salario_base;
    }
}

int main(void) {
    struct Funcionario equipe[5];
    double salarios_finais[5];

    printf("--- Cadastro de Funcionarios ---\n");
    for (int i = 0; i < 5; i++) {
        printf("\nFuncionario %d:\n", i + 1);
        ler_linha("Nome: ", equipe[i].nome, sizeof(equipe[i].nome));
        ler_linha("Cargo: ", equipe[i].cargo, sizeof(equipe[i].cargo));

        while (1) {
            printf("Salario base: R$ ");
            int res = scanf("%lf", &equipe[i].salario_base);
            if (res == EOF) return 1;
            if (res == 1 && equipe[i].salario_base >= 0) {
                limpar_buffer();
                break;
            }
            limpar_buffer();
            printf("Valor invalido! Digite um salario nao negativo.\n");
        }

        while (1) {
            printf("Avaliacao (1 a 5): ");
            int res = scanf("%d", &equipe[i].avaliacao);
            if (res == EOF) return 1;
            if (res == 1 &&
                equipe[i].avaliacao >= 1 && equipe[i].avaliacao <= 5) {
                limpar_buffer();
                break;
            }
            limpar_buffer();
            printf("Nota invalida! Digite um numero inteiro de 1 a 5.\n");
        }

        salarios_finais[i] = calcular_salario_final(equipe[i]);
    }

    printf("\n--- Folha de Pagamento ---\n");
    int indice_maior = 0;
    for (int i = 0; i < 5; i++) {
        printf("Nome: %s | Cargo: %s | Salario Final: R$ %.2f\n",
               equipe[i].nome, equipe[i].cargo, salarios_finais[i]);
        if (salarios_finais[i] > salarios_finais[indice_maior]) {
            indice_maior = i;
        }
    }

    printf("\nMaior salario final da equipe:\n");
    printf("Nome: %s | Cargo: %s | Salario Final: R$ %.2f\n",
           equipe[indice_maior].nome,
           equipe[indice_maior].cargo,
           salarios_finais[indice_maior]);

    return 0;
}

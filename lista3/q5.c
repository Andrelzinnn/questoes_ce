#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_VAGAS 20

struct Veiculo {
    char placa[9];
    char modelo[40];
    int hora_entrada;
    int minuto_entrada;
    int vaga;
    int ocupada;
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

int comparar_placas(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        int ca = toupper((unsigned char)a[i]);
        int cb = toupper((unsigned char)b[i]);
        if (ca != cb) {
            return ca - cb;
        }
        i++;
    }
    return toupper((unsigned char)a[i]) - toupper((unsigned char)b[i]);
}

int ler_inteiro_intervalo(const char *prompt, int min, int max) {
    int valor;
    while (1) {
        printf("%s", prompt);
        int res = scanf("%d", &valor);
        if (res == EOF) {
            return -1;
        }
        if (res == 1 && valor >= min && valor <= max) {
            limpar_buffer();
            return valor;
        }
        limpar_buffer();
        printf("Valor invalido! Digite um numero entre %d e %d.\n", min, max);
    }
}

int buscar_por_placa(const struct Veiculo vagas[], const char *placa) {
    for (int i = 0; i < MAX_VAGAS; i++) {
        if (vagas[i].ocupada && comparar_placas(vagas[i].placa, placa) == 0) {
            return i;
        }
    }
    return -1;
}

int contar_ocupadas(const struct Veiculo vagas[]) {
    int count = 0;
    for (int i = 0; i < MAX_VAGAS; i++) {
        if (vagas[i].ocupada) {
            count++;
        }
    }
    return count;
}

int main(void) {
    struct Veiculo vagas[MAX_VAGAS];
    for (int i = 0; i < MAX_VAGAS; i++) {
        vagas[i].vaga = i + 1;
        vagas[i].ocupada = 0;
        vagas[i].placa[0] = '\0';
        vagas[i].modelo[0] = '\0';
        vagas[i].hora_entrada = 0;
        vagas[i].minuto_entrada = 0;
    }

    int total_entradas = 0;
    int total_saidas = 0;
    double valor_arrecadado = 0.0;
    int opcao = 0;

    while (1) {
        printf("\n========== ESTACIONAMENTO ==========\n");
        printf("1 - Registrar entrada de veiculo\n");
        printf("2 - Registrar saida de veiculo\n");
        printf("3 - Listar veiculos estacionados\n");
        printf("4 - Consultar veiculo pela placa\n");
        printf("5 - Exibir resumo do estacionamento\n");
        printf("6 - Sair\n");
        printf("Escolha uma opcao: ");

        int res_op = scanf("%d", &opcao);
        if (res_op == EOF) {
            break;
        }
        if (res_op != 1) {
            limpar_buffer();
            printf("Opcao invalida!\n");
            continue;
        }
        limpar_buffer();

        if (opcao == 1) {
            char placa[9];
            char modelo[40];

            ler_linha("Placa: ", placa, sizeof(placa));
            if (strlen(placa) == 0) {
                printf("Placa nao pode ser vazia.\n");
                continue;
            }

            if (buscar_por_placa(vagas, placa) != -1) {
                printf("Erro: ja existe um veiculo com essa placa estacionado!\n");
                continue;
            }

            int idx_livre = -1;
            for (int i = 0; i < MAX_VAGAS; i++) {
                if (!vagas[i].ocupada) {
                    idx_livre = i;
                    break;
                }
            }

            if (idx_livre == -1) {
                printf("Estacionamento lotado! Nao ha vagas disponiveis.\n");
                continue;
            }

            ler_linha("Modelo: ", modelo, sizeof(modelo));
            int hora = ler_inteiro_intervalo("Hora de entrada (0 a 23): ", 0, 23);
            if (hora == -1) break;
            int minuto = ler_inteiro_intervalo("Minuto de entrada (0 a 59): ", 0, 59);
            if (minuto == -1) break;

            strcpy(vagas[idx_livre].placa, placa);
            strcpy(vagas[idx_livre].modelo, modelo);
            vagas[idx_livre].hora_entrada = hora;
            vagas[idx_livre].minuto_entrada = minuto;
            vagas[idx_livre].ocupada = 1;
            total_entradas++;

            printf("Veiculo cadastrado com sucesso!\n");
            printf("Vaga atribuida: %d\n", vagas[idx_livre].vaga);

        } else if (opcao == 2) {
            char placa[9];
            ler_linha("Digite a placa: ", placa, sizeof(placa));

            int idx = buscar_por_placa(vagas, placa);
            if (idx == -1) {
                printf("VEICULO NAO ENCONTRADO\n");
                continue;
            }

            int hora_saida, minuto_saida;
            int min_entrada = vagas[idx].hora_entrada * 60 + vagas[idx].minuto_entrada;
            int min_saida;

            int eof_saida = 0;
            while (1) {
                hora_saida = ler_inteiro_intervalo("Hora de saida (0 a 23): ", 0, 23);
                if (hora_saida == -1) { eof_saida = 1; break; }
                minuto_saida = ler_inteiro_intervalo("Minuto de saida (0 a 59): ", 0, 59);
                if (minuto_saida == -1) { eof_saida = 1; break; }
                min_saida = hora_saida * 60 + minuto_saida;

                if (min_saida > min_entrada) {
                    break;
                }
                printf("Horario invalido! A saida deve ser posterior a entrada (%02d:%02d).\n",
                       vagas[idx].hora_entrada, vagas[idx].minuto_entrada);
            }
            if (eof_saida) break;

            int duracao = min_saida - min_entrada;
            int horas_dur = duracao / 60;
            int mins_dur = duracao % 60;

            double valor = 5.0;
            if (duracao > 60) {
                int horas_adicionais = (duracao - 60 + 59) / 60;
                valor += 3.0 * horas_adicionais;
            }

            printf("Veiculo: %s\n", vagas[idx].modelo);
            printf("Vaga: %d\n", vagas[idx].vaga);
            printf("Tempo de permanencia: %dh %dmin\n", horas_dur, mins_dur);
            printf("Valor a pagar: R$ %.2f\n", valor);
            printf("Saida registrada com sucesso!\n");

            vagas[idx].ocupada = 0;
            total_saidas++;
            valor_arrecadado += valor;

        } else if (opcao == 3) {
            int ocupadas = contar_ocupadas(vagas);
            printf("\n======== VEICULOS ESTACIONADOS ========\n");
            if (ocupadas == 0) {
                printf("Nenhum veiculo estacionado no momento.\n");
            } else {
                for (int i = 0; i < MAX_VAGAS; i++) {
                    if (vagas[i].ocupada) {
                        printf("Vaga %d | %s | %s | %02d:%02d\n",
                               vagas[i].vaga,
                               vagas[i].placa,
                               vagas[i].modelo,
                               vagas[i].hora_entrada,
                               vagas[i].minuto_entrada);
                    }
                }
            }
            printf("\nVagas ocupadas: %d\n", ocupadas);
            printf("Vagas livres: %d\n", MAX_VAGAS - ocupadas);
            printf("======================================\n");

        } else if (opcao == 4) {
            char placa[9];
            ler_linha("Digite a placa para consulta: ", placa, sizeof(placa));

            int idx = buscar_por_placa(vagas, placa);
            if (idx != -1) {
                printf("Veiculo encontrado!\n");
                printf("Modelo: %s\n", vagas[idx].modelo);
                printf("Vaga: %d\n", vagas[idx].vaga);
                printf("Horario de entrada: %02d:%02d\n",
                       vagas[idx].hora_entrada, vagas[idx].minuto_entrada);
            } else {
                printf("VEICULO NAO ENCONTRADO\n");
            }

        } else if (opcao == 5) {
            int ocupadas = contar_ocupadas(vagas);
            printf("\n========== RESUMO ==========\n");
            printf("Vagas ocupadas: %d\n", ocupadas);
            printf("Vagas livres: %d\n", MAX_VAGAS - ocupadas);
            printf("Total de entradas: %d\n", total_entradas);
            printf("Total de saidas: %d\n", total_saidas);
            printf("Valor arrecadado: R$ %.2f\n", valor_arrecadado);
            printf("============================\n");

        } else if (opcao == 6) {
            printf("Encerrando o sistema de estacionamento.\n");
            break;
        } else {
            printf("Opcao invalida! Escolha entre 1 e 6.\n");
        }
    }

    return 0;
}

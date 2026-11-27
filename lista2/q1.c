#include <stdio.h>
#include <string.h>
#include <ctype.h>

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void ler_string_limitada(const char *prompt, char *destino, int max_chars) {
    char buffer[128];
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            destino[0] = '\0';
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
            printf("Entrada vazia! Tente novamente.\n");
        } else if ((int)len > max_chars) {
            printf("A palavra deve ter no maximo %d caracteres! Tente novamente.\n", max_chars);
        } else {
            strcpy(destino, buffer);
            return;
        }
    }
}

int main(void) {
    int opcao = 0;
    int vitorias = 0;
    int derrotas = 0;

    while (1) {
        printf("\n========== JOGO DA FORCA ==========\n");
        printf("1. Comecar Jogo\n");
        printf("2. Sair\n");
        printf("Escolha uma opcao: ");

        int res = scanf("%d", &opcao);
        if (res == EOF) {
            break;
        }
        if (res != 1) {
            limpar_buffer();
            printf("Opcao invalida! Digite 1 ou 2.\n");
            continue;
        }
        limpar_buffer();

        if (opcao == 2) {
            printf("\n--- Placar Final ---\n");
            printf("Vitorias: %d\n", vitorias);
            printf("Derrotas: %d\n", derrotas);
            printf("Obrigado por jogar! Encerrando o programa.\n");
            break;
        } else if (opcao != 1) {
            printf("Opcao invalida! Digite 1 ou 2.\n");
            continue;
        }

        char palavra[11];
        char linha[11];
        char chute[64];
        int chances = 6;

        ler_string_limitada("\nCadastre a palavra secreta (maximo 10 caracteres): ", palavra, 10);
        int tam_palavra = (int)strlen(palavra);

        for (int i = 0; i < tam_palavra; i++) {
            linha[i] = '_';
        }
        linha[tam_palavra] = '\0';

        int venceu = 0;

        while (chances > 0 && !venceu) {
            printf("\nChances restantes: %d\n", chances);
            printf("Palavra: ");
            for (int i = 0; i < tam_palavra; i++) {
                printf("%c ", linha[i]);
            }
            printf("\n");

            printf("Digite um chute (letra ou palavra): ");
            if (fgets(chute, sizeof(chute), stdin) == NULL) {
                break;
            }
            size_t len_chute = strlen(chute);
            if (len_chute > 0 && chute[len_chute - 1] == '\n') {
                chute[len_chute - 1] = '\0';
                len_chute--;
            } else {
                limpar_buffer();
            }

            if (len_chute == 0) {
                printf("Chute vazio! Digite uma letra ou palavra.\n");
                continue;
            }

            if (len_chute == 1) {
                char letra = chute[0];
                int acertou_letra = 0;

                for (int i = 0; i < tam_palavra; i++) {
                    if (tolower((unsigned char)palavra[i]) == tolower((unsigned char)letra)) {
                        linha[i] = palavra[i];
                        acertou_letra = 1;
                    }
                }

                if (acertou_letra) {
                    printf("Boa! A letra '%c' esta na palavra.\n", letra);
                    if (strcmp(linha, palavra) == 0) {
                        venceu = 1;
                    }
                } else {
                    printf("A letra '%c' nao esta na palavra.\n", letra);
                    chances--;
                }
            } else {
                if (strcmp(chute, palavra) == 0) {
                    strcpy(linha, palavra);
                    venceu = 1;
                } else {
                    int erros = 0;
                    for (int i = 0; chute[i] != '\0'; i++) {
                        if (i >= tam_palavra || chute[i] != palavra[i]) {
                            erros++;
                        }
                    }
                    if (erros == 0) {
                        erros = 1;
                    }
                    printf("Palavra incorreta! Letras erradas contabilizadas: %d.\n", erros);
                    chances -= erros;
                    if (chances < 0) {
                        chances = 0;
                    }
                }
            }
        }

        if (venceu) {
            printf("\nParabens! Voce acertou a palavra: %s\n", palavra);
            vitorias++;
        } else {
            printf("\nSuas chances acabaram! A palavra era: %s\n", palavra);
            derrotas++;
        }
    }

    return 0;
}

#include <stdio.h>
#include <string.h>
#include <ctype.h>

int valor_letra(char c) {
    char upper = (char)toupper((unsigned char)c);
    switch (upper) {
        case 'A': case 'E': case 'I': case 'O': case 'U':
        case 'L': case 'N': case 'R': case 'S': case 'T':
            return 1;
        case 'D': case 'G':
            return 2;
        case 'B': case 'C': case 'M': case 'P':
            return 3;
        case 'F': case 'H': case 'V': case 'W': case 'Y':
            return 4;
        case 'K':
            return 5;
        case 'J': case 'X':
            return 8;
        case 'Q': case 'Z':
            return 10;
        default:
            return 0;
    }
}

int calcular_pontuacao(const char *palavra) {
    int total = 0;
    for (int i = 0; palavra[i] != '\0'; i++) {
        total += valor_letra(palavra[i]);
    }
    return total;
}

int main(void) {
    char palavra[100];

    printf("Digite uma palavra: ");
    if (scanf("%99s", palavra) != 1) {
        printf("Erro na leitura da palavra.\n");
        return 1;
    }

    int pontos = calcular_pontuacao(palavra);
    printf("%s: %d %s\n", palavra, pontos, pontos == 1 ? "ponto" : "pontos");

    return 0;
}

// forca.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "forca.h"

char palavrasecreta[TAMANHO_PALAVRA];
char chutes[26];
int chutesdados = 0;

void limpar_tela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int letraexiste(char letra) {
    size_t tamanho = strlen(palavrasecreta);
    for(size_t j = 0; j < tamanho; j++) {
        if(toupper(letra) == toupper(palavrasecreta[j])) {
            return 1;
        }
    }
    return 0;
}

int chuteserrados() {
    int erros = 0;
    for(int i = 0; i < chutesdados; i++) {
        if(!letraexiste(chutes[i])) {
            erros++;
        }
    }
    return erros;
}

int enforcou() {
    return chuteserrados() >= MAX_ERROS;
}

int ganhou() {
    size_t tamanho = strlen(palavrasecreta);
    for(size_t i = 0; i < tamanho; i++) {
        if(!jachutou(palavrasecreta[i])) {
            return 0;
        }
    }
    return 1;
}

void abertura() {
    printf("/**************************/\n");
    printf("/*   Jogo de Forca       */\n");
    printf("/**************************/\n\n");
}

void chuta() {
    char chute;
    printf("Qual letra? ");
    scanf(" %c", &chute);
    
    // Limpa buffer
    while(getchar() != '\n');
    
    chute = toupper(chute);
    
    // Verifica se já chutou
    if(jachutou(chute)) {
        printf("\nVoce ja chutou essa letra!\n\n");
        return;
    }
    
    if(letraexiste(chute)) {
        printf("Voce acertou: a palavra tem a letra %c\n\n", chute);
    } else {
        printf("\nVoce errou: a palavra NAO tem a letra %c\n\n", chute);
    }
    
    chutes[chutesdados] = chute;
    chutesdados++;
}

int jachutou(char letra) {
    letra = toupper(letra);
    for(int j = 0; j < chutesdados; j++) {
        if(toupper(chutes[j]) == letra) {
            return 1;
        }
    }
    return 0;
}

void desenhaforca() {
    int erros = chuteserrados();
    
    printf("  _______       \n");
    printf(" |/      |      \n");
    printf(" |      %c%c%c  \n", (erros>=1?'(':' '), (erros>=1?'_':' '), (erros>=1?')':' '));
    printf(" |      %c%c%c  \n", (erros>=3?'\\':' '), (erros>=2?'|':' '), (erros>=3?'/': ' '));
    printf(" |       %c     \n", (erros>=2?'|':' '));
    printf(" |      %c %c   \n", (erros>=4?'/':' '), (erros>=4?'\\':' '));
    printf(" |              \n");
    printf(" |__            \n");
    printf("\n\n");
    
    size_t tamanho = strlen(palavrasecreta);
    for(size_t i = 0; i < tamanho; i++) {
        if(jachutou(palavrasecreta[i])) {
            printf("%c ", palavrasecreta[i]);
        } else {
            printf("_ ");
        }
    }
    printf("\n");
}

void escolhepalavra() {
    chutesdados = 0;
    memset(chutes, 0, sizeof(chutes));
    memset(palavrasecreta, 0, sizeof(palavrasecreta));
    
    printf("Digite uma palavra em letras maiusculas: ");
    
    // Leitura segura
    if(fgets(palavrasecreta, TAMANHO_PALAVRA, stdin) != NULL) {
        // Remove newline
        size_t len = strlen(palavrasecreta);
        if(len > 0 && palavrasecreta[len-1] == '\n') {
            palavrasecreta[len-1] = '\0';
        }
    }
    
    // Converte para maiúsculas
    for(size_t i = 0; i < strlen(palavrasecreta); i++) {
        palavrasecreta[i] = toupper(palavrasecreta[i]);
    }
    
    limpar_tela();
}

void adicionapalavra() {
    char quer;
    
    printf("Voce deseja adicionar uma nova palavra no jogo (S/N)? ");
    scanf(" %c", &quer);
    while(getchar() != '\n'); // Limpa buffer
    
    if(toupper(quer) == 'S') {
        char novapalavra[TAMANHO_PALAVRA];
        
        printf("Digite a nova palavra, em letras maiusculas: ");
        if(fgets(novapalavra, TAMANHO_PALAVRA, stdin) != NULL) {
            size_t len = strlen(novapalavra);
            if(len > 0 && novapalavra[len-1] == '\n') {
                novapalavra[len-1] = '\0';
            }
        }
        
        FILE* f = fopen("palavras.txt", "r+");
        if(f == NULL) {
            printf("Banco de dados de palavras nao disponivel\n\n");
            return;
        }
        
        int qtd;
        if(fscanf(f, "%d", &qtd) != 1) {
            printf("Erro ao ler arquivo\n");
            fclose(f);
            return;
        }
        
        qtd++;
        fseek(f, 0, SEEK_SET);
        fprintf(f, "%d", qtd);
        
        fseek(f, 0, SEEK_END);
        fprintf(f, "\n%s", novapalavra);
        
        fclose(f);
        printf("Palavra adicionada com sucesso!\n");
    }
}

void desenhaplacar(int pontos_j1, int pontos_j2) {
    printf("________________________\n");
    printf("| Jogador 1| Jogador 2 |\n");
    printf("|    %2d    |    %2d     |\n", pontos_j1, pontos_j2);
    printf("|__________|___________|\n\n");
}

int main() {
    int pontos_jogador1 = 0;
    int pontos_jogador2 = 0;
    int rodada = 1;
    
    abertura();
    desenhaplacar(pontos_jogador1, pontos_jogador2);
    
    // Jogo em 3 rodadas
    while(rodada <= 3) {
        printf("\n=== RODADA %d ===\n", rodada);
        printf("Jogador %d, escolha a palavra!\n", (rodada % 2 == 1) ? 1 : 2);
        escolhepalavra();
        
        while (!ganhou() && !enforcou()) {
            desenhaforca();
            chuta();
        }
        
        desenhaforca();
        
        if(ganhou()) {
            printf("\nParabens! O jogador %d ganhou esta rodada!\n\n", (rodada % 2 == 0) ? 1 : 2);
            if(rodada % 2 == 0) {
                pontos_jogador1++;
            } else {
                pontos_jogador2++;
            }
            
            printf("       ___________      \n");
            printf("      '.=====.'     \n");
            printf("      .-\\:      /-.    \n");
            printf("     | (|:.     |) |    \n");
            printf("      '-|:.     |-'     \n");
            printf("        \\::.    /      \n");
            printf("         '::. .'        \n");
            printf("           ) (          \n");
            printf("         .' '.        \n");
            printf("        '-------'       \n\n");
        } else {
            printf("\nO jogador foi enforcado!\n");
            printf("A palavra era: %s\n\n", palavrasecreta);
        }
        
        desenhaplacar(pontos_jogador1, pontos_jogador2);
        rodada++;
        
        if(rodada <= 3) {
            printf("Pressione ENTER para continuar...");
            getchar();
        }
    }
    
    printf("\n=== JOGO FINALIZADO ===\n");
    if(pontos_jogador1 > pontos_jogador2) {
        printf("VENCEDOR: Jogador 1 com %d pontos!\n", pontos_jogador1);
    } else if(pontos_jogador2 > pontos_jogador1) {
        printf("VENCEDOR: Jogador 2 com %d pontos!\n", pontos_jogador2);
    } else {
        printf("EMPATE! Ambos com %d pontos!\n", pontos_jogador1);
    }
    
    adicionapalavra();
    
    return 0;
}
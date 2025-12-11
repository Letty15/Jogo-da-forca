// forca.h
#ifndef FORCA_H
#define FORCA_H

#define TAMANHO_PALAVRA 20
#define MAX_ERROS 5

int letraexiste(char letra);
int chuteserrados();
int enforcou();
void abertura();
void chuta();
int jachutou(char letra);
int ganhou();
void desenhaforca();
void escolhepalavra();
void adicionapalavra();
void desenhaplacar(int pontos_j1, int pontos_j2);
void limpar_tela();

#endif


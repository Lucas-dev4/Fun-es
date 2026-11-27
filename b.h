#ifndef B_H
#define B_H
#include <stdbool.h>

typedef struct 
{
    int area;
    char nome[30];
    struct 
    {
        int almas;
        int vida;
        int hmun;
    } itens; 
    bool ativo;
} NPC;

typedef struct
{
    int area;
    int end;
} IndiceInt;

typedef struct
{
    char nome[30];
    int end;
} IndiceStr;

void menu(void);

void ordenar_int(IndiceInt v[], int tam, int aux, int orig);

void ordenar_char(IndiceStr v[], int tam, char aux[], int orig);

int bb_i(IndiceInt v_int[], int inicio, int fim, int chave);

int bb_c(IndiceStr v_char[], int inicio, int fim, const char chave[]);

void inserir(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int* tam, int cap);

void buscar(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int tam);

void alterar(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int tam);

void excluir(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int tam); 

void limpa(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int* tam);

void lista(NPC v[], IndiceStr v_char[], IndiceInt v_int[], int tam);

void inserir_lote(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int* tam, int cap);

#endif

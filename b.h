#ifndef B_H
#define B_H
#define bool int
#define true 1
#define false 0


typedef struct 
{
    int area;
    char nome[30];
    struct 
    {
        int almas;
        int vida;
        int hmun;
    } status; 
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

void inserir(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int* tam, int cap);

void buscar();

void alterar();

void excluir();

void lixeira();

void lista();

#endif

#include <stdio.h>
#include <string.h>
#include "b.h"

void menu()
{
    printf("\n1-Inserir | 2-Buscar | 3-Alterar | 4-Excluir\n5-Lixeira | 6-Listar | 7-Sair\n> ");        
}

void ordenar_int(IndiceInt v_int[], int tam, int aux, int orig)
{
    int j = tam - 1;
    while (j >= 0 && v_int[j].area > aux)
    {
        v_int[j + 1] = v_int[j];
        j = j - 1;
    }
    v_int[j + 1].area = aux;
    v_int[j + 1].end = orig;
}

void ordenar_char(IndiceStr v_char[], int tam, char aux[], int orig)
{
    int j = tam - 1;
    while (j >= 0 && strcmp(v_char[j].nome, aux) > 0)
    {
        v_char[j + 1] = v_char[j];
        j = j - 1;
    }
    strcpy(v_char[j + 1].nome, aux);
    v_char[j + 1].end = orig;
}

void inserir(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int* tam, int cap)
{
    int a = 1;
    while(a != 2)
    {
        if(*tam >= cap)
        {
            printf("Erro: Capacidade máxima do vetor atingida!\n");
            return;    
        }
        int i = *tam;
        printf("\n-- NPC n° [%d] --\n", i + 1);
        printf("Nome: ");
        scanf(" %[^\n]", v[i].nome);
        printf("\nArea: ");
        scanf("%d", &v[i].area);
        printf("\nVida: ");
        scanf("%d", &v[i].status.vida);
        printf("\nAlmas: ");
        scanf("%d", &v[i].status.almas);
        printf("\nHumanidades: ");
        scanf("%d", &v[i].status.hmun);
        v[i].ativo = true;
        ordenar_int(v_int, *tam, v[i].area, i);
        ordenar_char(v_char, *tam, v[i].nome, i);        
        (*tam)++;
        printf("\nNPC '%s' cadastrado!\n", v[i].nome);
        printf("\nContinua:\nSim - (1)\nNão - (2)\n> ");
        scanf("%d", &a);
        switch(a)
        {
            case 1: break;
            case 2: break;
            default: 
                printf("Opção Inválida!\n");
        } 
    }
}

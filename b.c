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

int bb_i(IndiceInt v_int[], int inicio, int fim, int chave)
{
    if (inicio > fim) return -1;
    int meio = inicio + (fim - inicio) / 2;
    if (v_int[meio].area == chave) return v_int[meio].end; 
    if (v_int[meio].area < chave) return bb_i(v_int, meio + 1, fim, chave);
    else return bb_i(v_int, inicio, meio - 1, chave); 
}

int bb_c(IndiceStr v_char[], int inicio, int fim, const char chave[])
{
    if (inicio > fim) return -1;
    int meio = inicio + (fim - inicio) / 2;
    int comp = strcmp(v_char[meio].nome, chave);
    if (comp == 0) return v_char[meio].end;
    if (comp < 0) return bb_c(v_char, meio + 1, fim, chave);
    else return bb_c(v_char, inicio, meio - 1, chave);
}

void buscar(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int tam)
{
    if (tam == 0)
    {
        printf("\nNenhum NPC cadastrado.\n");
        return;
    }

    int a = 1;
    char chave_c[30];
    int chave_i;
    int i;

    while (a != 3)
    {
        printf("\nBuscar por:\n1- Nome\n2- Area\n3- Voltar\n> ");
        scanf("%d", &a);
        switch (a)
        {
            case 1:
                printf("Digite o Nome para buscar: ");
                scanf(" %29[^\n]", chave_c);
                i = bb_c(v_char, 0, tam - 1, chave_c);
                if (i != -1 && v[i].ativo)
                {
                    printf("\n--- NPC Encontrado ---");
                    printf("\nNome: %s", v[i].nome);
                    printf("\nArea: %d", v[i].area);
                    printf("\nVida: %d", v[i].itens.vida);
                    printf("\nAlmas: %d", v[i].itens.almas);
                    printf("\nHumanidades: %d\n", v[i].itens.hmun);
                }
                else
                {
                    printf("\nNPC nao encontrado no banco de dados (ou esta na lixeira).\n");
                }
                break;
            case 2:
                printf("Digite a Area para buscar: ");
                scanf("%d", &chave_i);
                i = bb_i(v_int, 0, tam - 1, chave_i);
                if (i != -1 && v[i].ativo)
                {
                    printf("\n--- NPC Encontrado ---");
                    printf("\nNome: %s", v[i].nome);
                    printf("\nArea: %d", v[i].area);
                    printf("\nVida: %d", v[i].itens.vida);
                    printf("\nAlmas: %d", v[i].itens.almas);
                    printf("\nHumanidades: %d\n", v[i].itens.hmun);
                }
                else
                {
                    printf("\nNPC nao encontrado no banco de dados (ou esta na lixeira).\n");
                }
                break;
            case 3:
                break;
            default:
                printf("Opcao Invalida!\n");
        }
    }
}

void inserir(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int* tam, int cap)
{
    int a = 1;
    while (a != 2)
    {
        if (*tam >= cap)
        {
            printf("Erro: Capacidade maxima do vetor atingida!\n");
            return;    
        }
        int i = *tam;
        printf("\n-- NPC n° [%d] --\n", i + 1);
        printf("Nome: ");
        scanf(" %29[^\n]", v[i].nome);
        printf("Area: ");
        scanf("%d", &v[i].area);
        printf("Vida: ");
        scanf("%d", &v[i].itens.vida);
        printf("Almas: ");
        scanf("%d", &v[i].itens.almas);
        printf("Humanidades: ");
        scanf("%d", &v[i].itens.hmun);
        
        v[i].ativo = true;
        
        ordenar_int(v_int, *tam, v[i].area, i);
        ordenar_char(v_char, *tam, v[i].nome, i);        
        (*tam)++;

        printf("\nNPC '%s' cadastrado!\n", v[i].nome);
        printf("\nContinuar:\nSim - (1)\nNao - (2)\n> ");
        scanf("%d", &a);
        if (a != 1 && a != 2)
        {
            printf("Opcao Invalida!\n");
            break;
        }
    }
}

void alterar(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int tam)
{
    if (tam == 0)
    {
        printf("\nNenhum NPC cadastrado.\n");
        return;
    }

    char chave_c[30];
    printf("\nDigite o Nome do NPC que deseja alterar: ");
    scanf(" %29[^\n]", chave_c);

    int i = bb_c(v_char, 0, tam - 1, chave_c);
    if (i != -1 && v[i].ativo)
    {
        printf("\n--- Alterando dados de: %s ---\n", v[i].nome);
        printf("Novo Nome: ");
        scanf(" %29[^\n]", v[i].nome);
        printf("Nova Area: ");
        scanf("%d", &v[i].area);
        printf("Nova Vida: ");
        scanf("%d", &v[i].itens.vida);
        printf("Novas Almas: ");
        scanf("%d", &v[i].itens.almas);
        printf("Novas Humanidades: ");
        scanf("%d", &v[i].itens.hmun);

        for (int j = 0; j < tam; j++)
        {
            ordenar_int(v_int, j, v[j].area, j);
            ordenar_char(v_char, j, v[j].nome, j);
        }

        printf("\nDados do NPC alterados com sucesso!\n");
    }
    else
    {
        printf("\nNPC nao encontrado ou esta na lixeira!\n");
    }
}

void excluir(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int tam)
{
    if (tam == 0)
    {
        printf("\nNenhum NPC cadastrado.\n");
        return;
    }

    char chave_c[30];
    printf("\nDigite o Nome do NPC que deseja excluir (mover para a lixeira): ");
    scanf(" %29[^\n]", chave_c);

    int i = bb_c(v_char, 0, tam - 1, chave_c);
    if (i != -1 && v[i].ativo)
    {
        v[i].ativo = false;
        printf("\nNPC '%s' enviado para a lixeira!\n", v[i].nome);
    }
    else
    {
        printf("\nNPC nao encontrado ou ja esta na lixeira!\n");
    }
}

void lista(NPC v[], IndiceStr v_char[], IndiceInt v_int[], int tam)
{
    if (tam == 0)
    {
        printf("\nBanco de dados vazio.\n");
        return;
    }

    int a = 1;
    while (a != 4)
    {
        printf("\n1- Lista por Nome\n2- Lista por Area\n3- Lixeira\n4- Sair\n> ");
        scanf("%d", &a);
        switch (a)
        {
            case 1:
                printf("\n--- Listagem por Nome ---\n");
                for (int i = 0; i < tam; i++)
                {
                    int idx = v_char[i].end;
                    if (v[idx].ativo)
                    {
                        printf("Nome: %-20s | Area: %d\n", v[idx].nome, v[idx].area);
                    }
                }
                break;
            case 2:
                printf("\n--- Listagem por Area ---\n");
                for (int i = 0; i < tam; i++)
                {
                    int idx = v_int[i].end;
                    if (v[idx].ativo)
                    {
                        printf("Area: %-5d | Nome: %s\n", v[idx].area, v[idx].nome);
                    }
                }
                break;
            case 3:
                printf("\n--- Lixeira (NPCs Inativos) ---\n");
                for (int i = 0; i < tam; i++)
                {
                    if (!v[i].ativo)
                    {
                        printf("Nome: %-20s | Area: %d\n", v[i].nome, v[i].area);
                    }
                }
                break;
            case 4:
                break;
            default:
                printf("Opcao Invalida!\n");
                break;
        }
    }
}

void limpa(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int* tam)
{
    int novo = 0;
    for (int i = 0; i < *tam; i++)
    {
        if (v[i].ativo == true)
        {
            v[novo] = v[i];
            novo++;
        }
    }
    *tam = novo; 
    for (int i = 0; i < *tam; i++)
    {
        ordenar_int(v_int, i, v[i].area, i);
        ordenar_char(v_char, i, v[i].nome, i);
    }
    printf("\nLixeira esvaziada e indices totalmente reconstruidos!\n");
}
#include <stdio.h>
#include <string.h>
#include "b.h"

void menu()
{
    printf("\n========================================\n");
    printf("               MENU PRINCIPAL\n");
    printf("========================================\n");
    printf("[1] Inserir\n");
    printf("[2] Buscar\n");
    printf("[3] Alterar\n");
    printf("[4] Excluir\n");
    printf("[5] Lixeira\n");
    printf("[6] Listar\n");
    printf("[7] Sair\n");
    printf("----------------------------------------\n");
    printf("Opcao: ");
    fflush(stdout);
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
    int esquerda = inicio;
    int direita = fim + 1;

    while (esquerda < direita)
    {
        int meio = esquerda + (direita - esquerda) / 2;
        if (v_int[meio].area < chave)
        {
            esquerda = meio + 1;
        }
        else
        {
            direita = meio;
        }
    }

    if (esquerda <= fim && v_int[esquerda].area == chave) return esquerda;
    return -1;
}

int bb_c(IndiceStr v_char[], int inicio, int fim, const char chave[])
{
    int esquerda = inicio;
    int direita = fim + 1;

    while (esquerda < direita)
    {
        int meio = esquerda + (direita - esquerda) / 2;
        if (strcmp(v_char[meio].nome, chave) < 0)
        {
            esquerda = meio + 1;
        }
        else
        {
            direita = meio;
        }
    }

    if (esquerda <= fim && strcmp(v_char[esquerda].nome, chave) == 0) return esquerda;
    return -1;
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
        printf("\nBuscar por:\n[1] Nome\n[2] Area\n[3] Voltar\nOpcao: ");
        scanf("%d", &a);
        switch (a)
        {
            case 1:
            {
                printf("Digite o nome para buscar: ");
                scanf(" %29[^\n]", chave_c);
                i = bb_c(v_char, 0, tam - 1, chave_c);
                int encontrou = 0;
                while (i != -1 && i < tam && strcmp(v_char[i].nome, chave_c) == 0)
                {
                    int indice = v_char[i].end;
                    if (v[indice].ativo)
                    {
                        encontrou = 1;
                        printf("\n========================================\n");
                        printf("               NPC ENCONTRADO\n");
                        printf("========================================\n");
                        printf("Nome         : %s\n", v[indice].nome);
                        printf("Area         : %d\n", v[indice].area);
                        printf("Vida         : %d\n", v[indice].itens.vida);
                        printf("Almas        : %d\n", v[indice].itens.almas);
                        printf("Humanidades  : %d\n", v[indice].itens.hmun);
                    }
                    i++;
                }
                if (!encontrou)
                {
                    printf("\nNPC nao encontrado ou esta na lixeira.\n");
                }
                break;
            }
            case 2:
            {
                printf("Digite a area para buscar: ");
                scanf("%d", &chave_i);
                i = bb_i(v_int, 0, tam - 1, chave_i);
                int encontrou = 0;
                while (i != -1 && i < tam && v_int[i].area == chave_i)
                {
                    int indice = v_int[i].end;
                    if (v[indice].ativo)
                    {
                        encontrou = 1;
                        printf("\n========================================\n");
                        printf("               NPC ENCONTRADO\n");
                        printf("========================================\n");
                        printf("Nome         : %s\n", v[indice].nome);
                        printf("Area         : %d\n", v[indice].area);
                        printf("Vida         : %d\n", v[indice].itens.vida);
                        printf("Almas        : %d\n", v[indice].itens.almas);
                        printf("Humanidades  : %d\n", v[indice].itens.hmun);
                    }
                    i++;
                }
                if (!encontrou)
                {
                    printf("\nNPC nao encontrado ou esta na lixeira.\n");
                }
                break;
            }
            case 3:
                break;
            default:
                printf("Opcao invalida!\n");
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
            printf("Erro: capacidade maxima do vetor atingida.\n");
            return;    
        }
        int i = *tam;
        printf("\n========================================\n");
        printf("               NOVO NPC [%d]\n", i + 1);
        printf("========================================\n");
        printf("Nome         : ");
        fflush(stdout);
        if (scanf(" %29[^\n]", v[i].nome) != 1) return;
        printf("Area         : ");
        scanf("%d", &v[i].area);
        printf("Vida         : ");
        scanf("%d", &v[i].itens.vida);
        printf("Almas        : ");
        scanf("%d", &v[i].itens.almas);
        printf("Humanidades  : ");
        scanf("%d", &v[i].itens.hmun);
        
        v[i].ativo = true;
        
        ordenar_int(v_int, *tam, v[i].area, i);
        ordenar_char(v_char, *tam, v[i].nome, i);        
        (*tam)++;

        printf("\nNPC '%s' cadastrado com sucesso.\n", v[i].nome);
        do
        {
            printf("\nDeseja continuar?\n[1] Sim\n[2] Nao\nOpcao: ");
            scanf("%d", &a);
            if (a != 1 && a != 2)
            {
                printf("Opcao invalida. Digite 1 ou 2.\n");
            }
        }
        while (a != 1 && a != 2);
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
    printf("\nDigite o nome do NPC que deseja alterar: ");
    scanf(" %29[^\n]", chave_c);

    int i = bb_c(v_char, 0, tam - 1, chave_c);
    if (i != -1) i = v_char[i].end;
    if (i != -1 && v[i].ativo)
    {
        printf("\n========================================\n");
        printf("       ALTERANDO DADOS DE: %s\n", v[i].nome);
        printf("========================================\n");
        printf("Novo nome        : ");
        scanf(" %29[^\n]", v[i].nome);
        printf("Nova area        : ");
        scanf("%d", &v[i].area);
        printf("Nova vida        : ");
        scanf("%d", &v[i].itens.vida);
        printf("Novas almas      : ");
        scanf("%d", &v[i].itens.almas);
        printf("Novas humanidades: ");
        scanf("%d", &v[i].itens.hmun);

        for (int j = 0; j < tam; j++)
        {
            ordenar_int(v_int, j, v[j].area, j);
            ordenar_char(v_char, j, v[j].nome, j);
        }

        printf("\nDados do NPC alterados com sucesso.\n");
    }
    else
    {
        printf("\nNPC nao encontrado ou esta na lixeira.\n");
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
    printf("\nDigite o nome do NPC que deseja excluir (mover para a lixeira): ");
    scanf(" %29[^\n]", chave_c);

    int i = bb_c(v_char, 0, tam - 1, chave_c);
    if (i != -1) i = v_char[i].end;
    if (i != -1 && v[i].ativo)
    {
        v[i].ativo = false;
        printf("\nNPC '%s' enviado para a lixeira.\n", v[i].nome);
    }
    else
    {
        printf("\nNPC nao encontrado ou ja esta na lixeira.\n");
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
        printf("\n[1] Lista por nome\n[2] Lista por area\n[3] Lixeira\n[4] Voltar ao menu principal\nOpcao: ");
        if (scanf("%d", &a) != 1)
        {
            return;
        }
        switch (a)
        {
            case 1:
                printf("\n========================================\n");
                printf("             LISTAGEM POR NOME\n");
                printf("========================================\n");
                printf("%-25s | %-10s\n", "NOME", "AREA");
                printf("----------------------------------------\n");
                for (int i = 0; i < tam; i++)
                {
                    int idx = v_char[i].end;
                    if (v[idx].ativo)
                    {
                        printf("%-25s | %-10d\n",
                        v[idx].nome,
                        v[idx].area);
                    }
                }
                break;
            case 2:
                printf("\n========================================\n");
                printf("             LISTAGEM POR AREA\n");
                printf("========================================\n");
                printf("%-25s | %-10s\n", "NOME", "AREA");
                printf("----------------------------------------\n");
                for (int i = 0; i < tam; i++)
                {
                    int idx = v_int[i].end;
                    if (v[idx].ativo)
                    {
                        printf("%-25s | %-10d\n", v[idx].nome, v[idx].area);
                    }
                }
                break;
            case 3:
                printf("\n========================================\n");
                printf("                  LIXEIRA\n");
                printf("========================================\n");
                printf("%-25s | %-10s\n", "NOME", "AREA");
                printf("----------------------------------------\n");
                for (int i = 0; i < tam; i++)
                {
                    if (!v[i].ativo)
                    {
                        printf("%-25s | %-10d\n", v[i].nome, v[i].area);
                    }
                }
                break;
            case 4:
                break;
            default:
                printf("Opcao invalida!\n");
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
    printf("\nLixeira esvaziada e indices totalmente reconstruidos.\n");
}
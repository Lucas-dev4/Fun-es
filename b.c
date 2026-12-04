#include <stdio.h>
#include <stdlib.h>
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

int comparar_indice_int(const void *a, const void *b)
{
    const IndiceInt *ia = a;
    const IndiceInt *ib = b;

    if (ia->area != ib->area) return (ia->area > ib->area) - (ia->area < ib->area);
    return (ia->end > ib->end) - (ia->end < ib->end);
}

int comparar_indice_char(const void *a, const void *b)
{
    const IndiceStr *ia = a;
    const IndiceStr *ib = b;

    int resultado = strcmp(ia->nome, ib->nome);
    if (resultado != 0) return resultado;
    return (ia->end > ib->end) - (ia->end < ib->end);
}

void reconstruir_indices(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int tam)
{
    for (int i = 0; i < tam; i++)
    {
        v_int[i].area = v[i].area;
        v_int[i].end = i;
        strcpy(v_char[i].nome, v[i].nome);
        v_char[i].end = i;
    }

    qsort(v_int, (size_t)tam, sizeof(v_int[0]), comparar_indice_int);
    qsort(v_char, (size_t)tam, sizeof(v_char[0]), comparar_indice_char);
}

/* Insere o novo índice na posição ordenada, deslocando os seguintes. */
void ordenar_int(IndiceInt v_int[], int tam, int aux, int orig)
{
    int i = tam;

    while (i > 0 &&
           (v_int[i - 1].area > aux ||
            (v_int[i - 1].area == aux && v_int[i - 1].end > orig)))
    {
        v_int[i] = v_int[i - 1];
        i--;
    }

    v_int[i].area = aux;
    v_int[i].end = orig;
}

/* Insere o novo índice por nome, deslocando os seguintes. */
void ordenar_char(IndiceStr v_char[], int tam, char aux[], int orig)
{
    int i = tam;

    while (i > 0)
    {
        int cmp = strcmp(v_char[i - 1].nome, aux);

        if (cmp < 0 || (cmp == 0 && v_char[i - 1].end < orig))
            break;

        v_char[i] = v_char[i - 1];
        i--;
    }

    strcpy(v_char[i].nome, aux);
    v_char[i].end = orig;
}

int bb_i(IndiceInt v_int[], int inicio, int fim, int chave)
{
    if (inicio > fim) return -1;

    int meio = inicio + (fim - inicio) / 2;

    if (v_int[meio].area < chave)
        return bb_i(v_int, meio + 1, fim, chave);
    if (v_int[meio].area > chave)
        return bb_i(v_int, inicio, meio - 1, chave);

    int anterior = bb_i(v_int, inicio, meio - 1, chave);
    return (anterior != -1) ? anterior : meio;
}

int bb_c(IndiceStr v_char[], int inicio, int fim, const char chave[])
{
    if (inicio > fim) return -1;

    int meio = inicio + (fim - inicio) / 2;
    int cmp = strcmp(v_char[meio].nome, chave);

    if (cmp < 0)
        return bb_c(v_char, meio + 1, fim, chave);
    if (cmp > 0)
        return bb_c(v_char, inicio, meio - 1, chave);

    int anterior = bb_c(v_char, inicio, meio - 1, chave);
    return (anterior != -1) ? anterior : meio;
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
        } while (a != 1 && a != 2);
    }
}

int achar_ativo(NPC v[], IndiceStr v_char[], int tam, const char nome[])
{
    int i = bb_c(v_char, 0, tam - 1, nome);
    if (i == -1) return -1;

    int qtd = 0, achado = -1;

    for (int j = i; j < tam && strcmp(v_char[j].nome, nome) == 0; j++)
    {
        int idx = v_char[j].end;
        if (v[idx].ativo) { qtd++; achado = idx; }
    }
    if (qtd <= 1) return achado;

    int area;
    printf("Ha %d NPCs ativos com esse nome. Digite a area: ", qtd);
    scanf("%d", &area);
    for (int j = i; j < tam && strcmp(v_char[j].nome, nome) == 0; j++)
    {
        int idx = v_char[j].end;
        if (v[idx].ativo && v[idx].area == area) return idx;
    }
    return -1;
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

    int i = achar_ativo(v, v_char, tam, chave_c);
    if (i != -1)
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

        reconstruir_indices(v, v_int, v_char, tam);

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

    int i = achar_ativo(v, v_char, tam, chave_c);
    if (i != -1)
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
    while (a != 5)
    {
        printf("\n[1] Lista por nome\n");
        printf("[2] Lista por area\n");
        printf("[3] Lixeira\n");
        printf("[4] Vetor original\n");
        printf("[5] Voltar ao menu principal\nOpcao: ");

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
                        printf("%-25s | %-10d\n", v[idx].nome, v[idx].area);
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
                printf("\n========================================\n");
                printf("              VETOR ORIGINAL\n");
                printf("========================================\n");
                printf("%-25s | %-10s | %-6s\n", "NOME", "AREA", "ATIVO");
                printf("----------------------------------------------\n");

                for (int i = 0; i < tam; i++)
                {
                    printf("%-25s | %-10d | %-6s\n",
                           v[i].nome,
                           v[i].area,
                           v[i].ativo ? "Sim" : "Nao");
                }
                break;

            case 5:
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
        if (v[i].ativo)
        {
            v[novo] = v[i];
            novo++;
        }
    }

    *tam = novo;
    reconstruir_indices(v, v_int, v_char, novo);

    printf("\nLixeira esvaziada e indices totalmente reconstruidos.\n");
}

void inserir_lote(NPC v[], IndiceInt v_int[], IndiceStr v_char[], int* tam, int cap)
{
    int n, inseridos = 0, descartados = 0;
    NPC t;

    printf("Quantidade: ");
    if (scanf("%d", &n) != 1 || n <= 0) return;

    for (int k = 0; k < n; k++)
    {
        if (scanf(" %29[^\n]", t.nome) != 1) break;
        scanf("%d %d %d %d", &t.area, &t.itens.vida, &t.itens.almas, &t.itens.hmun);

        if (*tam >= cap) { descartados++; continue; }

        t.ativo = true;
        int i = *tam;
        v[i] = t;
        ordenar_int(v_int, *tam, t.area, i);
        ordenar_char(v_char, *tam, t.nome, i);
        (*tam)++;
        inseridos++;
    }

    printf("\n%d NPC(s) inserido(s).\n", inseridos);
    if (descartados) printf("%d descartado(s): capacidade cheia.\n", descartados);
}

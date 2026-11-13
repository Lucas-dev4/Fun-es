#include <stdio.h>
#include <stdlib.h>
#include "b.h"

int main()
{
    int a = 0, cap = 60, tam = 0;
    NPC v[60];
    IndiceInt v_int[60];
    IndiceStr v_char[60];

    while (a != 7)
    {
        menu();
        if (scanf("%d", &a) != 1) break;
        system("clear");
        switch (a)
        {
            case 1:
                inserir(v, v_int, v_char, &tam, cap);
                break;
            case 2:
                buscar(v, v_int, v_char, tam);
                break;
            case 3:
                alterar(v, v_int, v_char, tam);
                break;
            case 4:
                excluir(v, v_int, v_char, tam);
                break;
            case 5:
                limpa(v, v_int, v_char, &tam);
                break;
            case 6:
                lista(v, v_char, v_int, tam);
                break;
            case 7:
                printf("\nSaindo do programa...\n");
                break;
            default:
                printf("Opcao Invalida!\n");
        }
        if (feof(stdin)) break;
    }
    return 0;
}
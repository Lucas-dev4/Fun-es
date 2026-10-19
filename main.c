#include <stdio.h>
#include <stdbool.h> 
#include "b.h"


int main()
{
    int a = 0, cap = 60, tam = 0;
    NPC v[60];
    IndiceInt v_int[60];
    IndiceStr v_char[60];
    while(a != 7)
    {
        menu();
        scanf("%d", &a);
        switch(a)
        {
            case 1:
                inserir(v, v_int, v_char, &tam, cap);
                break;
            case 2:
                //buscar(v, &tam);
                break;
            case 3:
                //Função para Alterar a terceira campo
                break;
            case 4:
                //Função para mandar para o lixo, marca!
                break;
            case 5:
                //Função para monstra o lixo e excluir
                break;
            case 6:
                //Função para Lista de 3 formas diferentes: Normal, Int, e string
                break;
            case 7: break;
            default: 
                printf("Opção Inválida!\n");
        }
    }
}

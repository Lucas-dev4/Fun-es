#include <stdio.h>

//v -> vetor normal
//v_int -> vetor ordenado por area (int)
//v_char -> vetor ordenado por nome (char)
//criar na struct uma variavel para conta o "tam" de cada vetor
// void lista(tip v, tip v_char, tip v_int)
// {
//     int a = 1;
//     while(a != 4)
//     {
//         printf("- Lista por nome [1]\n- Lista por Area [2]\n- Lixeira [3]\n- Sair [4]\n> ");
//         scanf("%d", &a);
//         switch(a)
//         {
//             case 1:
//                 for(int i = 0; i < v_char.tam; i++) printf("Nome: %s\n",v_char[i]);
//                 break;
//             case 2:
//                 for(int i = 0; i < v_int.tam; i++) printf("Area: %d\n",v_int[i]);
//                 break;
//             case 3:
//                 for(int i = 0; i < v.tam; i++)
//                 {
//                     if(v[i].lixo == true)
//                     {
//                         printf("Nome: %s\nArea: %d", v[i].nome, v[i].area);
//                     }
//                 }
//                 break;
//             case 4:
//                 break;
//             default:
//                 break;

//         }
//     }
// }

// void limpa(tip &v)
// {
//     int novo = 0;
//     for(int i = 0; i < v.tam; i++)
//     {
//         if(v.dados[i].lixo == false) 
//         {
//             v.dados[novo] = v.dados[i];
//             novo_tamanho++;
//         }
//     }
//     v.tam = novo_tamanho;
//     // puxar aqui as duas funcoes de organizacao
// }

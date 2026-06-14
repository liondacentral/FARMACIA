#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "menu.h"
#include "remedio.h"
#include <locale.h>
void menuPrincipal(Remedio *remedios, int *totalRemedios, int *proximoId) {
    int opcao;

    do{
        printf("\n=======================================================\n");
        printf("    SISTEMA DE GERENCIAMENTO DE REMEDIOS    \n");
        printf("========================================================\n");
        printf("1. Cadastrar remedio\n");
       printf("2. Listar remedios\n");
       printf("3. Vender remedio\n");
       printf("4. Consultar lucro\n");
       printf("5. Verificar validade\n");
       printf("0. Sair\n");
       printf("Escolha uma opcao: ");
       scanf("%d", &opcao);
       limparBuffer();

       switch(opcao) {
           case 1:
               cadastrarRemedio(remedios, totalRemedios, proximoId);
               break;
           case 2:
               listarRemedios(remedios, *totalRemedios);
               break;
           case 3:
               venderRemedio(remedios, *totalRemedios);
               break;
           case 4:
               consultarLucro();
               break;
           case 5:
               verificarValidade(remedios, *totalRemedios);
               break;
           case 0:
               printf("Saindo...\n");
               break;
           default:
               printf("Opcao invalida!\n");
       }

    } while (opcao != 0);
    
}
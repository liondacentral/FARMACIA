#include "remedio.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
float lucroTotalAcumulado = 0;
void limparBuffer(void) {
    while (getchar() != '\n');
}

void obterDataAtual(Data *data) {
   printf("Digite a data atual (dd/mm/aaaa): ");
   scanf("%d/%d/%d", &data->dia, &data->mes, &data->ano);
   limparBuffer();
}

int compararData(Data data1, Data data2) {
   if (data1.ano != data2.ano) {
       return data1.ano - data2.ano;
   }
   if (data1.mes != data2.mes) {
       return data1.mes - data2.mes;
   }
   return data1.dia - data2.dia;
}

int verificarEstoque(Remedio *remedios, int totalRemedios, int id, int quantidade) {
for(int i= 0; i < totalRemedios; i++) {
 if(remedios[i].id == id && remedios[i].ativo) {
  if(remedios[i].quantidade >= quantidade) {
   return 1;
  } else {
   return 0;
  }
 }
}
   return 0;
}

int medicamentoValido(Remedio *remedios, int totalRemedios, int id) {
    Data atual;
    obterDataAtual(&atual);
    for (int i = 0; i < totalRemedios; i++) {
        if(remedios[i].id == id && remedios[i].ativo) {
            return compararData(remedios[i].validade, atual) >= 0;
        }
    }
    return 0;
}



void listarRemedios(Remedio *remedios, int totalRemedios) {
    printf("\n=== LISTA DE MEDICAMENTOS ===\n");
    int encontrou = 0;
    for(int i = 0; i < totalRemedios; i++) {
        if(remedios[i].ativo) {  
            printf("ID: %d\n", remedios[i].id);
            printf("Nome: %s\n", remedios[i].nome);
            printf("Quantidade: %d\n", remedios[i].quantidade);
            printf("Preço: R$ %.2f\n", remedios[i].preco);
            printf("Validade: %02d/%02d/%04d\n", 
                   remedios[i].validade.dia, 
                   remedios[i].validade.mes, 
                   remedios[i].validade.ano);
            printf("----------------\n");
            encontrou = 1;
        }
    }
    if(!encontrou) printf("Nenhum medicamento cadastrado.\n");
}


void cadastrarRemedio(Remedio *remedios, int *totalRemedios, int *proximoId) {
if (*totalRemedios >= MAX_REMEDIOS) {
    printf("Limite de remedios atingido!\n");
    return;
}
Remedio novo;
novo.id = *proximoId;
*proximoId += 1;
novo.ativo = 1;

printf("Nome: ");
fgets(novo.nome, NOME_TAM, stdin);
novo.nome[strcspn(novo.nome, "\n")] = 0;

printf("Quantidade: ");
scanf("%d", &novo.quantidade);
limparBuffer();

printf("Preco: ");
scanf("%f", &novo.preco);
limparBuffer();

printf("Data de validade (dd/mm/aaaa): ");
scanf("%d/%d/%d", &novo.validade.dia, &novo.validade.mes, &novo.validade.ano);
limparBuffer();

remedios[*totalRemedios] = novo;
(*totalRemedios)++;
printf("Remedio cadastrado com sucesso!\n");
}

void venderRemedio(Remedio *remedios, int totalRemedios) {
    int id, quantidade;
    printf("Digite o ID do remedio: ");
    scanf("%d", &id);
    limparBuffer();
    
    int indice = -1;
    for(int i = 0; i < totalRemedios; i++) {
        if(remedios[i].id == id && remedios[i].ativo) {
            indice = i;
            break;
        }
    }
    
    if(indice == -1) {
        printf("Medicamento nao encontrado.\n");
        return;
    }
    
    if(!medicamentoValido(remedios, totalRemedios, id)) {
        printf("Este medicamento esta vencido! Nao pode ser vendido.\n");
        return;
    }
    
    printf("Quantidade desejada: ");
    scanf("%d", &quantidade);
    limparBuffer();
    
    if(verificarEstoque(remedios, totalRemedios, id, quantidade)) {
        remedios[indice].quantidade -= quantidade;
        float total = quantidade * remedios[indice].preco;
        lucroTotalAcumulado += total; 
        printf("Venda realizada! Total: R$ %.2f\n", total);
        printf("Estoque restante: %d\n", remedios[indice].quantidade);
    } else {
        printf("Estoque insuficiente. Disponivel: %d\n", remedios[indice].quantidade);
    }
}

void verificarValidade(Remedio *remedios, int totalRemedios) {
    Data atual;
    obterDataAtual(&atual);   // pede a data UMA vez
    
    printf("\n==== CONTROLE DE VALIDADE =====\n");
    int vencidos = 0;
    int proximos = 0;
    
    for(int i = 0; i < totalRemedios; i++) {
        if(!remedios[i].ativo) continue;  // ignora removidos
        
        int diff = compararData(remedios[i].validade, atual);
        
        if(diff < 0) {
            printf("[VENCIDO] ");
            printf("ID: %d - %s - Validade: %02d/%02d/%04d\n",
                   remedios[i].id, remedios[i].nome,
                   remedios[i].validade.dia, remedios[i].validade.mes, remedios[i].validade.ano);
            vencidos++;
        }
        else if(diff <= 30) {   // vence em até 30 dias
            printf("[PROXIMO AO VENCIMENTO] ");
            printf("ID: %d - %s - Validade: %02d/%02d/%04d\n",
                   remedios[i].id, remedios[i].nome,
                   remedios[i].validade.dia, remedios[i].validade.mes, remedios[i].validade.ano);
            proximos++;
        }
    }
    
    if(vencidos == 0 && proximos == 0)
        printf("Nenhum medicamento vencido ou proximo do vencimento.\n");
    else {
        printf("--------------------------------\n");
        printf("Total de remedios vencidos: %d\n", vencidos);
        printf("Total de remedios proximos ao vencimento: %d\n", proximos);
    }
    printf("================================\n");
}
void consultarLucro(void) {
      printf("\n==== LUCRO TOTAL (VENDAS REALIZADAS) =====\n");
    printf("Lucro acumulado: R$ %.2f\n", lucroTotalAcumulado);
    printf("===========================================\n");
}

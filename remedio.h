#ifndef REMEDIO_H
#define REMEDIO_H

#define NOME_TAM 50
#define MAX_REMEDIOS 100

typedef struct {
   int dia, mes, ano;
} Data;

typedef struct {
   int id;
   char nome[NOME_TAM];
   int quantidade;
   float preco;
   Data validade;
   int ativo;
} Remedio;

void carregarRemedios(Remedio *remedios, int *totalRemedios);
void cadastrarRemedio(Remedio *remedios, int *totalRemedios, int *proximoId);
void listarRemedios(Remedio *remedios, int totalRemedios);
void venderRemedio(Remedio *remedios, int totalRemedios);
void consultarLucro(void);
int verificarEstoque(Remedio *remedios, int totalRemedios, int id, int quantidade);
void verificarValidade(Remedio *remedios, int totalRemedios);
void obterDataAtual(Data *data);
int medicamentoValido(Remedio *remedios, int totalRemedios, int id);
int compararData(Data data1, Data data2);
void obterDataAtual(Data *data);
void limparBuffer(void);

#endif
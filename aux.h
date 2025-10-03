/**
 * Ficheiro "Header" para declarar funções e constantes auxiliares.
 * @file aux.h
 * @author ist1113981 Gabriel Carvalho
 */
#include "erros.h"
#include "vacinas.h"

#ifndef AUX_H
#define AUX_H
/** Número máximo de argumentos. */
#define MAX_TOKENS 20
/** Tamanho máximo dos argumentos. */
#define MAX_TOKEN_LENGTH 50
/** Input máximo. */
#define maxInput 65535
/** Tamanho temporário para verificar casos. */
#define tempSize 256

void startSistema(int argc, char *argv[], char *lang[], data *data_atual);
int trataComando(char *input, char *lang, data *data_atual, LoteVacina lotes[],
                 int *numLotes, inoculacao **historico, int *numInocs);
int ehBissexto(int ano);
int dataValida(data d);
int dataAntes(data d1, data d2);
int dataDepois(data d1, data d2);
void printDataErro(char lang[]);
int verifica_data(data d, data d_atual, char when[], char lang[]);
void printData(const data *d);
int datasIguais(data d1, data d2);
void ordenaLotes(LoteVacina lotes[], int numLotes);
int separaTokens(char input[], char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH]);
void printLote(LoteVacina v);
char *lerNomeLoop_Aux(char input[], char nome[], int *i, int *len);
char *lerNomeLoop(char input[], char *nome, int *i, int *len, char stop);
char *lerNome(char input[]);
char *lerVac(char input[]);
void ordenaInocs(inoculacao historico[], int numInocs);
void libertaHistorico(inoculacao historico[], int numInocs);
void verificaMemoria(void *ptr, int numInocs, inoculacao historico[],
                     char lang[]);
void printAplic(inoculacao *inoc);

#endif
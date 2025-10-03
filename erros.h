/**
 * Ficheiro "Header" para declarar funções que "detetam" erros.
 * @file erros.h
 * @author ist1113981 Gabriel Carvalho
 */
#ifndef ERROS_H
#define ERROS_H

#include "aux.h"
#include "vacinas.h"

int isHex(char lote[]);
int verificarLimiteLotes(int numLotes, char lang[]);
int verificarDuplicado(LoteVacina lotes[], int numLotes, char lote_batch[],
                       char lang[]);
int verificarBatch(char lote_batch[], char lang[]);
int verificarNome(char nome[], char lang[]);
int verifica_lote(LoteVacina lotes[], int ndoses, char nome[],
                  char lote_batch[], data validade, int *numLotes, data d_atual,
                  char lang[]);
void noStock(char lang[]);
int jaVacinado(inoculacao historico[], int numInocs, char *nome_ut, char *vac,
               data d, char lang[]);
int existeLote(LoteVacina lotes[], int numLotes, char lote[], char lang[]);
int existeNome(inoculacao historico[], int numInocs, char *nome_ut,
               char lang[]);
int verificaMinuscula(char nome[]);

#endif
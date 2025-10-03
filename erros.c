/**
 * Ficheiro .c em que as funções declaradas em "erros.h" serão implementadas.
 * @file erros.c
 * @author ist1113981 Gabriel Carvalho
 */

#include "erros.h"
#include "aux.h"
#include "vacinas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** Função que verifica se um lote contém apenas dígitos Hexadecimais
 * Maiúsculos.
 * @param lote 	O lote a verificar.
 * @return 		1 se é válido, 0 caso contrário.
 */
int isHex(char lote[]) {
  for (size_t i = 0; i < strlen(lote); i++) {
    if (!((lote[i] >= '0' && lote[i] <= '9') ||
          (lote[i] >= 'A' && lote[i] <= 'F'))) {
      return 0;
    }
  }
  return 1;
}

/**
 * Verifica se o limite de lotes do sistema foi atingido e imprime a mensagem de
 * erro, se necessário.
 *
 * @param numLotes  A quantidade de lotes do sistema.
 * @param lang      Idioma para as mensagens de erro ("pt" ou "en").
 * @return          1 se ainda for possível adicionar lotes, 0 se o limite já
 * tiver sido atingido.
 */
int verificarLimiteLotes(int numLotes, char lang[]) {
  if (numLotes >= MAXLOTES) {
    if (strcmp(lang, "en") == 0) {
      printf("too many vaccines\n");
    } else if (strcmp(lang, "pt") == 0) {
      printf("demasiadas vacinas\n");
    }
    return 0;
  }
  return 1;
}

/**
 * Verifica se o lote introduzido pelo utilizador já existe no sistema e imprime
 * a mensagem de erro, se necessário.
 *
 * @param lotes         Lista de lotes presentes no sistema.
 * @param numLotes      A quantidade de lotes do sistema.
 * @param lote_batch    Código do lote a verificar.
 * @param lang          Idioma para as mensagens de erro ("pt" ou "en").
 * @return              1 se o lote ainda não existe (é válido), 0 se já existe.
 */
int verificarDuplicado(LoteVacina lotes[], int numLotes, char lote_batch[],
                       char lang[]) {
  for (int i = 0; i < numLotes; i++) {
    if (strcmp(lotes[i].lote, lote_batch) == 0) {
      if (strcmp(lang, "en") == 0) {
        printf("duplicate batch number\n");
      } else if (strcmp(lang, "pt") == 0) {
        printf("número de lote duplicado\n");
      }
      return 0;
    }
  }
  return 1;
}

/**
 * Verifica se o lote introduzido pelo utilizador é válido e imprime a mensagem
 * de erro, se necessário.
 *
 * Um lote é considerado válido se não exceder o limite
 * de dígitos e for constituído apenas por dígitos hexadecimais em maiúsculas.
 *
 * @param lote_batch    Código do lote a verificar.
 * @param lang          Idioma para as mensagens de erro ("pt" ou "en").
 * @return              1 se for válido, 0 caso contrário.
 */
int verificarBatch(char lote_batch[], char lang[]) {
  if (strlen(lote_batch) > 20 || !isHex(lote_batch)) {
    if (strcmp(lang, "en") == 0)
      printf("invalid batch\n");
    else
      printf("lote inválido\n");
    return 0;
  }
  return 1;
}

/**
 * Verifica se o nome da vacina introduzido pelo utilizador é válido.
 *
 * Um nome é considerado válido se não exceder o limite de caracteres e não
 * contiver caracteres inválidos como '\\n', '\t' ou espaços.
 *
 * Imprime a mensagem de erro, se necessário.
 *
 * @param nome      Nome a verificar.
 * @param lang      Idioma para as mensagens de erro ("pt" ou "en").
 * @return          1 se for válido, 0 caso contrário.
 */
int verificarNome(char nome[], char lang[]) {

  if (strlen(nome) > MaxVacNameSize) {
    if (strcmp(lang, "en") == 0) {
      printf("invalid name\n");
      return 0;
    } else if (strcmp(lang, "pt") == 0) {
      printf("nome inválido\n");
      return 0;
    }
  } else
    for (size_t i = 0; i < strlen(nome); i++) {
      if (nome[i] == '\n' || nome[i] == '\t' || nome[i] == ' ') {
        if (strcmp(lang, "en") == 0) {
          printf("invalid name\n");
          return 0;
        } else if (strcmp(lang, "pt") == 0) {
          printf("nome inválido\n");
          return 0;
        }
      }
    }
  return 1;
}

/**
 * Verifica se um lote é válido.
 *
 * Imprime mensagem de erro, se necessário.
 *
 * @param lotes        Lista de lotes presentes no sistema.
 * @param ndoses       Quantidade de doses da vacina a adicionar.
 * @param nome         Nome da vacina.
 * @param lote_batch   Código do lote da vacina.
 * @param validade     Data de validade do lote.
 * @param numLotes     Número atual de lotes na lista.
 * @param d_atual      Data atual para comparação.
 * @param lang         Idioma para as mensagens de erro ("pt" ou "en").
 * @return             1 se o lote for válido, 0 caso contrário.
 */
int verifica_lote(LoteVacina lotes[], int ndoses, char nome[],
                  char lote_batch[], data validade, int *numLotes, data d_atual,
                  char lang[]) {

  // Verificar se excede a capacidade de registo do sistema.
  if (!verificarLimiteLotes(*numLotes, lang)) {
    return 0;
  }
  if (!verificarDuplicado(lotes, *numLotes, lote_batch, lang)) {
    return 0;
  }
  if (!verificarBatch(lote_batch, lang)) {
    return 0;
  }
  if (!verificarNome(nome, lang)) {
    return 0;
  }
  // Verificar se a data é válida.
  if (datasIguais(validade, d_atual)) {
    return 1;
  }
  if (!(verifica_data(validade, d_atual, "after", lang))) {
    return 0;
  }
  if (ndoses < 0) {
    if (strcmp(lang, "en") == 0)
      printf("invalid quantity\n");
    else
      printf("quantidade inválida\n");
    return 0;
  }
  return 1;
}

/**
 * Verifica se existe stock de um específico lote de vacina e imprime mensagem
 * de erro, se necessário.
 *
 * @param lotes   Lista de lotes presentes no sistema.
 * @param Lote    O lote cujo o stock será verificado.
 * @param d_atual A data atual do sistema.
 * @param lang    Idioma para as mensagens de erro ("pt" ou "en").
 * @return        1 se haver stock, 0 caso contrário.
 */
int verificaStock(LoteVacina lotes[], int Lote, data d_atual, char lang[]) {
  if (lotes[Lote].doses == 0 || dataAntes(lotes[Lote].Validade, d_atual)) {
    if (strcmp(lang, "en") == 0)
      printf("no stock\n");
    else
      printf("esgotado\n");
    return 0;
  }
  return 1;
}
/**
 * Imprime o erro de "sem stock".
 * @param lang      Idioma para as mensagens de erro ("pt" ou "en").
 * @return          Não retorna nenhum valor.
 */
void noStock(char lang[]) {
  if (strcmp(lang, "en") == 0) {
    printf("no stock\n");
  } else {
    printf("esgotado\n");
  }
}

/**
 * Identifica se o utente já foi vacinado no mesmo dia para a mesma vacina.
 *
 * Imprime a mensagem de erro, se necessário.
 *
 * @param historico Histórico das inoculações já ocorridas.
 * @param numInocs  Nº de inoculações registadas no histórico.
 * @param nome_ut   Ponteiro para o nome do utente.
 * @param vac       Ponteiro para a vacina a verficar.
 * @param d         Data do dia.
 * @param lang      Idioma para as mensagens de erro ("pt" ou "en").
 * @return          0 se já foi vacinado, 1 caso contrário.
 */
int jaVacinado(inoculacao historico[], int numInocs, char *nome_ut, char *vac,
               data d, char lang[]) {
  for (int i = 0; i < numInocs; i++) {
    if (strcmp(historico[i].nome_utente, nome_ut) == 0 &&
        strcmp(historico[i].loteVac.nome, vac) == 0 &&
        datasIguais(historico[i].Data_Aplicacao, d)) {
      if (strcmp(lang, "en") == 0) {
        printf("already vaccinated\n");
      } else {
        printf("já vacinado\n");
      }
      return 0;
    }
  }
  return 1;
}

/**
 * Verifica se o lote dado pelo utilizador existe no sistema.
 *
 * Imprime a mensagem de erro, se necessário.
 *
 * @param lotes        Lista de lotes presentes no sistema.
 * @param numLotes     Quantidade de doses da vacina a adicionar.
 * @param lote         O lote dado pelo utilizador
 * @param lang         Idioma para as mensagens de erro ("pt" ou "en").
 * @return             1 caso o lote exista, 0 caso contrário.
 */
int existeLote(LoteVacina lotes[], int numLotes, char lote[], char lang[]) {
  for (int i = 0; i < numLotes; i++) {
    if (strcmp(lote, lotes[i].lote) == 0) {
      return 1;
    }
  }
  if (strcmp(lang, "en") == 0) {
    printf("%s: no such batch\n", lote);
  } else {
    printf("%s: lote inexistente\n", lote);
  }
  return 0;
}

/**
 * Verifica se o lote dado pelo utilizador existe no registo de aplicações.
 *
 * Imprime a mensagem de erro.
 *
 * @param historico     Histórico das inoculações já ocorridas.
 * @param numInocs      Nº de inoculações registadas no histórico.
 * @param nome_ut       Ponteiro para o nome do utente.
 * @param lang          Idioma para as mensagens de erro ("pt" ou "en").
 * @return              1 caso o lote exista, 0 caso contrário.
 */
int existeNome(inoculacao historico[], int numInocs, char *nome_ut,
               char lang[]) {
  for (int i = 0; i < numInocs; i++) {
    if (strcmp(historico[i].nome_utente, nome_ut) == 0) {
      return 1;
    }
  }
  if (strcmp(lang, "en") == 0) {
    printf("%s: no such user\n", nome_ut);
  } else {
    printf("%s: utente inexistente\n", nome_ut);
  }
  return 0;
}

/**
 * Verifica se o nome dado pelo utilizador começa por uma minúscula.
 *
 * @param nome O nome dado pelo utilizador.
 * @return     0 caso comece por uma minúscula, 1 caso contrário.
 */
int verificaMinuscula(char nome[]) {
  char minusculas[26] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i',
                         'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r',
                         's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};
  for (int i = 0; i < 26; i++) {
    if (nome[0] == minusculas[i]) {
      printf("vaccine name cannot begin with a lowercase letter\n");
      return 0;
    }
  }
  return 1;
}
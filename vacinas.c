/**
 * Ficheiro .c onde as funções declaradas em "vacinas.h" vão ser implementadas.
 * @file vacinas.c
 * @author ist1113981 Gabriel Carvalho
 */

#include "vacinas.h"
#include "aux.h"
#include "erros.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Introduz no sistema um novo lote de vacina (comando c).
 *
 * @param lotes     Lista de lotes presentes no sistema.
 * @param numLotes  Ponteiro para o número atual de lotes.
 * @param input     Entrada do utilizador no formato:
 *                  c <lote> <dia>-<mes>-<ano> <nº-doses> <nome-da-vacina>
 * @param d_atual   Data atual do sistema.
 * @param lang      Idioma das mensagens de erro ("pt" ou "en").
 * @return          Não retorna nenhum valor.
 */
void novoLote(LoteVacina lotes[], int *numLotes, char input[], data d_atual,
              char lang[]) {
  data d;
  char lote[tempSize];       // Verificar se a designação do lote
                             // é válida.
  char nome[tempSize] = {0}; // Variável para verificar se o nome é válido.

  LoteVacina novoLote;

  int lidos = sscanf(input, "%*c %256s %hd-%hd-%hd %u %256s", lote, &d.dia,
                     &d.mes, &d.ano, &novoLote.doses, nome);
  if (lidos != 6) { // caso algum dos parâmetros não seja preenchido.
    return;
  }
  novoLote.Validade = d;
  novoLote.aplicacoes = 0;
  if (verifica_lote(lotes, novoLote.doses, nome, lote, d, numLotes, d_atual,
                    lang)) {
    if (!verificaMinuscula(nome)) {
      return;
    }

    strcpy(novoLote.nome,
           nome); // Se o nome for válido, passar o mesmo para novoLote.
    strcpy(novoLote.lote,
           lote); // Se o lote for válido, passar o mesmo para novoLote.
    lotes[*numLotes] = novoLote;
    (*numLotes) += 1;
    printf("%s\n", lote);
  }
}

/**
 * Avança o tempo simulado do sistema, se a nova data for válida e posterior à
 * atual (comando t).
 *
 * @param d_atual   Ponteiro para a data atual do sistema (será modificada).
 * @param input     Data a avançar para, no formato: <dia>-<mes>-<ano>.
 * @param lang      Idioma das mensagens de erro ("pt" ou "en").
 * @return          1 se a data foi atualizada com sucesso, 0 caso contrário.
 */
int forwardTime(data *d_atual, char input[], char lang[]) {
  data d;
  sscanf(input, "%*c %hd-%hd-%hd", &d.dia, &d.mes, &d.ano);

  // Caso a data é exatamente igual à atual.
  if (datasIguais(*d_atual, d)) {
    *d_atual = d;
    return 1;
  }

  if (verifica_data(d, *d_atual, "after", lang)) {
    *d_atual = d;
    return 1;
  }
  return 0;
}

/**
 * Lista os lotes das vacinas criadas (comando l).
 *
 * Formato de saída:
 * <nome-da-vacina> <lote> <dia>-<mes>-<ano> <nº-doses-disponíveis>
 * <nº-aplicações>
 *
 * @param lotes     Lista de lotes presentes no sistema.
 * @param numLotes  Quantidade de lotes presentes no sistema.
 * @param input     Entrada do utilizador no formato:
 *                  l [ <nome-da-vacina> { <nome-da-vacina } ]
 * @param lang      Idioma das mensagens de erro ("pt" ou "en").
 * @return          Não retorna nenhum valor.
 */
void listaLotes(LoteVacina lotes[], int numLotes, char input[], char lang[]) {
  ordenaLotes(lotes, numLotes);
  // Caso seja invocado sem argumentos.
  if (strlen(input) == 1 && input[0] == 'l') {
    for (int i = 0; i < numLotes; i++) {
      printLote(lotes[i]);
      // Imprimir os lotes do sistema ordenados.
    }
  } else {
    char vacinas[MAX_TOKENS][MAX_TOKEN_LENGTH];
    int nVacs = separaTokens(input, vacinas); // O nº de vacinas e os nomes.

    for (int i = 1; i < nVacs; i++) { // Percorrer a lista de nomes de vacinas.
      int existe_lote = 0;
      char *vac = vacinas[i];

      for (int j = 0; j < numLotes; j++) { // Percorrer os lotes registados.
        LoteVacina v = lotes[j];
        if (strcmp(v.nome, vac) == 0) { // O nome corresponde.
          printLote(v);
          existe_lote = 1;
        }
      }
      if (!(existe_lote)) { // Imprimir erro.
        if (strcmp(lang, "en") == 0) {
          printf("%s: no such vaccine\n", vac);
        } else {
          printf("%s: vacina inexistente\n", vac);
        }
      }
    }
  }
}

/**
 * Função auxiliar de aplicaVac para manter o código limpo.
 *
 * Regista uma aplicação de vacina no sistema e atualiza o lote.
 *
 * @param pessoa  Ponteiro para a pessoa a vacinar.
 * @param lote    Ponteiro para o lote a atualizar.
 * @param d       Data em que a vacina foi aplicada.
 * @return        Não retorna nenhum valor.
 */
void registaAplic(inoculacao *pessoa, LoteVacina *lote, data d) {
  pessoa->Data_Aplicacao = d;
  pessoa->loteVac = *lote;
  lote->doses--;      // Reduzir o nº de doses disponíveis.
  lote->aplicacoes++; // Aumentar o nº de aplicações do Lote da vacina.
}
/**
 * Função auxiliar de aplicaVac para manter o código limpo.
 *
 * Regista uma inoculação no histórico do sistema.
 *
 * @param historico Ponteiro para o histórico de inoculações do sistema.
 * @param numInocs  Ponteiro para o número de inoculações já ocorridas.
 * @param pessoa    Pessoa a registar no histórico.
 * @param lang      Idioma para as mensagens de erro ("pt" ou "en").~
 * @return          Não retorna nenhum valor.
 */
void registaInoculacao(inoculacao *historico[], int *numInocs,
                       inoculacao pessoa, char lang[]) {
  inoculacao *tmp = realloc(*historico, (*numInocs + 1) * sizeof(inoculacao));
  verificaMemoria(tmp, *numInocs, *historico, lang);
  *historico = tmp;
  (*historico)[(*numInocs)++] = pessoa;
}

/**
 * Aplica uma dose da vacina a um utente (comando a).
 *
 * @param lotes     Lista de lotes presentes no sistema.
 * @param numLotes  Quantidade de lotes presentes no sistema.
 * @param historico Ponteiro para o histórico das inoculações já ocorridas.
 * @param numInocs  Ponteiro para o Nº de inoculações registadas no histórico.
 * @param input     Entrada do utilizador no formato:
 *                  a <nome-do-utente> <nome-da-vacina>
 * @param d         Data atual.
 * @param lang      Idioma das mensagens de erro ("pt" ou "en").
 * @return          0 caso não seja sucedida a aplicação da vacina, 1 caso
 * contrário.
 */
int aplicaVac(LoteVacina lotes[], int numLotes, inoculacao *historico[],
              int *numInocs, char input[], data d, char lang[]) {
  ordenaLotes(lotes, numLotes);
  inoculacao pessoa = {0};
  pessoa.nome_utente = lerNome(input);
  char *vacina = lerVac(input);

  if (pessoa.nome_utente == NULL || vacina == NULL) {
    free(pessoa.nome_utente);
    return 0;
  }
  strcpy(pessoa.loteVac.nome, vacina);
  if (*numInocs > 0 &&
      !(jaVacinado(*historico, *numInocs, pessoa.nome_utente, vacina, d,
                   lang))) { // Verificar se o utente já foi vacinado.
    free(pessoa.nome_utente);
    return 0;
  }
  for (int i = 0; i < numLotes; i++) {
    // Nº Doses >= 1 e data de validade válida
    if (strcmp(lotes[i].nome, vacina) == 0 && lotes[i].doses > 0 &&
        dataDepois(lotes[i].Validade, d)) {

      registaAplic(&pessoa, &lotes[i], d);
      registaInoculacao(historico, numInocs, pessoa, lang);

      printf("%s\n", lotes[i].lote);
      return 1;
    }
  }
  free(pessoa.nome_utente);
  noStock(lang);
  return 0;
}

/**
 * Retira a disponibilidade de uma vacina (comando r).
 *
 * @param lotes     Lista de lotes presentes no sistema.
 * @param numLotes  Quantidade de lotes presentes no sistema.
 * @param input     Entrada do utilizador no formato:
 *                  r <lote>
 * @param lang      Idioma das mensagens de erro ("pt" ou "en").
 * @return          Não retorna nenhum valor.
 */
void retiraLote(LoteVacina lotes[], int *numLotes, char input[], char lang[]) {
  char lote[MaxLoteSize];
  sscanf(input, "%*c %s", lote);
  if (!(existeLote(lotes, *numLotes, lote, lang))) {
    return;
  }
  for (int i = 0; i < *numLotes; i++) {
    if (strcmp(lote, lotes[i].lote) == 0) {
      lotes[i].doses = 0;
      printf("%d\n", lotes[i].aplicacoes);
      break; // Sair depois de encontrar o lote.
    }
  }
}

/**
 * Função auxiliar de apaga_regX para manter o código limpo.
 *
 * Remove uma inoculação do histórico no índice indicado, libertando a memória
 * do nome do utente e ajustando o array.
 *
 * @param historico   Ponteiro para o histórico das inoculações já ocorridas.
 * @param numInocs    Ponteiro para o Nº de inoculações registadas no histórico.
 * @param index       Ponteiro para o índice da inoculação a remover.
 * @return            Não retorna nenhum valor.
 */
void removeInoculacao(inoculacao *historico[], int *numInocs, int *index) {
  free((*historico)[*index].nome_utente);
  for (int j = *index; j < *numInocs - 1; j++) {
    (*historico)[j] = (*historico)[j + 1];
  }
  (*numInocs)--;
  (*index)--; // Voltar a verificar esta posição
}

/**
 * Função auxiliar de apaga_reg para manter o código limpo.
 *
 * Serve para o caso de apenas ser indicado o nomde do utente.
 *
 * @param historico   Ponteiro para o histórico das inoculações já ocorridas.
 * @param numInocs    Ponteiro para o Nº de inoculações registadas no histórico.
 * @param nome_ut     Ponteiro para o nome do utente.
 * @param lang        Idioma das mensagens de erro ("pt" ou "en").
 * @return            O número de aplicações apagadas.
 */
int apaga_reg_aux1(inoculacao *historico[], int *numInocs, char *nome_ut,
                   char lang[]) {
  int nAplic = 0;
  for (int i = 0; i < *numInocs; i++) {
    inoculacao inoc = (*historico)[i];
    if (strcmp(inoc.nome_utente, nome_ut) == 0) {
      nAplic++;
      removeInoculacao(historico, numInocs, &i);
    }
  }
  if (*numInocs == 0) {
    free(*historico);  // libertar o array que ficou vazio
    *historico = NULL; // prevenir dangling pointer
    return nAplic;
  }
  inoculacao *tmp = realloc(*historico, sizeof(inoculacao) * (*numInocs));
  verificaMemoria(tmp, *numInocs, tmp, lang);
  *historico = tmp;
  return nAplic;
}

/**
 * Função auxiliar de apaga_reg para manter o código limpo.
 *
 * Serve para o caso de o lote for omitido.
 *
 * @param historico   Ponteiro para o histórico das inoculações já ocorridas.
 * @param numInocs    Ponteiro para o Nº de inoculações registadas no histórico.
 * @param d           Data de aplicação.
 * @param nome_ut     Ponteiro para o nome do utente.
 * @param lang        Idioma das mensagens de erro ("pt" ou "en").
 * @return            O número de aplicações apagadas.
 */
int apaga_reg_aux2(inoculacao *historico[], int *numInocs, data d,
                   char *nome_ut, char lang[]) {
  int nAplic = 0;

  for (int i = 0; i < *numInocs; i++) {
    inoculacao inoc = (*historico)[i];
    if (strcmp(inoc.nome_utente, nome_ut) == 0 &&
        datasIguais(d, inoc.Data_Aplicacao)) {
      nAplic++;
      removeInoculacao(historico, numInocs, &i);
    }
  }
  if (*numInocs == 0) {
    free(*historico);  // libertar o array que ficou vazio
    *historico = NULL; // prevenir dangling pointer
    return nAplic;
  }
  inoculacao *tmp = realloc(*historico, sizeof(inoculacao) * (*numInocs));
  verificaMemoria(tmp, *numInocs, tmp, lang);
  *historico = tmp;
  return nAplic;
}

/**
 * Função auxiliar de apaga_reg para manter o código limpo.
 *
 * Serve para o caso de o utilizador colocar todos os parâmetros.
 *
 * @param historico   Ponteiro para o histórico das inoculações já ocorridas.
 * @param numInocs    Ponteiro para o Nº de inoculações registadas no histórico.
 * @param d           Data de aplicação.
 * @param lote        O lote introduzido pelo utilizador.
 * @param nome_ut     Ponteiro para o nome do utente.
 * @param lang        Idioma das mensagens de erro ("pt" ou "en").
 * @return            O número de aplicações apagadas.
 */
int apaga_reg_aux3(inoculacao *historico[], int *numInocs, data d, char lote[],
                   char *nome_ut, char lang[]) {
  int nAplic = 0;
  for (int i = 0; i < *numInocs; i++) {
    inoculacao inoc = (*historico)[i];
    if (strcmp(inoc.nome_utente, nome_ut) == 0 &&
        datasIguais(d, inoc.Data_Aplicacao) &&
        strcmp(inoc.loteVac.lote, lote) == 0) {
      nAplic++;
      removeInoculacao(historico, numInocs, &i);
    }
  }
  if (*numInocs == 0) {
    free(*historico);  // libertar o array que ficou vazio
    *historico = NULL; // prevenir dangling pointer
    return nAplic;
  }
  inoculacao *tmp = realloc(*historico, sizeof(inoculacao) * (*numInocs));
  verificaMemoria(tmp, *numInocs, tmp, lang);
  *historico = tmp;
  return nAplic;
}

/**
 * Função auxiliar de apaga_reg para manter o código limpo.
 *
 * Obtem a data de aplicação e verifica se a data é válida.
 *
 * @param data_str  A data em forma de string (a ler do input).
 * @param d_atual   A data atual.
 * @param d_aplic   Ponteiro para a data de aplicação.
 * @param nome_ut   Ponteiro para o nome do utente.
 * @param lang      Idioma das mensagens de erro ("pt" ou "en").
 * @return          1 se a data for válida, 0 caso contrário.
 */
int obtem_e_verificaData(char data_str[], data d_atual, data *d_aplic,
                         char *nome_ut, char lang[]) {
  sscanf(data_str, "%hd-%hd-%hd", &d_aplic->dia, &d_aplic->mes, &d_aplic->ano);
  if (!datasIguais(*d_aplic, d_atual)) { // Verificar a data.
    if (!(verifica_data(*d_aplic, d_atual, "before", lang))) {
      free(nome_ut);
      return 0;
    }
  }
  return 1;
}

/**
 * Apaga o registo de aplicações de uma vacina (comando d).
 *
 * @param historico   Ponteiro para o histórico das inoculações já ocorridas.
 * @param numInocs    Ponteiro para o Nº de inoculações registadas no histórico.
 * @param input       Entrada do utilizador no formato:
 *                    d <nome-do-utente> [ <data-de-aplicação> [ <lote> ]]
 * @param lang        Idioma das mensagens de erro ("pt" ou "en").
 * @return            Não retorna nenhum valor.
 */
void apaga_reg(inoculacao *historico[], int *numInocs, char input[],
               char lang[], data d_atual, LoteVacina lotes[], int numLotes) {
  char *nome_ut = lerNome(input);
  if (!existeNome(*historico, *numInocs, nome_ut, lang)) { // Verificar o nome.
    free(nome_ut);
    return;
  }
  int nAplic = 0;
  char args[MAX_TOKENS][MAX_TOKEN_LENGTH];
  int nArgs = separaTokens(input, args);
  if (nArgs == 2) { // Se apenas for indicado o nome do utente.
    nAplic = apaga_reg_aux1(historico, numInocs, nome_ut, lang);
  } else if (nArgs >= 3) {
    data d_aplic;
    if (!obtem_e_verificaData(args[2], d_atual, &d_aplic, nome_ut, lang)) {
      return;
    }
    if (nArgs == 3) { // Caso apenas o nome e a data forem indicados
      nAplic = apaga_reg_aux2(historico, numInocs, d_aplic, nome_ut, lang);
    } else if (nArgs == 4 && existeLote(lotes, numLotes, args[3], lang)) {
      nAplic =
          apaga_reg_aux3(historico, numInocs, d_aplic, args[3], nome_ut, lang);
    } else if (nArgs == 4) {
      free(nome_ut);
      return;
    }
  }
  printf("%d\n", nAplic);
  free(nome_ut);
}

/**
 * Lista as aplicações ou as aplicações de um utente. (comando u).
 *
 * Formato de saída:
 * <nome-da-vacina> <lote> <dia>-<mes>-<ano>
 *
 * @param historico   O histórico das inoculações já ocorridas.
 * @param numInocs    O Nº de inoculações registadas no histórico.
 * @param input       Entrada do utilizador no formato:
 *                    u [ <nome-do-utente> ]
 * @param lang        Idioma das mensagens de erro ("pt" ou "en").
 * @return            Não retorna nenhum valor.
 */
void listaAplic(inoculacao historico[], int numInocs, char input[],
                char lang[]) {
  ordenaInocs(historico, numInocs);
  // Caso seja invocado sem argumentos.
  if (strlen(input) == 1 && input[0] == 'u') {
    for (int i = 0; i < numInocs; i++) {
      printAplic(&historico[i]);
    }
    return;
  }
  char *nome_ut = lerNome(input);
  if (!(existeNome(historico, numInocs, nome_ut, lang))) {
    free(nome_ut);
    return;
  } else
    for (int i = 0; i < numInocs; i++) {
      inoculacao aplic = historico[i];
      if (strcmp(aplic.nome_utente, nome_ut) == 0) {
        printAplic(&aplic);
      }
    }
  free(nome_ut);
}

/**
 * Altera a data de validade de um lote do sistema.
 *
 * @param input     O input do utilizador.
 * @param lotes     A lista de lotes do sistema.
 * @param numLotes  O número de lotes no sistema.
 * @param d_atual   A data atual do sistema.
 * @return          Não retorna nenhum valor.
 */
void alteraDataValidade(char input[], LoteVacina lotes[], int numlotes,
                        data d_atual) {
  data novaData;
  LoteVacina lote;
  sscanf(input, "%*c %s %hd-%hd-%hd", lote.lote, &novaData.dia, &novaData.mes,
         &novaData.ano);
  if (!(existeLote(lotes, numlotes, lote.lote, "en"))) {
    return;
  }
  if (!(verifica_data(novaData, d_atual, "after", "en"))) {
    return;
  }
  for (int i = 0; i < numlotes; i++) {
    if (strcmp(lotes[i].lote, lote.lote) == 0) {
      lotes[i].Validade = novaData;
      printf("%d\n", lotes[i].doses);
      return;
    }
  }
}

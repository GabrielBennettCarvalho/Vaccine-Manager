/**
 * Ficheiro .c para implementar funções auxiliares.
 * @file aux.c
 * @author ist1113981 Gabriel Carvalho
 */

#include "aux.h"
#include "erros.h"
#include "vacinas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Função para manter a main() limpa.
 *
 * Define o idioma do sistema (por default "en", muda para "pt" se argv[1] for
 * "pt") e inicializa a data atual como 01-01-2025.
 *
 * @param argc          Número de argumentos passados ao programa. (1 ou 2)
 * @param argv          Array de strings com os argumentos passados.
 * @param lang          Ponteiro para o idioma do sistema.
 * @param data_atual    Ponteiro para a data atual do sistema.
 * @return              Não devolve nenhum valor.
 */
void startSistema(int argc, char *argv[], char *lang[], data *data_atual) {
  *lang = "en"; // Idioma default.
  // Passar o idioma de erros para PT, caso necessário.
  if (argc == 2) {
    if (strcmp(argv[1], "pt") == 0) {
      *lang = "pt";
    }
  }
  *data_atual = (data){1, 1, 2025};
}

/**
 * Função para manter a main() limpa e reduzir a complexidade ciclométrica.
 *
 * Invoca a função necessária para o comando dado pelo utilizador.
 * Possíveis comandos: (q, c, l, a, r, d, u, t, v).
 *
 * @param input       Ponteiro para o input do utilizador.
 * @param lang        Ponteiro para o idioma da mensagem de erro ("pt" ou "en").
 * @param data_atual  Ponteiro para a data atual do sistema.
 * @param lotes       Lista de lotes de vacina.
 * @param numLotes    Ponteiro para a quantidade atual de lotes.
 * @param historico   Ponteiro para o histórico das inoculações já ocorridas.
 * @param numInocs    Ponteiro para o Nº de inoculações registadas no histórico.
 * @return            0 se o comando for q, 1 caso contrário.
 */
int trataComando(char *input, char *lang, data *data_atual, LoteVacina lotes[],
                 int *numLotes, inoculacao **historico, int *numInocs) {

  char comando = input[0];

  if (comando == 'q') {
    libertaHistorico(*historico, *numInocs);
    return 0;
  } else if (comando == 'c') {
    novoLote(lotes, numLotes, input, *data_atual, lang);
  } else if (comando == 't') {
    if (strlen(input) == 1)
      printData(data_atual);
    else if (forwardTime(data_atual, input, lang))
      printData(data_atual);
  } else if (comando == 'l') {
    listaLotes(lotes, *numLotes, input, lang);
  } else if (comando == 'a') {
    aplicaVac(lotes, *numLotes, historico, numInocs, input, *data_atual, lang);
  } else if (comando == 'r') {
    retiraLote(lotes, numLotes, input, lang);
  } else if (comando == 'd') {
    apaga_reg(historico, numInocs, input, lang, *data_atual, lotes, *numLotes);
  } else if (comando == 'u') {
    listaAplic(*historico, *numInocs, input, lang);
  } else if (comando == 'v') {
    alteraDataValidade(input, lotes, *numLotes, *data_atual);
  }

  return 1;
}
/**
 * Verifica se um ano é bissexto.
 *
 * @param ano   Ano a verificar.
 * @return      1 se for bissexto, 0 caso contrário.
 */
int ehBissexto(int ano) {
  return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

/**
 * Verifica se uma data é válida.
 *
 * @param d     Estrutura de data.
 * @return      1 se é válida, 0 caso contrário.
 */
int dataValida(data d) {
  int meses[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (ehBissexto(d.ano)) {
    meses[1] = 29;
  }
  return d.ano > 0 && d.mes > 0 && d.mes <= 12 && d.dia > 0 &&
         d.dia <= meses[d.mes - 1];
}

/**
 * Compara duas datas.
 *
 * @param d1    A primeira data.
 * @param d2    A segunda data.
 * @return      1 se d1 for uma data antes de d2, 0 caso contrário.
 */
int dataAntes(data d1, data d2) {

  if (d1.ano < d2.ano)
    return 1;
  if (d1.ano > d2.ano)
    return 0;

  if (d1.mes < d2.mes)
    return 1;
  if (d1.mes > d2.mes)
    return 0;

  if (d1.dia < d2.dia)
    return 1;

  return 0;
}

/**
 * Compara duas datas.
 *
 * @param d1    A primeira data.
 * @param d2    A segunda data.
 * @return      1 se d1 for depois de d2, 0 caso contrário.
 */
int dataDepois(data d1, data d2) {
  if (d1.ano > d2.ano)
    return 1;
  if (d1.ano == d2.ano && d1.mes > d2.mes)
    return 1;
  if (d1.ano == d2.ano && d1.mes == d2.mes && d1.dia > d2.dia)
    return 1;
  return 0;
}

/**
 * Função auxiliar para manter o código limpo.
 *
 * Imprime a mensagem de erro relativa a uma data inválida,
 * de acordo com a linguagem escolhida.
 *
 * @param lang A linguagem ("en" ou "pt").
 */
void printDataErro(char lang[]) {
  if (strcmp(lang, "en") == 0)
    printf("invalid date\n");
  else
    printf("data inválida\n");
}

/**
 * Verifica se uma data é válida em relação à data atual e imprime os erros caso
 * não o for.
 *
 * Se `when` for "before", a data é válida se for anterior a `d_atual`.
 * Se `when` for "after", a data é válida se for posterior a `d_atual`.
 *
 * @param validade 	A data (de um lote) a ser comparada.
 * @param d_atual 	A data (atual) que serve de comparação.
 * @param when 		Diz à função qual dos casos verificar ("before" ou
 * "after").
 * @param lang      Idioma para as mensagens de erro ("pt" ou "en").
 * @return 			1 se a comparação for válida, 0 caso contrário.
 */
int verifica_data(data validade, data d_atual, char when[], char lang[]) {
  if (!dataValida(validade)) {
    printDataErro(lang);
    return 0;
  }

  if (strcmp(when, "before") == 0 && !dataAntes(validade, d_atual)) {
    printDataErro(lang);
    return 0;
  }

  if (strcmp(when, "after") == 0 && !dataDepois(validade, d_atual)) {
    printDataErro(lang);
    return 0;
  }

  return 1;
}

/**
 * Imprime a data no formato <dia>-<mes>-<ano>.
 *
 * @param d Ponteiro para a estrutura de data a imprimir.
 * @return  Não retorna nenhum valor.
 */
void printData(const data *d) {
  printf("%02hd-%02hd-%02hd\n", d->dia, d->mes, d->ano);
}
/**
 * Verifica se duas datas são iguais.
 *
 * @param d1 Primeira data a comparar.
 * @param d2 Segunda data a comparar.
 * @return   1 se forem iguais, 0 caso contrário.
 */
int datasIguais(data d1, data d2) {
  return d1.dia == d2.dia && d1.mes == d2.mes && d1.ano == d2.ano;
}

/**
 * Ordena os lotes de vacina utilizando o algoritmo Insertion Sort.
 *
 * A ordenação é feita por ordem cronológica (data de validade crescente).
 * Em caso de datas iguais, é usada a ordem alfabética do nome da vacina.
 *
 * @param lotes     Lista de lotes de vacina.
 * @param numLotes  Quantidade atual de lotes.
 * @return          Não retorna nenhum valor.
 */
void ordenaLotes(LoteVacina lotes[], int numLotes) {
  // Ordena os lotes por data de validade (crescente).
  // Em caso de empate, ordena por nome da vacina (ordem alfabética).

  for (int i = 1; i < numLotes; i++) {
    LoteVacina key = lotes[i];
    int j = i - 1;

    // Avança os elementos que têm validade mais recente,
    // ou que, em caso de empate na data, ordena por código do lote (ordem
    // alfabética).
    while (j >= 0 && (dataAntes(key.Validade, lotes[j].Validade) ||
                      (datasIguais(key.Validade, lotes[j].Validade) &&
                       strcmp(key.lote, lotes[j].lote) < 0))) {
      lotes[j + 1] = lotes[j];
      j--;
    }

    // Insere o lote na posição correta.
    lotes[j + 1] = key;
  }
}

/**
 * Separa os parâmetros do comando caso o input contenha múltiplos argumentos.
 *
 * @param input O input do utilizador (linha completa do comando).
 * @param tokens Lista bidimensional para armazenar os parâmetros extraídos.
 * @return O número de parâmetros encontrados no input.
 */
int separaTokens(char input[], char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH]) {

  int count = 0;
  char *token = strtok(input, " "); // O primeiro token (o comando).

  // Iterar enquanto houver tokens e o limite máx. não for ultrapassado.
  while (token != NULL && count < MAX_TOKENS) {
    // Copiar arg. para o array de tokens.
    strncpy(tokens[count], token, MAX_TOKEN_LENGTH - 1);
    tokens[count][MAX_TOKEN_LENGTH - 1] = '\0'; // Garantir que termina.
    count++;
    token = strtok(NULL, " "); // Obter o próximo token.
  }
  return count;
}

/**
 * Imprime um lote de vacina de forma formatada.
 *
 * Formato de saída:
 * <nome-da-vacina> <lote> <dia>-<mes>-<ano> <nº-doses-disponíveis>
 * <nº-aplicações>
 *
 * @param v Lote de vacina a ser impresso.
 * @return  Não retorna nenhum valor.
 */
void printLote(LoteVacina v) {
  data d = v.Validade;
  printf("%s %s %02hd-%02hd-%hd %d %d\n", v.nome, v.lote, d.dia, d.mes, d.ano,
         v.doses, v.aplicacoes);
}

/**
 * Função auxiliar de lerNomeLoop para manter o código limpo.
 *
 * @param input A linha completa do comando introduzido pelo utilizador.
 * @param nome  Ponteiro para o nome a construir (com memória dinâmica).
 * @param i     Ponteiro para o índice atual de leitura do input.
 * @param len   Ponteiro para o tamanho atual do nome.
 * @return      O ponteiro atualizado para o nome (ou NULL em caso de erro).
 */
char *lerNomeLoop_Aux(char input[], char nome[], int *i, int *len) {
  char *tmp = realloc(nome, (*len) + 2); // +1 para novo char, +1 para '\0'
  if (tmp == NULL) {                     // Se a realocação falhar.
    free(nome);
    return NULL;
  }
  nome = tmp;
  nome[(*len)] = input[(*i)]; // Copiar o caractere atual.
  (*len)++; // Avançar na posição do nome onde será colocado o próximo.
  (*i)++;   // Avança no input para o próximo caractere.

  return nome;
}

/**
 * Função auxiliar de lerNome para processar o nome entre delimitadores.
 *
 * @param input A linha completa do comando introduzido pelo utilizador.
 * @param nome  Ponteiro para o nome a construir (com memória dinâmica).
 * @param i     Ponteiro para o índice atual de leitura do input.
 * @param len   Ponteiro para o tamanho atual do nome.
 * @param stop  Caractere delimitador final (ex: '"' ou ' ').
 * @return      O ponteiro atualizado para o nome (ou NULL em caso de erro).
 */
char *lerNomeLoop(char input[], char *nome, int *i, int *len, char stop) {
  while (input[*i] != stop && input[*i] != '\0') {
    nome = lerNomeLoop_Aux(input, nome, i, len);
    if (nome == NULL)
      return NULL;
  }
  return nome;
}

/**
 * Lê o nome do utente do input dado pelo utilizador.
 *
 * Deteta se o nome está entre aspas (ex: "João Miguel") ou se é um único nome
 * (ex: João).
 *
 * * A memória para o nome é alocada dinamicamente, devendo ser libertada após
 * uso.
 *
 * @param input O input do utilizador (linha completa do comando).
 * @return      O ponteiro atualizado para o nome (ou NULL em caso de erro).
 *
 */
char *lerNome(char input[]) {
  char *nome = malloc(1);
  if (nome == NULL)
    return NULL;
  nome[0] = '\0';

  int len = 0, i = 0, existe_aspas = 0;

  while (input[i] != '\0') {
    if (input[i] == '"') {
      existe_aspas = 1;
      break;
    }
    i++;
  }

  i = 0;
  if (existe_aspas) {
    while (input[i] != '"' && input[i] != '\0')
      i++;
    i++; // Avançar das aspas
    nome = lerNomeLoop(input, nome, &i, &len, '"');
  } else {
    while (input[i] != ' ')
      i++;
    i++; // Saltar espaço
    nome = lerNomeLoop(input, nome, &i, &len, ' ');
  }

  if (nome != NULL)
    nome[len] = '\0';

  return nome;
}

/**
 * Lê o nome da vacina do input dado pelo utilizador.
 *
 * @param input O input do utilizador (linha completa do comando).
 * @return      O ponteiro para o nome da vacina (ou NULL em caso de erro).
 */
char *lerVac(char input[]) {
  char *ultima = strrchr(input, ' ');
  if (ultima != NULL) {
    return ultima + 1;
  }
  return NULL;
}

/**
 * Liberta a memória alocada de forma dinâmica.
 *
 * Para utilizar quando o programa termina com o comando q, ou quando a memória
 * se esgota.
 *
 * @param historico Histórico das inoculações já ocorridas.
 * @param numInocs  Nº de inoculações registadas no histórico.
 */
void libertaHistorico(inoculacao historico[], int numInocs) {
  if (historico == NULL) {
    return;
  } // se ainda não foi alocado, não há nada a libertar.
  for (int i = 0; i < numInocs; i++) {
    free(historico[i].nome_utente);
  }
  free(historico);
}

/**
 * Ordena os inoculações utilizando o algoritmo Insertion Sort.
 *
 * A ordenação é feita por ordem cronológica (data de aplicação crescente).
 *
 * @param historico Histórico das inoculações já ocorridas.
 * @param numInocs  Nº de inoculações registadas no histórico.
 * @return          Não retorna nenhum valor.
 */
void ordenaInocs(inoculacao historico[], int numInocs) {
  // Ordena as inoculações por ordem cronológica de aplicação.

  for (int i = 1; i < numInocs; i++) {
    inoculacao key = historico[i];
    int j = i - 1;

    // Avança os elementos que têm validade mais recente,
    while (j >= 0 &&
           (dataAntes(key.Data_Aplicacao, historico[j].Data_Aplicacao))) {
      historico[j + 1] = historico[j];
      j--;
    }

    // Insere o lote na posição correta.
    historico[j + 1] = key;
  }
}

/**
 * Verifica se a alocação de memória falhou (malloc ou realloc).
 *
 * Caso a alocação falhe, imprime a mensagem de erro, liberta a memória
 * previamente alocada no histórico e termina o programa.
 *
 * Imprime a mensagem de erro.
 *
 * @param ptr       Ponteiro resultante de malloc ou realloc.
 * @param numInocs  Nº de inoculações registadas no histórico.
 * @param historico Histórico das inoculações já ocorridas.
 * @param lang      Idioma para as mensagens de erro ("pt" ou "en").
 * @return          Não devolve nenhum valor.
 */
void verificaMemoria(void *ptr, int numInocs, inoculacao historico[],
                     char lang[]) {
  if (ptr == NULL) {
    if (strcmp(lang, "en") == 0) {
      printf("No memory\n");
    } else {
      printf("No memory\n");
    }
    libertaHistorico(historico, numInocs);
    exit(0);
  }
}

/**
 * Imprime uma aplicação de vacina de forma formatada.
 *
 * Formato de saída:
 * <nome-do-utente> <lote> <dia>-<mes>-<ano>
 * @param inoc  Ponteiro para a aplicação a imprimir.
 * @return      Não retorna nenhum valor.
 */
void printAplic(inoculacao *inoc) {
  printf("%s %s ", inoc->nome_utente, inoc->loteVac.lote);
  printData(&inoc->Data_Aplicacao);
}
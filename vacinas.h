/**
 * Ficheiro "Header" para declarar os vários tipos de estruturas e funções
 * relacionadas com as vacinas.
 * @file vacinas.h
 * @author ist1113981 Gabriel Carvalho
 */
#ifndef VACINAS_H
#define VACINAS_H
/** Número máximo de lotes que podem existir no sistema.*/
#define MAXLOTES 1000
/** Tamanho máximo do nome de uma vacina (+1 para '\0'). */
#define MaxVacNameSize 51
/** Tamanho máximo para o nome de um lote (+1 para '\0'). */
#define MaxLoteSize 21

/** Estrutura que define uma Data */
typedef struct {

  short dia;
  short mes;
  short ano;
} data;

/**
 * Estrutura que representa um lote de vacinas.
 *
 * Contém o nome da vacina, o código do lote, a data de validade,
 * o número de doses disponíveis e o número de aplicações realizadas.
 */
typedef struct {
  char nome[MaxVacNameSize]; ///< Nome da vacina (50 bytes + 1 para '\0').
  char lote[MaxLoteSize];    ///< Lote.
  data Validade;             ///< Data de validade do lote.
  int doses;                 ///< Número de doses disponíveis no lote.
  int aplicacoes;            ///< Nº de doses já aplicadas.
} LoteVacina;

/**
 * Estrutura que representa a aplicação (inoculação) de uma vacina a um utente.
 *
 * Contém o nome do utente, o lote da vacina utilizada e a data de aplicação.
 */
typedef struct {
  char *nome_utente;   ///< Nome do utente.
  LoteVacina loteVac;  ///< Lote da Vacina.
  data Data_Aplicacao; ///<  Data de Aplicação.

} inoculacao;

void novoLote(LoteVacina lotes[], int *numLotes, char input[], data d_atual,
              char lang[]);
int forwardTime(data *d_atual, char input[], char lang[]);
void listaLotes(LoteVacina lotes[], int numLotes, char input[], char lang[]);
void registaAplic(inoculacao *pessoa, LoteVacina *lote, data d);
void registaInoculacao(inoculacao *historico[], int *numInocs,
                       inoculacao pessoa, char lang[]);
int aplicaVac(LoteVacina lotes[], int numLotes, inoculacao *historico[],
              int *numInocs, char input[], data d, char lang[]);
void retiraLote(LoteVacina lotes[], int *numLotes, char input[], char lang[]);
void removeInoculacao(inoculacao *historico[], int *numInocs, int *index);
int apaga_reg_aux1(inoculacao *historico[], int *numInocs, char *nome_ut,
                   char lang[]);
int apaga_reg_aux2(inoculacao *historico[], int *numInocs, data d,
                   char *nome_ut, char lang[]);
int apaga_reg_aux3(inoculacao *historico[], int *numInocs, data d, char lote[],
                   char *nome_ut, char lang[]);
int obtem_e_verificaData(char data_str[], data d_atual, data *d_aplic,
                         char *nome_ut, char lang[]);
void apaga_reg(inoculacao *historico[], int *numInocs, char input[],
               char lang[], data d_atual, LoteVacina lotes[], int numLotes);
void listaAplic(inoculacao historico[], int numInocs, char input[],
                char lang[]);
void alteraDataValidade(char input[], LoteVacina lotes[], int numlotes,
                        data d_atual);
#endif

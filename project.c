/* iaed25 - ist1113981 - project */
#include "aux.h"
#include "vacinas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 *
 * Função principal que inicializa o programa e trata dos comandos dados pelo
 * utilizador.
 *
 * Possíveis comandos: (q, c, l, a, r, d, u, t, v).
 *
 * @param argc    Número de argumentos passados ao programa. (1 ou 2)
 * @param argv    Array de strings com os argumentos passados.
 * @return        Retorna sempre 0.
 */
int main(int argc, char *argv[]) {
  LoteVacina lotes[MAXLOTES];
  inoculacao *historico = NULL;
  int numInocs = 0;
  int numLotes = 0;
  char input[maxInput];
  char *lang;
  data data_atual;

  startSistema(argc, argv, &lang, &data_atual);

  while (1) {
    if (fgets(input, maxInput, stdin) == NULL) {
      return 1;
    }

    // Remover newline se existir.
    input[strcspn(input, "\n")] = 0;
    if (!trataComando(input, lang, &data_atual, lotes, &numLotes, &historico,
                      &numInocs)) {
      break;
    }
  }
  return 0;
}
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

char c;
int i, j;
void help()
{
  printf("action help :\n\n");
  printf("-press 'w <i> <j>' to put a zero/white at squre (i,j)\n");
  printf("-press 'b <i> <j>' to put a one/black  at squre (i,j)\n");
  printf("-press 'e <i> <j>' to empty squre (i,j)\n");
  printf("-press 'r' to restart\n");
  printf("-press 'q' to quit\n");
  printf("-press 'z' to undo the move\n");
  printf("-press 'z' to redo the move\n");
}
void printError(cgame g)
{
  for (i = 0; i < game_nb_rows(g); i++) {
    for (j = 0; j < game_nb_cols(g); j++) {
      if (game_has_error(g, i, j) != 0) printf("Error at square (%d,%d)\n", i, j);
    }
  }
}
int main(int argc, char* argv[])
{
  game g;
  if (argc > 1) {
    g = game_load(argv[1]);
  } else {
    g = game_default();
  }
  assert(g);
  while (!game_is_over(g)) {
    game_print(g);
    printError(g);
    printf("> ? [h for help]\n");
    int s = scanf(" %c", &c);
    if (s == 0) {
      exit(EXIT_FAILURE);
    }
    if (c == 'h')
      help();
    else if (c == 'r') {
      game_restart(g);
      printf("> action: restart\n");
    } else if (c == 'z') {
      game_undo(g);
      printf("> action: undo\n");
    } else if (c == 'y') {
      game_redo(g);
      printf("> action: redo\n");
    } else if (c == 'q') {
      printf("> action: quit\n");
      printf("What a shame, you gave up :-(\n");
      exit(EXIT_SUCCESS);
    } else if (c == 's') {
      char filename[100];
      int s1 = scanf("%s", filename);
      if (s1 == 0) {
        exit(EXIT_FAILURE);
      }
      game_save(g, filename);
      printf("> action: save game in file '%s'\n", filename);
    } else if (c == 'w' || c == 'b' || c == 'e') {
      int s2 = scanf("%d %d", &i, &j);
      if (s2 == 0) {
        exit(EXIT_FAILURE);
      }
      if (game_check_move(g, i, j, (S_ONE || S_ZERO || S_EMPTY)) == true) {
        if (c == 'w')
          game_play_move(g, i, j, S_ZERO);
        else if (c == 'b')
          game_play_move(g, i, j, S_ONE);
        else if (c == 'e')
          game_play_move(g, i, j, S_EMPTY);
        printf("> action: play move '%c' into square (%d,%d)\n", c, i, j);
      }
    } else {
      printf("> invalid argument !\n");
    }
  }
  game_print(g);
  printf("Congratulation !\n");
  game_delete(g);
  return EXIT_SUCCESS;
}

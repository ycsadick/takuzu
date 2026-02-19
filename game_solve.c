#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

void usage(int argc, char* argv[])
{
  fprintf(stderr, "Usage: %s <option> <input> [<output>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

int main(int argc, char* argv[])
{
  if (argc < 3 || argc > 4) {
    usage(argc, argv);
  }

  game g = game_load(argv[2]);
  if (g == NULL) {
    fprintf(stderr, "Error while loading the game.\n");
    return EXIT_FAILURE;
  }

  bool solved;
  uint nb_solutions;

  if (strcmp(argv[1], "-s") == 0) {
    solved = game_solve(g);
    if (solved) {
      if (argc == 4) {
        game_save(g, argv[3]);
        printf("A solution was found, it was saved in the file %s.\n", argv[3]);

      } else {
        printf("There is no solution to this game.\n");
        return EXIT_FAILURE;
      }
    }
  } else if (strcmp(argv[1], "-c") == 0) {
    nb_solutions = game_nb_solutions(g);
    if (argc == 4) {
      FILE* file = fopen(argv[3], "a");
      if (file == NULL) {
        fprintf(stderr, "Error while opening the output file.\n");
        return EXIT_FAILURE;
      }
      fprintf(file, "%u\n", nb_solutions);
      fclose(file);
      printf("The number of solutions of your game was saved at the end of the file %s.\n", argv[3]);
    } else {
      printf("Number of solutions: %u\n", nb_solutions);
    }
  } else {
    usage(argc, argv);
  }

  game_delete(g);

  return EXIT_SUCCESS;
}

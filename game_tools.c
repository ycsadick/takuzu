#include "game_tools.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_ext.h"
#include "game_struct.h"
#define N 12413918

game game_load(char* filename)
{
  FILE* file = fopen(filename, "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening file '%s'\n", filename);
    exit(EXIT_FAILURE);
  }
  uint nb_rows, nb_cols, w, u;
  int s = fscanf(file, "%u %u %d %d\n", &nb_rows, &nb_cols, &w, &u);
  if (s == 0) {
    exit(EXIT_FAILURE);
  }

  game g = game_new_empty_ext(nb_rows, nb_cols, w, u);
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      char c;
      int s = fscanf(file, "%c", &c);
      if (s == 0) {
        exit(EXIT_FAILURE);
      }
      switch (c) {
        case 'e':
          game_set_square(g, i, j, S_EMPTY);
          break;
        case 'w':
          game_set_square(g, i, j, S_ZERO);
          break;
        case 'b':
          game_set_square(g, i, j, S_ONE);
          break;
        case 'W':
          game_set_square(g, i, j, S_IMMUTABLE_ZERO);
          break;
        case 'B':
          game_set_square(g, i, j, S_IMMUTABLE_ONE);
          break;
        default:
          fprintf(stderr, "Invalid character '%c' at position (%d, %d)\n", c, i, j);
          exit(EXIT_FAILURE);
      }
    }
    int s1 = fscanf(file, "\n");
    if (s1 != 0) {
      exit(EXIT_FAILURE);
    } else
      continue;
  }

  fclose(file);
  return g;
}

void game_save(cgame g, char* filename)
{
  assert(g);
  FILE* file = fopen(filename, "w");
  if (file == NULL) {
    fprintf(stderr, "Error opening file '%s'\n", filename);
    exit(EXIT_FAILURE);
  }

  fprintf(file, "%u %u %d %d\n", game_nb_rows(g), game_nb_cols(g), game_is_wrapping(g), game_is_unique(g));
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      square ss = game_get_square(g, i, j);
      switch (ss) {
        case S_EMPTY:
          fprintf(file, "%s", "e");
          break;
        case S_ZERO:
          fprintf(file, "%s", "w");
          break;
        case S_ONE:
          fprintf(file, "%s", "b");
          break;
        case S_IMMUTABLE_ZERO:
          fprintf(file, "%s", "W");
          break;
        case S_IMMUTABLE_ONE:
          fprintf(file, "%s", "B");
          break;
        default:
          fprintf(stderr, "Invalid square value at position (%d, %d)\n", i, j);
          exit(EXIT_FAILURE);
      }
    }
    fprintf(file, "\n");
  }

  fclose(file);
}

bool game_solve_rec(game g, int row, int col)
{
  if (game_is_over(g)) {
    return true;
  }

  while (game_get_square(g, row, col) != S_EMPTY) {
    col++;
    if (col >= game_nb_cols(g)) {
      col = 0;
      row++;
      if (row >= game_nb_rows(g)) {
        // pas de case vide, solution impossible
        return false;
      }
    }
  }

  game_set_square(g, row, col, S_ZERO);
  if (!game_has_error(g, row, col) && game_solve_rec(g, row, col)) {
    return true;
  }

  game_set_square(g, row, col, S_ONE);
  if (!game_has_error(g, row, col) && game_solve_rec(g, row, col)) {
    return true;
  }

  // aucun chiffre ne fonctionne, on annule le coup et on continue la recherche
  game_set_square(g, row, col, S_EMPTY);
  return false;
}

bool game_solve(game g)
{
  // on essaie de résoudre le jeu récursivement en partant de la première case
  return game_solve_rec(g, 0, 0);
}

uint game_nb_solutions(cgame g)
{
  if (game_is_over(g)) {
    return 1;
  }

  uint nb_solutions = 0;
  uint row = 0, col = 0;
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_get_square(g, i, j) == S_EMPTY) {
        row = i;
        col = j;
      }
    }
  }
  game g_copy = game_copy(g);
  game_set_square(g_copy, row, col, S_ZERO);
  if (!game_has_error(g_copy, row, col)) {
    nb_solutions += game_nb_solutions(g_copy);
  }
  game_delete(g_copy);
  g_copy = game_copy(g);
  game_set_square(g_copy, row, col, S_ONE);
  if (!game_has_error(g_copy, row, col)) {
    nb_solutions += game_nb_solutions(g_copy);
  }
  game_delete(g_copy);
  return nb_solutions;
}
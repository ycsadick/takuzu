#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#define CODE_ERREUR -2

/****************************** test game solve ************************************************/
bool test_game_solve()
{
  game g = game_new_empty_ext(4, 4, false, false);
  if (game_solve(g)) {
    if (!game_is_over(g)) return false;
  }
  // char* file_content = "4 4 0 0\nwWWW\nwWWW\nwWWW\nwWWW\n";
  char* file_content = "4 4 0 0\nBWWW\nWBee\nBBee\nWWee\n";
  FILE* file = fopen("test_file.txt", "w");
  fwrite(file_content, sizeof(char), strlen(file_content), file);
  fclose(file);
  game h = game_load("test_file.txt");
  game_print(h);

  if (!game_solve(h)) {
    if (!game_is_over(h)) {
      game_delete(g);
      game_delete(h);
      remove("test_file.txt");
      return true;
    }
  }
  game_delete(g);
  game_delete(h);
  remove("test_file.txt");

  return false;
}

/****************************** test game nb solutions ************************************************/
bool test_game_nb_solutions()
{
  game g = game_new_empty_ext(4, 4, false, false);
  if (game_nb_solutions(g) != 90) {
    return false;
  }
  char* file_content = "4 4 0 0\nBWWW\nWBee\nBBee\nWWee\n";

  // char* file_content = "4 4 0 0\nwWWW\nwWWW\nwWWW\nwWWW\n";
  FILE* file = fopen("test_file.txt", "w");
  fwrite(file_content, sizeof(char), strlen(file_content), file);
  fclose(file);

  game h = game_load("test_file.txt");
  if (game_nb_solutions(h) != 0) {
    return false;
  }
  game_delete(h);
  remove("test_file.txt");
  game_delete(g);
  return true;
}

/****************************** test game load ************************************************/

bool test_game_load()
{
  char* file_content = "6 6 1 1\nWeeeee\nbewwww\nBewwww\nwewwww\neewwww\neeeeee\n";
  FILE* file = fopen("test_file.txt", "w");
  fwrite(file_content, sizeof(char), strlen(file_content), file);
  fclose(file);

  game g = game_load("test_file.txt");
  game_print(g);

  if (game_nb_rows(g) != 6) return false;
  if (game_nb_cols(g) != 6) return false;
  if (game_is_wrapping(g) != true) return false;
  if (game_is_unique(g) != true) return false;
  if (game_get_square(g, 0, 0) != S_IMMUTABLE_ZERO) return false;
  if (game_get_square(g, 1, 0) != S_ONE) return false;
  if (game_get_square(g, 2, 0) != S_IMMUTABLE_ONE) return false;
  if (game_get_square(g, 3, 0) != S_ZERO) return false;
  if (game_get_square(g, 4, 0) != S_EMPTY) return false;

  for (int i = 1; i < 5; i++) {
    for (int j = 2; j < 5; j++) {
      if (game_get_square(g, i, j) != S_ZERO) return false;
    }
  }

  game_delete(g);
  remove("test_file.txt");

  return true;
}
/****************************** test game save ************************************************/

bool test_game_save()
{
  game g = game_new_empty_ext(6, 6, false, false);
  game_set_square(g, 0, 0, S_ZERO);
  game_set_square(g, 0, 1, S_ONE);
  game_set_square(g, 1, 0, S_ONE);
  game_set_square(g, 1, 1, S_ZERO);
  game_set_square(g, 2, 2, S_EMPTY);
  game_set_square(g, 3, 3, S_IMMUTABLE_ZERO);

  char* filename = "test_save.txt";
  game_save(g, filename);

  game g2 = game_load(filename);
  assert(game_nb_rows(g2) == game_nb_rows(g));
  assert(game_nb_cols(g2) == game_nb_cols(g));
  assert(game_is_wrapping(g2) == game_is_wrapping(g));
  assert(game_is_unique(g2) == game_is_unique(g));

  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      assert(game_get_square(g, i, j) == game_get_square(g2, i, j));
    }
  }
  remove(filename);
  game_delete(g);
  game_delete(g2);
  return true;
}
// crée un jeu par défaut et teste s'il y a une case non vide
/****************************** test game is empty ext ************************************************/
bool test_game_is_empty_ext()
{
  game g = game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, false, false);
  assert(g);
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_is_empty(g, i, j) != true) return false;
    }
  }
  if (!game_is_empty(g, game_nb_rows(g) - 1, game_nb_cols(g) - 1)) return false;
  game_delete(g);
  return true;
}

// vérifie que le nombre de colonnes ne soit pas différentes que celle entré par défaut
/****************************** test game nb rows ************************************************/
bool test_game_nb_rows()
{
  game g = game_new_empty_ext(4, 8, false, false);
  assert(g);
  if (game_nb_rows(g) != 4 || game_nb_rows(g) == 8) {
    return false;
  }
  game_delete(g);
  return true;
}

// vérifie que le nombre de lignes ne soit pas différentes que celle entré par défaut
/****************************** test game nb cols ************************************************/
bool test_game_nb_cols()
{
  game g = game_new_empty_ext(4, 8, false, false);
  assert(g);
  if (game_nb_cols(g) != 8 || game_nb_cols(g) == 4) {
    return false;
  }
  game_delete(g);
  return true;
}

// vérifie que l'option de debordement ne soit pas différentes que celle entré par défaut
/****************************** test game is wrapping ************************************************/
bool test_game_is_wrapping()
{
  game g = game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, false, false);
  assert(g);
  if (game_is_wrapping(g)) {
    return false;
  }
  game_delete(g);
  return true;
}

// vérifie que l'option unique ne soit pas différentes que celle entré par défaut
/****************************** test game is unique ************************************************/
bool test_game_is_unique()
{
  game g = game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, false, false);
  assert(g);
  if (game_is_unique(g)) {
    return false;
  }
  game_delete(g);
  return true;
}

// vérifie si la fonction game_undo() annule bien le coup joué
/****************************** test game undo ************************************************/
bool test_game_undo()
{
  game g = game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, false, false);
  assert(g);
  game_print(g);
  game_play_move(g, 0, 0, S_ONE);
  game_play_move(g, 1, 1, S_ZERO);
  game_undo(g);
  game_undo(g);
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (!game_is_empty(g, i, j)) return false;
    }
  }
  game_print(g);
  game_delete(g);
  return true;
}

// vérifie si la fonction game_redo() rejoue bien le coup annulé
/****************************** test game redo ************************************************/
bool test_game_redo()
{
  game g = game_new_empty_ext(4, 4, false, false);
  game_play_move(g, 0, 0, S_ZERO);
  game_undo(g);
  square s1 = game_get_square(g, 0, 0);
  game_redo(g);
  square s2 = game_get_square(g, 0, 0);
  game_undo(g);
  game_print(g);
  printf("%d\n", s1);
  printf("%d\n", s2);
  if (s1 != game_get_square(g, 0, 0)) return false;
  if (s1 == s2) return false;
  game_delete(g);
  return true;
}

// vérifie si la fonction game_new_ext() initilise bien les options passées en paramètres
/****************************** test game new ext ************************************************/
bool test_game_new_ext()
{
  square tab_wrap[8 * 4] = {S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE, S_ZERO,
                            S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE, S_ZERO,
                            S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO};

  game h = game_new_ext(4, 8, tab_wrap, true, false);
  assert(h);
  for (uint i = 0; i < game_nb_rows(h); i++) {
    for (uint j = 0; j < game_nb_cols(h); j++) {
      if (game_is_empty(h, i, j) == true) {
        game_delete(h);
        return false;
      }
      if ((game_get_number(h, i, j) == 0 || game_get_number(h, i, j) == 1) && game_is_empty(h, i, j) == true)
        return false;
    }
  }
  if (game_nb_rows(h) != 4 || game_nb_rows(h) == 8) return false;
  if (game_nb_cols(h) != 8 || game_nb_cols(h) == 4) return false;
  game_delete(h);
  return true;
}

/****************************** test dummy ************************************************/
bool test_dummy() { return true; }

/****************************** test game delete ************************************************/

bool test_game_delete(void)
{
  game g = game_default();
  assert(g);
  game_delete(g);
  return true;
}
/****************************** test game print ************************************************/

bool test_game_print(void)
{
  game g = game_default();
  assert(g);
  game_print(g);
  game_delete(g);
  return true;
}

// vérifie si un jeu est bien gagné ou pas
/****************************** test game default solution ************************************************/

bool test_game_default_solution()
{
  game g = game_default_solution();
  assert(g);
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_has_error(g, i, j) == 0 && game_is_empty(g, i, j) == true) return false;
    }
  }
  game_delete(g);
  return true;
}

// vérifie si deux jeux sont bien égaux
/****************************** test game equal ************************************************/

bool test_game_equal()
{
  game g = game_default();
  game h = game_default();
  assert(g);
  assert(h);
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_equal(g, h) && (game_get_square(g, i, j) != game_get_square(h, i, j))) return false;
    }
  }

  game k = game_default();
  game l = game_default();
  game m = game_default();
  assert(k);
  assert(l);
  assert(m);
  game_set_square(k, 0, 0, S_IMMUTABLE_ONE);
  game_set_square(l, 0, 1, S_ONE);
  game_set_square(m, 0, 2, S_ZERO);

  if (game_equal(g, k))
    return false;
  else if (game_equal(g, l))
    return false;
  else if (game_equal(g, m))
    return false;
  game_delete(g);
  game_delete(h);
  game_delete(k);
  game_delete(l);
  game_delete(m);
  return true;
}

// vérifie si le jeu créé par défaut a toutes ses cases et qu'il ne contient pas d'erreur
/****************************** test game default ************************************************/
bool test_game_default()
{
  game g = game_default();
  assert(g);
  if (game_get_square(g, 0, 1) != S_IMMUTABLE_ONE) return false;
  if (game_get_square(g, 0, 2) != S_IMMUTABLE_ZERO) return false;
  if (game_get_square(g, 2, 1) != S_IMMUTABLE_ZERO) return false;
  if (game_get_square(g, 2, 4) != S_IMMUTABLE_ZERO) return false;
  if (game_get_square(g, 3, 1) != S_IMMUTABLE_ZERO) return false;
  if (game_get_square(g, 3, 2) != S_IMMUTABLE_ONE) return false;
  if (game_get_square(g, 4, 2) != S_IMMUTABLE_ONE) return false;
  if (game_get_square(g, 4, 5) != S_IMMUTABLE_ZERO) return false;
  if (game_get_square(g, 5, 5) != S_IMMUTABLE_ZERO) return false;

  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_has_error(g, i, j) != 0) return false;
    }
  }
  game_delete(g);
  return true;
}

// vérifie si une case donnée est vide
/****************************** test game is empty ************************************************/
bool test_game_is_empty()
{
  game g = game_default();
  assert(g);
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_get_number(g, i, j) == -1 && game_is_empty(g, i, j) == false) return false;
      if ((game_get_number(g, i, j) == 0 || game_get_number(g, i, j) == 1) && game_is_empty(g, i, j) == true)
        return false;
    }
  }
  game_delete(g);
  return true;
}

// vérifie si toutes sont vides
/****************************** test game new empty ************************************************/

bool test_game_new_empty()
{
  game g = game_new_empty();
  assert(g);
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (!game_is_empty(g, i, j)) return false;
    }
  }
  game_delete(g);
  return true;
}

// vérifie si une casé (i,j) est noire, blanche ou vide
/****************************** test game get number ************************************************/
bool test_game_get_number()
{
  game g = game_default();
  assert(g);
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_get_square(g, i, j) == S_EMPTY && game_get_number(g, i, j) != -1) return false;
      if (game_get_square(g, i, j) == (S_ZERO || S_IMMUTABLE_ZERO) && game_get_number(g, i, j) != 0) return false;
      if (game_get_square(g, i, j) == (S_ONE || S_IMMUTABLE_ONE) && game_get_number(g, i, j) != 1) return false;
    }
  }
  game_delete(g);
  return true;
}

// vérifie si un mouvement est légal ou pas
/****************************** test game check move ************************************************/
bool test_game_check_move()
{
  game g = game_new_empty_ext(4, 4, false, false);

  if (game_check_move(g, 2, 2, S_ZERO) != true) return false;

  if (game_check_move(g, 4, 4, S_ONE) != false) return false;

  if (game_check_move(g, 2, 2, S_IMMUTABLE_ZERO) != false) return false;

  game_set_square(g, 2, 2, S_IMMUTABLE_ONE);
  if (game_check_move(g, 2, 2, S_ONE) != false) return false;

  game_delete(g);
  return true;
}

// vérifie si le jeu est bien redémarré
/****************************** test game restart ************************************************/
bool test_game_restart()
{
  game g = game_new_empty_ext(4, 4, false, false);
  game_play_move(g, 0, 0, S_ONE);
  game_play_move(g, 1, 1, S_ZERO);
  game_set_square(g, 2, 2, S_IMMUTABLE_ONE);
  game_set_square(g, 3, 3, S_IMMUTABLE_ZERO);

  game_restart(g);
  game_undo(g);
  game_redo(g);
  if (game_get_square(g, 1, 1) == S_ZERO) return false;
  game_delete(g);
  return true;
}

// vérifie s'il est possible de récuperer le square dans une case (i,j) à une distance dis et à la direction dir
/****************************** test game get next square ************************************************/
bool test_game_get_next_square()
{
  game g = game_new_empty_ext(6, 6, false, false);
  assert(g);
  if (game_get_next_square(g, 0, 2, UP, 1) != -1) return false;
  if (game_get_next_square(g, 1, 2, UP, 1) != S_EMPTY) return false;
  if (game_get_next_square(g, 0, 5, RIGHT, 1) != -1) return false;
  if (game_get_next_square(g, 0, 1, RIGHT, 2) != S_EMPTY) return false;
  if (game_get_next_square(g, 4, 2, DOWN, 2) != -1) return false;
  if (game_get_next_square(g, 1, 3, DOWN, 2) != S_EMPTY) return false;
  if (game_get_next_square(g, 0, 0, LEFT, 1) != -1) return false;
  if (game_get_next_square(g, 0, 5, LEFT, 2) != S_EMPTY) return false;

  game g2 = game_new_empty_ext(4, 8, true, true);
  for (int i = 0; i < game_nb_rows(g2); i++) {
    for (int j = 0; j < game_nb_cols(g2); j++) {
      if (game_get_next_square(g2, i, j, i, 1) != S_EMPTY) return false;
      if (game_get_next_square(g2, i, j, i, 2) != S_EMPTY) return false;
    }
  }
  if (game_get_next_square(g2, 2, 1, DOWN, 2) != S_EMPTY) return false;
  if (game_get_next_square(g2, 1, 1, UP, 2) != S_EMPTY) return false;
  if (game_get_next_square(g2, 3, 1, UP, 2) != S_EMPTY) return false;

  game_delete(g);
  game_delete(g2);

  return true;
}

// vérifie s'il est possible de récuperer le carré (noir, blanc ou vide) dans une case (i,j) à une distance dis et à la
// direction dir
/****************************** test game get next number ************************************************/
int test_game_get_next_number()
{
  game g = game_new_empty_ext(4, 4, true, true);
  assert(g);
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      if (game_get_next_number(g, i, j, i, 1) != -1) return false;
      if (game_get_next_number(g, i, j, i, 2) != -1) return false;
    }
  }
  if (game_get_next_number(g, 2, 1, DOWN, 2) != -1) return false;
  if (game_get_next_number(g, 1, 1, UP, 2) != -1) return false;
  if (game_get_next_number(g, 3, 1, UP, 2) != -1) return false;

  game_delete(g);
  game h = game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, false, true);
  assert(h);
  if ((game_get_next_number(h, 1, 0, DOWN, 1) != -1) || (game_get_next_number(h, 0, 3, RIGHT, 1) != -1) ||
      (game_get_next_number(h, 2, 4, UP, 1) != -1) || (game_get_next_number(h, 3, 5, LEFT, 2) != -1)) {
    return false;
  }
  game_delete(h);
  return true;
}

// copy un jeu et vérifie s'ils sont bien identiques
/****************************** test game copy ************************************************/
bool test_game_copy(void)
{
  game g = game_default();
  game h = game_copy(g);
  assert(g);
  assert(h);
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      if (game_get_number(g, i, j) != game_get_number(h, i, j)) return false;
    }
  }
  game_restart(g);
  game_restart(h);
  game_play_move(g, 1, 1, S_ONE);
  if (game_get_square(g, 1, 1) == game_get_square(h, 1, 1)) return false;
  game_delete(g);
  game_delete(h);

  square tab_wrap[4 * 8] = {S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE, S_ZERO,
                            S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE, S_ZERO,
                            S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO};

  game k = game_new_ext(4, 8, tab_wrap, true, false);
  game l = game_copy(k);
  if (game_is_wrapping(k) && !game_is_wrapping(l)) return false;
  if (game_is_unique(k) && !game_is_unique(l)) return false;
  game_delete(k);
  game_delete(l);
  return true;
}

// vérifie si le jeu a une erreur
/****************************** test game has error ************************************************/
bool test_game_has_error()
{
  game g = game_default();
  game_play_move(g, 1, 1, S_ZERO);
  if (!game_has_error(g, 1, 1)) return false;
  if (!game_has_error(g, 2, 1)) return false;
  game_play_move(g, 5, 4, S_ZERO);
  game_play_move(g, 5, 3, S_ZERO);
  game_play_move(g, 5, 2, S_ZERO);
  if (!game_has_error(g, 5, 2)) return false;
  if (!game_has_error(g, 5, 5)) return false;

  game_play_move(g, 0, 0, S_ZERO);
  game_play_move(g, 1, 0, S_ZERO);
  game_play_move(g, 2, 0, S_ZERO);
  game_print(g);
  if (!game_has_error(g, 1, 0)) return false;
  if (!game_has_error(g, 2, 0)) return false;

  game g1 = game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, true, true);
  assert(g1);
  for (int i = 0; i < game_nb_rows(g1); i++) {
    for (int j = 0; j < game_nb_cols(g1); j++) {
      game_play_move(g1, i, j, S_ZERO);
    }
  }
  game_print(g1);
  if (!game_has_error(g1, 3, 3)) return false;

  square tab_unique[2 * 4] = {S_ZERO, S_ONE, S_ZERO, S_ONE, S_ONE, S_ZERO, S_ONE, S_ZERO};

  game k = game_new_ext(2, 4, tab_unique, false, true);
  assert(k);
  game_print(k);
  if (!game_is_unique(k)) return false;
  if (game_has_error(k, 0, 1) == 0) return false;
  game_delete(g);
  game_delete(g1);
  game_delete(k);
  return true;
}

// vérifie si le jeu est gagné
/****************************** test game is over ************************************************/
bool test_game_is_over(void)
{
  game g = game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, false, false);
  assert(g);
  if (game_is_over(g)) return false;
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g) / 2; j++) {
      if (i < game_nb_cols(g) / 2)
        game_set_square(g, i, j, S_ONE);
      else
        game_set_square(g, i, j, S_ZERO);
    }
  }
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = game_nb_cols(g) / 2; j < game_nb_rows(g); j++) {
      if (i > game_nb_cols(g) / 2 - 1)
        game_set_square(g, i, j, S_ONE);
      else
        game_set_square(g, i, j, S_ZERO);
    }
  }
  game_print(g);
  if (!game_has_error(g, 3, 3)) return false;

  if (game_is_over(g)) {
    return false;
  }
  game_delete(g);
  game g1 = game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, true, true);
  assert(g1);
  for (int i = 0; i < game_nb_rows(g1); i++) {
    for (int j = 0; j < game_nb_cols(g1); j++) {
      game_play_move(g1, i, j, S_ZERO);
    }
  }
  if (game_is_over(g1)) return false;
  game solution = game_default_solution();
  if (!game_is_over(solution)) return false;
  game_play_move(solution, 5, 4, S_ZERO);
  if (game_is_over(solution)) return false;

  square tab_unique[2 * 4] = {S_ZERO, S_ZERO, S_ONE, S_ONE, S_ONE, S_ZERO, S_ONE, S_ZERO};
  square t[2 * 4] = {S_ZERO, S_ONE, S_ZERO, S_ONE, S_ONE, S_ZERO, S_ONE, S_ZERO};
  game k = game_new_ext(2, 4, tab_unique, false, true);
  game l = game_new_ext(2, 4, t, false, true);
  assert(k);
  assert(l);
  game_print(k);
  game_print(l);
  if (!game_is_unique(k)) return false;
  if (!game_is_unique(l)) return false;
  if (game_has_error(k, 0, 1) != 0) return false;
  if (game_has_error(l, 1, 1) == 0) return false;
  if (game_is_over(l)) return false;
  game_delete(g1);
  game_delete(solution);
  game_delete(k);
  game_delete(l);
  return true;
}

/* ************* USAGE ************** */

void usage(int argc, char* argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}
/* ********** MAIN ROUTINE ********** */
int main(int argc, char* argv[])
{
  test_dummy();
  if (argc == 1) usage(argc, argv);
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0)
    ok = test_dummy();
  else if (strcmp("game_equal", argv[1]) == 0)
    ok = test_game_equal();
  else if (strcmp("game_default", argv[1]) == 0)
    ok = test_game_default();
  else if (strcmp("game_is_empty", argv[1]) == 0)
    ok = test_game_is_empty();
  else if (strcmp("game_new_empty", argv[1]) == 0)
    ok = test_game_new_empty();
  else if (strcmp("game_get_number", argv[1]) == 0)
    ok = test_game_get_number();
  else if (strcmp("game_default_solution", argv[1]) == 0)
    ok = test_game_default_solution();
  else if (strcmp("game_delete", argv[1]) == 0)
    ok = test_game_delete();
  else if (strcmp("game_print", argv[1]) == 0)
    ok = test_game_print();
  else if (strcmp("game_check_move", argv[1]) == 0)
    ok = test_game_check_move();
  else if (strcmp("game_get_next_square", argv[1]) == 0)
    ok = test_game_get_next_square();
  else if (strcmp("game_get_next_number", argv[1]) == 0)
    ok = test_game_get_next_number();

  else if (strcmp("game_restart", argv[1]) == 0)
    ok = test_game_restart();
  else if (strcmp("game_copy", argv[1]) == 0)
    ok = test_game_copy();
  else if (strcmp("game_has_error", argv[1]) == 0)
    ok = test_game_has_error();

  else if (strcmp("game_is_over", argv[1]) == 0)
    ok = test_game_is_over();

  else if (strcmp("game_is_new_empty_ext", argv[1]) == 0)
    ok = test_game_is_empty_ext();
  else if (strcmp("game_nb_rows", argv[1]) == 0)
    ok = test_game_nb_rows();
  else if (strcmp("game_nb_cols", argv[1]) == 0)
    ok = test_game_nb_cols();
  else if (strcmp("game_is_wrapping", argv[1]) == 0)
    ok = test_game_is_wrapping();
  else if (strcmp("game_is_unique", argv[1]) == 0)
    ok = test_game_is_unique();
  else if (strcmp("game_undo", argv[1]) == 0)
    ok = test_game_undo();
  else if (strcmp("game_redo", argv[1]) == 0)
    ok = test_game_redo();
  else if (strcmp("game_new_ext", argv[1]) == 0)
    ok = test_game_new_ext();
  else if (strcmp("game_load", argv[1]) == 0)
    ok = test_game_load();
  else if (strcmp("game_save", argv[1]) == 0)
    ok = test_game_save();
  else if (strcmp("game_solve", argv[1]) == 0)
    ok = test_game_solve();
  else if (strcmp("game_nb_solutions", argv[1]) == 0)
    ok = test_game_nb_solutions();

  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // print test result bool test_game_load()
  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}

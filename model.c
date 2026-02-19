#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_private.h"
#include "game_tools.h"

#define FONT "res/arial.ttf"
#define CYAN "res/cyan.jpg"
#define bordure 0

#define SE S_EMPTY
#define S0 S_ZERO
#define S1 S_ONE
#define SI0 S_IMMUTABLE_ZERO
#define SI1 S_IMMUTABLE_ONE

/* **************************************************************** */

struct Env_t {
  /* PUT YOUR VARIABLES HERE */
  SDL_Texture* cyan;
  SDL_Texture* text;
  SDL_Texture* game_is_over;
  SDL_Texture* help;
  game g;
};

Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[])
{
  Env* env = malloc(sizeof(struct Env_t));
  PRINT("Cliquez sur une case de la grille pour placer un blanc et cliquez à nouveau pour placer un noircd.\n");

  // Initialisation de la couleur "cyan.jpg"
  env->cyan = IMG_LoadTexture(ren, CYAN);
  if (!env->cyan) {
    ERROR("IMG_LoadTexture: %s\n", CYAN);
  }

  // Initialisation de jeu
  if (argc == 2) {
    env->g = game_load(argv[1]);
  } else {
    env->g = game_default();
  }

  return env;
}

void render(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  int nb_rows = game_nb_rows(env->g);
  int nb_cols = game_nb_cols(env->g);
  SDL_Rect rect;

  int w, h;
  SDL_GetWindowSize(win, &w, &h);
  int min_w_h = h;
  int min_rows_cols = nb_cols;
  if (w < h) {
    min_w_h = w;
    min_rows_cols = nb_rows;
  }
  /*texture render cyan  */
  SDL_RenderCopy(ren, env->cyan, NULL, NULL);

  // Initialisation du texte*
  SDL_Color color = {0, 0, 0, 0.8};
  TTF_Font* font = TTF_OpenFont(FONT, (min_w_h / 40));
  if (!font) ERROR("TTF_OpenFont: %s\n", FONT);
  TTF_SetFontStyle(font, TTF_STYLE_BOLD);

  SDL_Surface* surf = TTF_RenderText_Blended(font, "Game is over!!!", color);
  env->game_is_over = SDL_CreateTextureFromSurface(ren, surf);

  surf = TTF_RenderText_Blended(font, "Press h for help", color);
  env->help = SDL_CreateTextureFromSurface(ren, surf);

  SDL_FreeSurface(surf);
  TTF_CloseFont(font);

  SDL_QueryTexture(env->help, NULL, NULL, &rect.w, &rect.h);
  rect.x = w / 2 - rect.w / 2;
  rect.y = 15 * h / 16 - rect.h / 3;
  SDL_RenderCopy(ren, env->help, NULL, &rect);

  SDL_QueryTexture(env->text, NULL, NULL, &rect.w, &rect.h);
  rect.x = w / 2 - rect.w / 2;
  rect.y = h / 64 - rect.h / 3;
  if (game_is_over(env->g)) {
    SDL_RenderCopy(ren, env->game_is_over, NULL, &rect);
  } else {
    SDL_RenderCopy(ren, env->text, NULL, &rect);
  }

  int s_size = (min_w_h - 2 * 50) / (min_rows_cols)*0.8;
  int g_w = nb_cols * s_size;
  int g_h = nb_rows * s_size;
  int g_x = (w - g_w) / 2;
  int g_y = (h - g_h) / 2;
  SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
  for (int i = 0; i < nb_rows; i++) {
    for (int j = 0; j < nb_cols; j++) {
      SDL_Rect g_c;
      g_c.x = g_x + (j * s_size);
      g_c.y = g_y + (i * s_size);
      g_c.w = s_size - bordure;
      g_c.h = s_size - bordure;
      if (game_get_square(env->g, i, j) == SE) {
        SDL_SetRenderDrawColor(ren, 127, 127, 127, 127);
      }
      if (game_get_square(env->g, i, j) == S0 || game_get_square(env->g, i, j) == SI0) {
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
      }
      if (game_get_square(env->g, i, j) == S1 || game_get_square(env->g, i, j) == SI1) {
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 0);
      }
      SDL_RenderFillRect(ren, &g_c);
      SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
      SDL_RenderDrawRect(ren, &g_c);
      if (game_get_square(env->g, i, j) == SI1) {
        SDL_Rect s_rec;
        s_rec.x = g_c.x + s_size / 4;
        s_rec.y = g_c.y + s_size / 4;
        s_rec.w = s_size / 2;
        s_rec.h = s_size / 2;
        SDL_SetRenderDrawColor(ren, 50, 50, 50, 50);
        SDL_RenderDrawRect(ren, &s_rec);
        SDL_RenderFillRect(ren, &s_rec);
      }
      if (game_has_error(env->g, i, j)) {
        SDL_SetRenderDrawColor(ren, 255, 0, 0, 0);
        SDL_Rect error;
        error.x = g_c.x;
        error.y = g_c.y;
        error.w = g_c.w;
        error.h = g_c.h;
        SDL_RenderDrawRect(ren, &error);
      }
    }
  }
  SDL_RenderPresent(ren);
}

void help(Env* env)
{
  // Initialisation de la SDL
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Erreur d'initialisation de la SDL", SDL_GetError(), NULL);
    return;
  }

  // Initialisation de SDL_ttf
  if (TTF_Init() != 0) ERROR("Erreur lors de la création de la fenêtre %s\n", SDL_GetError());

  // Création de la fenêtre
  SDL_Window* win =
      SDL_CreateWindow("Help", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 400, 300, SDL_WINDOW_SHOWN);
  if (!win) ERROR("Erreur lors de la création de la fenêtre %s\n", SDL_GetError());

  // Création du renderer
  SDL_Renderer* ren = SDL_CreateRenderer(win, 2, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  if (!ren) ERROR("Erreur lors de la création de la fenêtre %s\n", SDL_GetError());

  // Définition des couleurs
  SDL_Color white = {255, 255, 255, 255};

  // Définition de la police d'écriture
  TTF_Font* font = TTF_OpenFont(FONT, 24);
  if (!font) ERROR("TTF_OpenFont: %s\n", FONT);

  // Affichage des différentes aides sur l'écran
  SDL_Surface* surface = TTF_RenderText_Blended(font, "help :", white);
  SDL_Texture* texture = SDL_CreateTextureFromSurface(ren, surface);
  SDL_Rect rect = {50, 50, surface->w, surface->h};
  SDL_RenderCopy(ren, texture, NULL, &rect);
  SDL_FreeSurface(surface);
  SDL_DestroyTexture(texture);

  surface = TTF_RenderText_Blended(font, "- press 'r' to restart", white);
  texture = SDL_CreateTextureFromSurface(ren, surface);
  rect.y += 50;
  rect.w = surface->w;
  rect.h = surface->h;
  SDL_RenderCopy(ren, texture, NULL, &rect);
  SDL_FreeSurface(surface);
  SDL_DestroyTexture(texture);

  surface = TTF_RenderText_Blended(font, "- press 'q' to quit", white);
  texture = SDL_CreateTextureFromSurface(ren, surface);
  rect.y += 50;
  rect.w = surface->w;
  rect.h = surface->h;
  SDL_RenderCopy(ren, texture, NULL, &rect);
  SDL_FreeSurface(surface);
  SDL_DestroyTexture(texture);

  surface = TTF_RenderText_Blended(font, "- press 'z' to undo the move", white);
  texture = SDL_CreateTextureFromSurface(ren, surface);
  rect.y += 50;
  rect.w = surface->w;
  rect.h = surface->h;
  SDL_RenderCopy(ren, texture, NULL, &rect);
  SDL_FreeSurface(surface);
  SDL_DestroyTexture(texture);

  surface = TTF_RenderText_Blended(font, "- press 'y' to undo the move", white);
  texture = SDL_CreateTextureFromSurface(ren, surface);
  rect.y += 50;
  rect.w = surface->w;
  rect.h = surface->h;
  SDL_RenderCopy(ren, texture, NULL, &rect);
  SDL_FreeSurface(surface);
  SDL_DestroyTexture(texture);

  // Boucle d'événements pour gérer l'affichage de la fenêtre
  SDL_Event e;
  bool quit = false;
  while (!quit) {
    while (SDL_PollEvent(&e)) {
      switch (e.type) {
        case SDL_QUIT:
          quit = true;
          break;
        case SDL_KEYDOWN:
          switch (e.key.keysym.sym) {
            case SDLK_ESCAPE:
            case SDLK_q:
              quit = true;
              break;
            default:
              break;
          }
          break;
        default:
          break;
      }
    }
    SDL_RenderClear(ren);
    SDL_RenderPresent(ren);
  }

  // Libération des ressources
  SDL_DestroyRenderer(ren);
  SDL_DestroyWindow(win);
  TTF_CloseFont(font);
  TTF_Quit();
  SDL_Quit();
}

bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e)
{
  int w, h;
  SDL_GetWindowSize(win, &w, &h);
  game g = env->g;
  int nb_rows = game_nb_rows(g);
  int nb_cols = game_nb_cols(g);
  int min_w_h = h;
  int min_rows_cols = nb_cols;
  if (w < h) {
    min_w_h = w;
    min_rows_cols = nb_rows;
  }
  int s_size = (min_w_h - 2 * 50) / (min_rows_cols)*0.8;
  int g_w = nb_cols * s_size;
  int g_h = nb_rows * s_size;
  int g_x = (w - g_w) / 2;
  int g_y = (h - g_h) / 2;
  if (e->type == SDL_QUIT) {
    return true;
  }
  SDL_Point mouse;
  SDL_GetMouseState(&mouse.x, &mouse.y);
  if ((mouse.x >= g_x) && (mouse.x <= g_x + g_w)) {
    if ((mouse.y >= g_y) && (mouse.y <= g_y + g_h)) {
      int j = (mouse.x - g_x - ((mouse.x - g_x) % (s_size))) / (s_size);
      int i = (mouse.y - g_y - ((mouse.y - g_y) % (s_size))) / (s_size);
      if (e->type == SDL_MOUSEBUTTONDOWN && e->button.button == SDL_BUTTON_LEFT) {
        if (!game_is_immutable(env->g, i, j)) {
          if (game_get_square(env->g, i, j) == SE) {
            game_play_move(env->g, i, j, S1);
          } else if (game_get_square(env->g, i, j) == S1) {
            game_play_move(env->g, i, j, S0);
          } else if (game_get_square(env->g, i, j) == S0) {
            game_play_move(env->g, i, j, SE);
          }
        }
      } else if (e->type == SDL_MOUSEBUTTONDOWN && e->button.button == SDL_BUTTON_RIGHT) {
        if (!game_is_immutable(env->g, i, j)) {
          if (game_get_square(env->g, i, j) == SE) {
            game_play_move(env->g, i, j, S0);
          } else if (game_get_square(env->g, i, j) == S1) {
            game_play_move(env->g, i, j, SE);
          } else if (game_get_square(env->g, i, j) == S0) {
            game_play_move(env->g, i, j, S1);
          }
        }
      } else if (e->type == SDL_MOUSEBUTTONDOWN && e->button.button == SDL_BUTTON_MIDDLE) {
        if (!game_is_immutable(env->g, i, j)) {
          game_play_move(env->g, i, j, SE);
        }
      }
    }
  }
  if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
      case SDLK_q:
        printf("What a shame, you gave up :-(\n");
        clean(win, ren, env);
        break;
      case SDLK_r:
        game_restart(env->g);
        break;
      case SDLK_z:
        game_undo(env->g);
        break;
      case SDLK_y:
        game_redo(env->g);
        break;
      case SDLK_s:
        game_solve(env->g);
        break;
      case SDLK_h:
        // printf("h pressed\n");
        help(env);
        break;
    }
  }

  return false;
}

void clean(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  /* PUT YOUR CODE HERE TO CLEAN MEMORY */
  game_delete(env->g);
  free(env);
}

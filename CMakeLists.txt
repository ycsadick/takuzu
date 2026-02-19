# permet de définir la version minimale de CMake nécessaire pour construire le projet
cmake_minimum_required(VERSION 3.0)

# définit le nom du projet et le langage utilisé (ici C).
project("game_sdl" LANGUAGES C)

# permettent d'activer les tests unitaires dans le projet.
include(CTest)
enable_testing()

# # find SDL2
include(SDL2.cmake)
message(STATUS "SDL2 include dir: ${SDL2_ALL_INC}")
message(STATUS "SDL2 all libraries: ${SDL2_ALL_LIBS}")

# définit les options de compilation pour le projet  en utilisant c99 comme standard C
# activant les avertissements de compilation (-Wall) et l'option de débogage (-g) et
# ajoutant l'option de couverture de code (--coverage) pour générer les rapports de couverture de code.
set(CMAKE_C_FLAGS "-Wall -std=c99") # options de compilation génériques
set(CMAKE_C_FLAGS_DEBUG "-g -O0 --coverage") # options de compilation en mode Debug
set(CMAKE_C_FLAGS_RELEASE "-O3") # options de compilation en mode Release

# définit les répertoires de liaison pour les bibliothèques utilisées dans le projet.
link_directories(${CMAKE_SOURCE_DIR})

# génère une bibliothèque statique
add_library(game game.c game_aux.c queue.c game_ext.c game_private.c game_tools.c)

# génère un exécutable à partir du fichier game_text.c
add_executable(game_text game_text.c)

# # compilation rules
include_directories(${SDL2_ALL_INC})
add_executable(game_sdl main.c model.c)
target_link_libraries(game_sdl ${SDL2_ALL_LIBS} m game)
file(COPY res DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# lie l'exécutable généré à la bibliothèque game.
target_link_libraries(game_text game)

add_executable(game_solve game_solve.c)
target_link_libraries(game_solve game)

# génère un exécutable à partir du fichier game_test_ysadick.c
add_executable(game_test_ysadick game_test_ysadick.c)

# lie l'exécutable généré à la bibliothèque game.
target_link_libraries(game_test_ysadick game)

# génère un exécutable à partir du fichier game_test_aboulogne.c
add_executable(game_test_aboulogne game_test_aboulogne.c)

# lie l'exécutable généré à la bibliothèque game.
target_link_libraries(game_test_aboulogne game)

# file copy
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/default.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/empty.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# folder copy
# file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/yourFolder/ DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/yourFolder/)

# tests des fonctions
add_test(test_ysadick_game_default ./game_test_ysadick game_default)
add_test(test_ysadick_dummy ./game_test_ysadick dummy)
add_test(test_ysadick_game_is_empty ./game_test_ysadick game_is_empty)
add_test(test_ysadick_game_new_empty ./game_test_ysadick game_new_empty)
add_test(test_ysadick_game_get_number ./game_test_ysadick game_get_number)
add_test(test_ysadick_game_equal ./game_test_ysadick game_equal)
add_test(test_ysadick_game_delete ./game_test_ysadick game_delete)
add_test(test_ysadick_game_default_solution ./game_test_ysadick game_default_solution)
add_test(test_ysadick_game_print ./game_test_ysadick game_print)
add_test(test_ysadick_game_check_move ./game_test_ysadick game_check_move)
add_test(test_ysadick_game_get_next_square ./game_test_ysadick game_get_next_square)
add_test(test_ysadick_game_get_next_number ./game_test_ysadick game_get_next_number)

add_test(test_ysadick_game_copy ./game_test_ysadick game_copy)
add_test(test_ysadick_game_restart ./game_test_ysadick game_restart)
add_test(test_ysadick_game_has_error ./game_test_ysadick game_has_error)
add_test(test_ysadick_game_is_over ./game_test_ysadick game_is_over)

add_test(test_ysadick_game_is_new_empty_ext ./game_test_ysadick game_is_new_empty_ext)
add_test(test_ysadick_game_nb_rows ./game_test_ysadick game_nb_rows)
add_test(test_ysadick_game_nb_cols ./game_test_ysadick game_nb_cols)
add_test(test_ysadick_game_is_wrapping ./game_test_ysadick game_is_wrapping)
add_test(test_ysadick_game_is_unique ./game_test_ysadick game_is_unique)
add_test(test_ysadick_game_undo ./game_test_ysadick game_undo)
add_test(test_ysadick_game_redo ./game_test_ysadick game_redo)
add_test(test_ysadick_game_new_ext ./game_test_ysadick game_new_ext)

add_test(test_ysadick_game_load ./game_test_ysadick game_load)
add_test(test_ysadick_game_save ./game_test_ysadick game_save)

add_test(test_ysadick_game_solve ./game_test_ysadick game_solve)
add_test(test_ysadick_game_nb_solutions ./game_test_ysadick game_nb_solutions)

add_test(test_aboulogne_dummy ./game_test_aboulogne dummy)
add_test(test_aboulogne_game_is_immutable ./game_test_aboulogne game_is_immutable)
add_test(test_aboulogne_game_play_move ./game_test_aboulogne game_play_move)
add_test(test_aboulogne_game_get_square ./game_test_aboulogne game_get_square)
add_test(test_aboulogne_game_set_square ./game_test_aboulogne game_set_square)
add_test(test_aboulogne_game_new ./game_test_aboulogne game_new)

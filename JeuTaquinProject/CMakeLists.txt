cmake_minimum_required(VERSION 3.10)
project(JeuTaquin)

# Configuration de SDL3
find_package(SDL3 REQUIRED)

add_executable(jeu_taquin_sdl3 jeu_taquin_sdl3.c)

# Liaison avec SDL3
target_link_libraries(jeu_taquin_sdl3 SDL3::SDL3)

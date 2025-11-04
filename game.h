#ifndef GAME_H
#define GAME_H
typedef struct game Game;
#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include "level.h"
#include "object.h"
#define GAME_PASSED  1
#define GAME_LOST  0
#define GAME_EXIT   -1

#define PLAYER_N 3

#define object_at(x,y) (game->box[(x)-1][(y)-1])


struct  game  {
    Level      level; //represente le niveau en cours de jeu
    Snoopy    snoopy; //represente snoopy
    int       player; //le numero du joueur actuel
    int        score; //le score actuel
    int    move_ball; //définit si la balle doit être bougée -> 1: oui et 0: non
    int  change_time; //définit si le temps doit être mis à jour -> 1: oui et 0: non
    int   time_spend; //le nombre de seconde écoulées depuis le debut du jeu
    int       paused; //définit si le jeu est en pause -> 1: oui et 0: non
    coord_t   auto_x; //contient la position x d'un bloc à deplacement automatique en cours de deplacement
    coord_t   auto_y; //contient la position y d'un bloc à deplacement automatique en cours de deplacement
    coord_t auto_move; //définit si un bloc à deplacement automatique est en cours de deplacement -> EMPTY: non   sinon oui
    int   scores[PLAYER_N][3]; //tableau des scores des trois joueurs
    Ball balls[BALLS_MAX_NBR]; //tableau representant les balles
    Object  box[X_MAX][Y_MAX]; //matrices contenant les objets à leurs places donnés
};


void Initialize_Game();

#endif
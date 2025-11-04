#include "game.h"
#include "conio.h"
#include "screen.h"
#include "pthread.h"

HANDLE  console;
Game *game = NULL;
clock_t ball_clock, timer_clock, auto_move_clock;

void Print_Rules();
void Run_New_Game();
void Load_Saved_Game();
void Play_A_Level();
void Print_Scores();
void Shut_Game();
static int run_a_game();
static void init_a_level();
static void run_current_and_continue();
static void get_scores();
static void save_scores();

static void snoopy_ascii_art() {
    printf("  SSS    N   N    OOO    OOO    PPP    Y   Y\n");
    set_color(color_Gris_clair);
    printf(" S       NN  N   O   O  O   O   P  P    Y Y \n");
    printf("  SSS    N N N   O   O  O   O   PPP      Y  \n");
    printf("      S  N  NN   O   O  O   O   P        Y  \n");
    set_color(color_Blanc);
    printf("  SSSS   N   N    OOO    OOO    P        Y  \n\n");
}


/*
initialise le jeu
et affiche le menu
*/
void Initialize_Game() {
    game = malloc(sizeof(Game));
    if ((console = GetStdHandle(STD_OUTPUT_HANDLE)) == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "Erreur: Gestion de la console impossible\n");
        exit(EXIT_FAILURE);
    }

    SetConsoleTitle("LA REVANCHE DE SNOOPY"); /* on change le titre de la console */
    del_cursor(); /* on supprime le curseur dessiné à l'écran */
    srand(time(NULL)); /* on initialise le générateur de nombres aléatoires dont on aura besoin plutard*/
    game->player = 1; /* Le joueur par défaut est le 1 */

    while(1) {
        clean_screen(); /* on efface l'écran avant d'afficher le menu */
        snoopy_ascii_art(); /* on dessine le mot snoopy en grand sur la console */
        set_color(color_Vert_caca_d_oie);
        printf("   MENU\n");
        set_color(color_Gris_f);
        printf("Tapez le numero correspondant a l'action que vous souhaitez\n");
        printf("Utilisez les fleches 'droite' et 'gauche' pour changer le joueur courant\n\n");
        set_color(color_Blanc);
        printf("1. Regles du jeu\n");
        printf("2. Lancer un nouveau jeu\n");
        printf("3. Charger une partie\n");
        printf("4. Lancer un niveau via son mot de passe\n");
        printf("5. Scores\n");
        printf("6. Quitter (ou 'q')\n\n");
        printf("<-  Joueur %d  ->\n", game->player);
        switch(getch()) {
            case '1': Print_Rules();      break;
            case '2': Run_New_Game();     break;
            case '3': Load_Saved_Game();  break;
            case '4': Play_A_Level();     break;
            case '5': Print_Scores();     break;
            case 'q':
            case 'Q':
            case '6': Shut_Game();        break;
            case 75://code de la flêche gauche du clavier
                game->player = game->player==1 ? 3 : game->player-1; /* on change le joueur courant en allant vers la gauche */
                break;
            case 77://code de la flêche droite du clavier
                game->player = game->player==3 ? 1 : game->player+1; /* on change le joueur courant en allant vers la droite */
                break;
        }
    }
}


/*
Ouvre le fichier contenant les règles du jeu, l'affiche avant de la fermer
L'utilisateur peut ensuite retourner au menu en appuyant sur n'importe qu'elle touche
*/
void Print_Rules() {
    clean_screen();
    FILE *file = fopen("rules.txt", "r");
    char c;
    while((c = fgetc(file)) != EOF)
        printf("%c", c);
    fclose(file);
    printf("\n\n...Appuyez sur n'importe quelle touche pour retourner au menu");
    getch();
}


/*
Fonction qui lance un nouveau à partir de zero
-Initialise le nombre de vie à 3
-Charge le niveau 1
-Initialise le niveau 
-lance ensuite le jeu 
*/
void Run_New_Game() {
    game->snoopy.life_numb = 3;
    _load_level(1);
    init_a_level();
    draw_game_box();
    run_current_and_continue();
}


/*
Fonction qui charge un jeu précedement enrégistré dans un fichier
-Recupère le nom du fichier où les données de la partie ont été stockées
-Charge ces données dans la variable game
-relance le jeu à partir de là où il était
*/
void Load_Saved_Game() {
    clean_screen();
    char file_name[100];
    printf("Donnez le nom du fichier: ");
    scanf("%s", file_name);
    FILE *file = fopen(file_name, "rb");
    fread(&game, sizeof(Game), 1, file);
    fclose(file);
    draw_game_box();
    run_current_and_continue();
}



/*
Fonction qui lance directement un niveau en renseignant son code
-Demande le code du niveau
-si le code est bon le jeu est chargé et lancé, le nombre de vies donné est d'un seul
-sinon le coode est redemandé
-on doit taper q ou Q pour quitter
*/
void Play_A_Level() {
    clean_screen();
    char code[100];
    printf("Donnez le code du niveau ou 'q' pour quitter\n");
    do {
        printf(">");
        scanf("%s", code);
        if(strlen(code)==1 && (code[0]='q' || code[0]=='Q'))
            return;
    } while(!load_level(code));
    game->snoopy.life_numb = 1;
    draw_game_box();
    init_a_level();
    run_a_game();
}


/*
Affiche sur un tableau de deux lignes les scores des joueurs 1 à 3
-> permière ligne: le dernier score
-> deuxième ligne: le meilleur score déjà réalisé par ce joueur
*/
void Print_Scores() {
    clean_screen();
    get_scores();
    _go_to(0, 2);
    printf("Last score");
    _go_to(0, 4);
    printf("Best score");
    for(int i=1; i<=PLAYER_N; i++) {
        _go_to(15*i, 0);
        printf("Player %d", i);
        set_color(color_Vert_caca_d_oie);
        _go_to(15*i, 2);
        printf("%d", game->scores[i-1][0]);
        _go_to(15*i, 4);
        printf("%d", game->scores[i-1][1]);
        set_color(color_Blanc);
    }
    _go_to(0, 6);
    printf("...Appuyez n'importe quelle touche");
    getch();
}


/*
Libère l'espace alloé pour la variable game
et ferme le programme
*/
void Shut_Game() {
    clean_screen();
    set_color(color_Blanc);
    free(game);
    exit(EXIT_SUCCESS);
}


//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//
//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//-//


/*
Retourne en seconde le temps entre end et start*/
float get_diff_time(clock_t end, clock_t start) {
    return ((float)(end-start)/CLOCKS_PER_SEC);
}


/*
Fonction qui fera le decompte pour le temps de jeu */
void check_timer_time() {
    clock_t current_clock = clock();
    /* verifie si le temps passé depuis la dernière mise à jour du temps vaut 1 seconde */
    if(get_diff_time(current_clock, timer_clock)>=1.) {
        timer_clock = clock();
        game->change_time = 1;
    }
}


/*
Fonction qui fera le comptage pour déterminer quand on doit
afficher les balles à leur nouvelles positions */
void check_ball_time() {
    clock_t current_clock = clock();
    /* verifie si le temps passé depuis le dernier mouvement de la balle vaut la latence de la balle pour ce niveau */
    if(get_diff_time(current_clock, ball_clock)>=game->level.ball_latence) {
        ball_clock = current_clock;
        game->move_ball = 1;
    }
}


/*
Fonction qui verifie si y a un bloc automatique qui doit bouger à cet instant
donné et la deplace si c'est le cas */
void check_auto_move() {
    if(game->auto_move!=EMPTY) {
        clock_t current_clock = clock();
        if(get_diff_time(current_clock, auto_move_clock)<0.1) // cette condition permet de faire bouger les blocs à deplacement auto avec une latence
            return;
        Object result;
        switch(game->auto_move) {
            case BLOCK_TOP:
                result = move_object(BLOCK_TOP, game->auto_x, game->auto_y, TOP); //fait bouger le bloc à deplacement automatique vers le haut
                break;
            case BLOCK_BOTTOM:
                result = move_object(BLOCK_BOTTOM, game->auto_x, game->auto_y, BOTTOM); //fait bouger le bloc à deplacement automatique vers le bas
                break;
            case BLOCK_LEFT:
                result = move_object(BLOCK_LEFT, game->auto_x, game->auto_y, LEFT); //fait bouger le bloc à deplacement automatique vers la gauche
                break;
            case BLOCK_RIGHT:
                result = move_object(BLOCK_RIGHT, game->auto_x, game->auto_y, RIGHT); //fait bouger le bloc à deplacement automatique vers la droite
        }
        /* Lorsqu'on rencontre un obstacle, on arrête le deplacement automatique */
        if(result!=EMPTY)
            game->auto_move = EMPTY;
    }
}


/*
Permet de sauvegarder la partie qui est en cours
dans un fichier dont on demandera le nom
*/
void save_current_game() {
    char file_name[100];
    print(color_Bleu_fluo, "Donnez le nom du fichier: ");
    scanf("%s", file_name);
    FILE *file = fopen(file_name, "wb");
    fwrite(&game, sizeof(Game), 1, file);
    fclose(file);
}


/*
Represente un jeu
Gère tous les évènements lors du jeu d'un niveau */
static int run_a_game() {
    char pressed;
    Snoopy *snoopy = &game->snoopy;
    draw_game_box_objects();
    draw_object(SNOOPY, snoopy->x, snoopy->y);
    // update_time(game->level.game_time);
    set_score(game->score);
    set_heart_numb(snoopy->life_numb);
    set_player(game->player);
    set_level(game->level.level_num);
    count_down();
    ball_clock = timer_clock = clock();
    ball_clock = clock();
    fflush(stdin);

    while(1) {
        check_timer_time();
        check_ball_time();
        check_auto_move();
        if(game->paused) {
            Sleep(50);
            if(_kbhit()) {
                switch(_getch()) {
                    case 'p':
                        game->paused = 0;
                        print_pause();
                        break;
                    case 'q':
                    case 'Q': return GAME_EXIT;
                    default: continue;
                }
            }
            else
                continue;
        }

        if(game->snoopy.game_is_over) {
        game_over_label:
            snoopy->life_numb--;
            anim_snoopy();
            print(color_Rouge_fluo, "GAME LOST !!!");
            clean_game_box();
            return GAME_LOST;
        }
        
        if(game->move_ball)
            move_balls();

        if(game->change_time) {
            update_time(game->level.game_time - game->time_spend);
            if(++game->time_spend>=game->level.game_time)
                goto game_over_label;
            game->change_time = 0;
        }

        if(game->snoopy.birds_numb>=4) {
            anim_snoopy();
            print(color_Vert_caca_d_oie, "GAME %d   PASSED !!!", game->level.level_num);
            clean_game_box();
            return GAME_PASSED;
        }
        
        if(_kbhit()) {
            pressed = _getch();

            switch(pressed) {

                case 72: move_object(SNOOPY, snoopy->x, snoopy->y, TOP);
                    break;
                case 80: move_object(SNOOPY, snoopy->x, snoopy->y, BOTTOM);
                    break;
                case 75: move_object(SNOOPY, snoopy->x, snoopy->y, LEFT);
                    break;
                case 77: move_object(SNOOPY, snoopy->x, snoopy->y, RIGHT);
                    break;

                case 'p':
                    game->move_ball = 0;
                    game->paused = 1;
                    print_resume();
                    break;

                case 's':
                case 'S':
                    save_current_game();
                    return GAME_EXIT;

                case 'Q':
                case 'q':
                    return GAME_EXIT;
            }
        }
        // Sleep(20);
    }
    return 0;
}


/*
Lance le jeu à partir du niveau déjà initialisé pour
poursuivre */
static void run_current_and_continue() {
    int result;
    do {
        result = run_a_game();
        if(result==GAME_EXIT)
            return;

        if(result==GAME_PASSED) {
            //lorsque le niveau est passé
            game->score += (game->level.game_time - game->time_spend)*100;
            if(game->level.level_num>=LEVEL_NUMB) {
                print(color_Vert_caca_d_oie, "Felicitations !!   Vous avez passe avec succes tous les niveaux  ...Tapez n'importe quelle touche");
                save_scores();
                getchar();
                return;
            }
            game->level.level_num++;
            _load_level(game->level.level_num);
            init_a_level();
            continue;
        }
        else if(result==GAME_LOST) {
            if(game->snoopy.life_numb<1) {
                //lorsque le nombre de vie est fini
                print(color_Rouge_fluo, "Nombre de vies epuisees  ...Tapez n'importe quelle touche");
                save_scores();
                getchar();
                return;
            }
            init_a_level();
        }
    }
    while(game->level.level_num<=LEVEL_NUMB);
}


/*
Initialise les données nécessaires au deroulement d'une partie */
static void init_a_level() {
    memcpy(&game->box, &game->level.box, sizeof(game->box));
    game->time_spend = 0;
    game->paused = 0;
    game->score = 0;
    game->move_ball = 0;
    game->change_time = 1;
    game->snoopy.game_is_over = 0;
    game->snoopy.birds_numb = 0;
    set_snoopy_position();
}


/*
Fonction chargée de chargée les scores du fichier les stockant vers le 
tableau de score present dans la structure Game */
static void get_scores() {
    FILE *file = fopen("scores", "r");
    clean_screen();
    if(file==NULL) {
        for(int i=0; i<PLAYER_N; i++) {
            game->scores[i][0]=0;
            game->scores[i][1]=0;
        }
        return;
    }
    for(int i=0; i<PLAYER_N; i++)
        for(int j=0; j<2; j++) {
            fscanf(file, "%d", &(game->scores[i][j]));
        }
    fclose(file);
}


/*
Fonction chargée d'enregistrer les scores en les stockant dans le fichier
destiné à ceux-xi */
static void save_scores() {
    FILE *file = fopen("scores", "w");
    int curr_score = game->score;
    get_scores();
    if(curr_score>game->scores[game->player-1][1])
        game->scores[game->player-1][1] = curr_score;
    game->scores[game->player-1][0] = curr_score;
    for(int i=0; i<PLAYER_N; i++)
        for(int j=0; j<2; j++)
            fprintf(file, "%d ", game->scores[i][j]);
    fclose(file);
}

#ifndef TOURNAMENT_H
#define TOURNAMENT_H
#include <stdbool.h>

typedef struct match {
    char player1[50];
    char player2[50];
    char winner[50];
    struct match* left;
    struct match* right;
} Match;

typedef Match* Tournament;


Tournament create_empty_tournament();
bool is_empty(Tournament t);
Match* create_match(const char* player1, const char* player2);
Match* add_match(Match* match, Tournament left, Tournament right);
Match* record_winner(Match* match, const char* winner);
int height(Tournament t);
int size(Tournament t);
void postorder_display(Tournament t);
bool search_player(const char* player, Tournament t);
void free_tournament(Tournament t);

#endif
#include "tournament.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


Tournament create_empty_tournament() {
    return NULL;
}


bool is_empty(Tournament t) {
    return t == NULL;
}


Match* create_match(const char* player1, const char* player2) {
    Match* match = malloc(sizeof(Match));
    if (!match) {
        printf("Memory allocation error\n");
        return NULL;
    }
    
   
    strncpy(match->player1, player1, sizeof(match->player1) - 1);
    match->player1[sizeof(match->player1) - 1] = '\0';
    
    strncpy(match->player2, player2, sizeof(match->player2) - 1);
    match->player2[sizeof(match->player2) - 1] = '\0';
    
    match->winner[0] = '\0';  
    match->right = NULL;
    
    return match;
}


Match* add_match(Match* match, Tournament left, Tournament right) {
    if (!match) return NULL;
    
    match->left = left;
    match->right = right;
    return match;
}


Match* record_winner(Match* match, const char* winner) {
    if (!match || !winner) return match;
    
    if (strcmp(winner, match->player1) == 0 || strcmp(winner, match->player2) == 0) {
        strncpy(match->winner, winner, sizeof(match->winner) - 1);
        match->winner[sizeof(match->winner) - 1] = '\0';
    } else {
        printf("Warning: %s is not participating in match %s vs %s\n", 
               winner, match->player1, match->player2);
    }
    
    return match;
}


int size(Tournament t) {
    if (is_empty(t)) {
        return 0;
    }
    return 1 + size(t->left) + size(t->right);
}


int height(Tournament t) {
    if (is_empty(t)) {
        return -1;  
    }
    int left_height = height(t->left);
    int right_height = height(t->right);
    
    return 1 + (left_height > right_height ? left_height : right_height);
}


void postorder_display(Tournament t) {
    if (is_empty(t)) {
        return;
    }
    postorder_display(t->left);
    postorder_display(t->right);
    printf("%s vs %s -> Winner: %s\n", 
           t->player1, t->player2, 
           t->winner[0] ? t->winner : "Undetermined");
}


bool search_player(const char* player, Tournament t) {
    if (is_empty(t)) {
        return false;
    }
    if (strcmp(player, t->player1) == 0 || strcmp(player, t->player2) == 0) {
        return true;
    }
    return search_player(player, t->left) || search_player(player, t->right);
}


void free_tournament(Tournament t) {
    if (is_empty(t)) return;
    free_tournament(t->left);
    free_tournament(t->right);
    free(t);
}
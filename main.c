#include "tournament.h"
#include <stdio.h>

int main() {
    
    Match* m1 = create_match("Sohaib", "Velz");
    Match* m2 = create_match("Amine", "Ismail");
    Match* m3 = create_match("Larry", "Mouad");
    Match* m4 = create_match("Yassine", "Walid");
    Match* m5 = create_match("Sohaib", "Amine");
    Match* m6 = create_match("Larry", "Yassine");
    Match* m7 = create_match("Sohaib", "Yassine");
    
  
    m1 = record_winner(m1, "Sohaib");
    m2 = record_winner(m2, "Amine");
    m3 = record_winner(m3, "Larry");
    m4 = record_winner(m4, "Yassine");
    m5 = record_winner(m5, "Sohaib");
    m6 = record_winner(m6, "Yassine");
    m7 = record_winner(m7, "Sohaib");
    
    
    Tournament t1 = add_match(m1, create_empty_tournament(), create_empty_tournament());
    Tournament t2 = add_match(m2, create_empty_tournament(), create_empty_tournament());
    Tournament T1 = add_match(m5, t1, t2);
    
    Tournament t3 = add_match(m3, create_empty_tournament(), create_empty_tournament());
    Tournament t4 = add_match(m4, create_empty_tournament(), create_empty_tournament());
    Tournament T2 = add_match(m6, t3, t4);
    
    Tournament T = add_match(m7, T1, T2);
    
   
    printf("Tournament matches (postorder display):\n");
    postorder_display(T);
    printf("\n");
   
    int tournament_size = size(T);
    int tournament_height = height(T);
    
    printf("Tournament size: %d matches\n", tournament_size);
    printf("Tournament height: %d\n", tournament_height);
    printf("\n");
    
  
    if (search_player("Sohaib", T)) {
        printf("Sohaib exists in the tournament\n");
    } else {
        printf("Sohaib doesn't exist in the tournament\n");
    }
    
 
    free_tournament(T);
    
    return 0;
}
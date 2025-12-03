#include <stdio.h>
#include"game.h"
#include"board.h"
#include"input.h"
#include"move.h"

int main() {
    GameState game;
    
    init_game(&game);
    
    printf("\n************************************************\n");
    printf("   Welcome to Twixt , U Ready to Play?\n");
    printf("************************************************\n");
    printf("Red connects top to bottom\n");
    printf("Black connects left to right\n");
    printf("************************************************\n\n");
    
    while(is_game_over(&game)==0){
        display_board(&game);
        
        show_turn(get_current_player(&game));
        
        int row;
        int col;
        int input_result=get_move_from_user(&row, &col);
        
        if(input_result!=SUCCESS) {
            printf("Invalid input! Try again.\n\n");
            continue;
        }
        int move_result=execute_move(&game,row,col);
        
        if(move_result == SUCCESS){
            printf("Move successful!\n\n");
            if(game.status == ONGOING) {
                switch_player(&game);
            }
        }
        else{
            printf("Invalid move! Try again.\n\n");
        }
    }
    display_board(&game);
    
    printf("\n**********************************\n");
    printf("    WELL PLAYED! GAME OVER!\n");
    printf("**********************************\n");

    if (game.status==RED_WON) {
        printf("RED WINS!\n");
    } else if (game.status==BLACK_WON) {
        printf("BLACK WINS!\n");
    }
    
    printf("Total moves: %d\n", game.move_count);
    printf("Total connections: %d\n", game.num_connections);
    printf("**********************************\n");
    
    return 0;
}

#include<stdio.h>
#include <stdlib.h>  

#include"board.h"
#include"game.h"
#include"constants.h"


void display_board(GameState* game) {
    printf("\n");

    printf("     ");
    printf("A   ");
    for(int j=1; j<BOARD_SIZE-1; j++){
        printf("%c ", 'A' + j);
    }
    printf("  X");
    printf("\n");

    for(int i=0; i<BOARD_SIZE; i++){
        
        if(i == 1) {
            printf("        +"); 
            for(int k=1; k<BOARD_SIZE-1; k++) printf("--"); 
            printf("-+");
            printf("\n");
        }

        printf("%3d  ", i + 1);

        for(int j=0; j<BOARD_SIZE; j++){
            
            if(game->board[i][j]==EMPTY)
                printf(".");
            else if(game->board[i][j]==RED_PEG)
                printf("R");
            else
                printf("B");

            if(j == 0) {
                printf(" | ");
            } else if (j == BOARD_SIZE - 2) {
                printf(" | ");
            } else {
                printf(" ");
            }
        }

        printf(" %-2d", i + 1);
        printf("\n");

        if(i == BOARD_SIZE - 2) {
            printf("        +"); 
            for(int k=1; k<BOARD_SIZE-1; k++) printf("--"); 
            printf("-+");
            printf("\n");
        }
    }

    printf("     "); 
    printf("A   "); 
    for(int j=1; j<BOARD_SIZE-1; j++){
        printf("%c ", 'A' + j);
    }
    printf("  X");
    printf("\n\n");

    printf("Active Links:\n");
    int count = 0;
    printf("RED:   ");
    for(int i = 0; i < game->num_connections; i++) {
        if(game->connections[i].player == RED) {
            Connection c = game->connections[i];
            printf("[%c%d-%c%d] ", c.from.col+'A', c.from.row+1, c.to.col+'A', c.to.row+1);
            if(++count % 6 == 0) printf("\n       ");
        }
    }
    printf("\nBLACK: ");
    count = 0;
    for(int i = 0; i < game->num_connections; i++) {
        if(game->connections[i].player == BLACK) {
            Connection c = game->connections[i];
            printf("[%c%d-%c%d] ", c.from.col+'A', c.from.row+1, c.to.col+'A', c.to.row+1);
            if(++count % 6 == 0) printf("\n       ");
        }
    }
    printf("\n\n");
}


void initialize_board(GameState* game){
    for(int i=0;i<BOARD_SIZE;i++){
        for(int j=0;j<BOARD_SIZE;j++){
            game->board[i][j]=EMPTY;
        }
    }
}

int place_peg(GameState* game,int row,int col,Player player){
    if(!is_position_valid(row,col)) return OUT_OF_BOUNDS;
    if(!is_border_placement_valid(row,col,player)) return INVALID_MOVE;
    if(!is_cell_empty(game,row,col)) return CELL_OCCUPIED;

    game->board[row][col]=(player==RED) ? RED_PEG:BLACK_PEG;

    game->move_count++;
    return SUCCESS;
}

int is_position_valid(int row,int col){
    if(row>=0 && row<BOARD_SIZE && col>=0 && col<BOARD_SIZE){
        return 1;
    }
    return 0;
}

int is_cell_empty(GameState* game,int row,int col){
    if(is_position_valid(row,col)==0){
        return 0;
    }
    return(game->board[row][col]==EMPTY);
}

int ccw(Position A,Position B,Position C){
    return (C.col - A.col)*(B.row - A.row) > (B.col - A.col)*(C.row - A.row);
}

int connections_cross(Position p1,Position p2,Position p3,Position p4){
    if ((p1.row == p3.row && p1.col == p3.col) ||
        (p1.row == p4.row && p1.col == p4.col) ||
        (p2.row == p3.row && p2.col == p3.col) ||
        (p2.row == p4.row && p2.col == p4.col)) {
        return 0;
    }

    return (ccw(p1, p3, p4)!=ccw(p2, p3, p4)) && (ccw(p1, p2, p3)!=ccw(p1, p2, p4));
}

int is_border_placement_valid(int row,int col,Player player){
    if(!is_position_valid(row,col))
        return 0; 

    if((row==0 || row==BOARD_SIZE-1) && (col==0 || col==BOARD_SIZE-1))
        return 0;  

    if(player==PLAYER_RED && (row==FIRST_ROW || row==LAST_ROW))
        return 0;
    
    if(player==PLAYER_BLACK && (col==FIRST_COL || col==LAST_COL))
        return 0;
    
    return 1;  
}

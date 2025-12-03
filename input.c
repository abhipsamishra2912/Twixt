#include<stdio.h>
#include <ctype.h>

#include"input.h"
#include"board.h"
#include"constants.h"

int get_move_from_user(int* row, int* column){
    char colChar;
    int rowNum;
    
    printf("Enter column (A-X) and row (1-24): ");
    
    if(scanf(" %c %d", &colChar, &rowNum) != 2){
        while(getchar() != '\n');
        return ERROR;
    }

    if(colChar >= 'A' && colChar <= 'X') {
        *column = colChar - 'A';
    } else if (colChar >= 'a' && colChar <= 'x') {
        *column = colChar - 'a';
    } else {
        return ERROR;
    }

    *row = rowNum - 1;

    return SUCCESS;
}

void show_turn(Player current_player){
    switch(current_player){
        case RED:{
            printf("Red's turn!\n");
            break;
        }
        case BLACK: {
            printf("It's Black's turn!\n"); 
            break;
        }
        default: printf("Unknown player!\n");
    }
}

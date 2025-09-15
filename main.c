#include "scp.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    
    int board_heights[SCP_MAX_SIZE * SCP_MAX_SIZE];
    int constraint_heights[SCP_NUM_DIRECTIONS * SCP_MAX_SIZE];
    
    struct s_board board 
        = { .heights=board_heights, .size=0 };
    struct s_constraints constraints 
        = { .heights=constraint_heights, .size=0};

    if (argc != 3) {
        printf("[ERROR] Wrong number of arguments.\n");
        return 1;
    }

    int size = atoi(argv[1]);
    if (size <= 0 || size > 9) {
        printf("[ERROR] Could not parse size.\n");
        return 1;
    }
    constraints.size = size;

    int parse_success = parse_constraints(argv[2], constraints);
    if (!parse_success) {
        printf("[ERROR] Could not parse constraints.\n");
        return 1;
    }
    
    init_board(&board, constraints.size);
    int search_success = search(board, constraints);
    if (!search_success) {
        printf("[ERROR] The constraints do not seem to have a solution.\n");
        return 1;
    }

    print_board(board);

    return 0;
}

void print_board(struct s_board board) {
    int size = board.size;
    printf("\n");
    for (int row = 0; row < size; row++) {
        printf("  ");
        for (int column = 0; column < size; column++) {
            printf("%d ", get(board, row, column));
        }
        printf("\n");
    }
    printf("\n");
}

int parse_constraints(char *str, struct s_constraints constraints) {
    int size = constraints.size;
    int i = 0;
    printf("size = %d\n", size);    
    while (isspace(str[i])) i++;
    
    for (int num = 0; num < SCP_NUM_DIRECTIONS * size; num++) {
        if (!isdigit(str[i])) return 0;
        if (str[i] - '0' > size) return 0;
        constraints.heights[num] = str[i] - '0';
        i++;
        while (isspace(str[i])) i++;
    }
}


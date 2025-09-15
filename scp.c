#include "scp.h"

int get(struct s_board board, int row, int column) {
    return board.heights[row * board.size + column];
}

void set(struct s_board board, int row, int column, int height) {
    board.heights[row * board.size + column] = height;
}

int get_constraint(struct s_constraints cons, int dir, int num) {
    return cons.heights[dir * cons.size + num];
}

int set_constraints(struct s_constraints cons, int dir, int num, int height) {
    cons.heights[dir * cons.size + num] = height;
}
 
void init_board(struct s_board *board, int size)
{
    board->size = size;
    for (int row = 0; row < size; row++) {
        for (int column = 0; column < size; column++) {
            set(*board, row, column, 0);
        }
    }
}

struct s_point get_next(struct s_board board) {
    int size = board.size;
    for (int row = 0; row < size; row++) {
        for (int column = 0; column < size; column++) {
            int height = get(board, row, column);
            if (height == 0) {
                struct s_point next = { .row=row, .column=column };
                return next;
            }
        }
    }
    return END;
}

int equals_s_point(struct s_point p, struct s_point q) {
    return p.row == q.row && p.column == q.column;
}

int search(struct s_board board, struct s_constraints constraints)
{
    int size = board.size;
    if (constraints_fail(board, constraints))
        return 0;
    struct s_point next = get_next(board);
    if (equals_s_point(next, END))
        return 1;
    for (int value = 1; value <= size; value++) {
        set(board, next.row, next.column, value);
        int success = search(board, constraints);
        if (success) return 1;
    }
    set(board, next.row, next.column, 0);
}

int constraints_fail(struct s_board board, struct s_constraints constraints) {
    
    int size = board.size;
    int count[SCP_MAX_SIZE + 1];

    // 1. There are no repeated numbers in a row
    for (int row = 0; row < size; row++) {
        for (int height = 0; height <= size; height++) { 
            count[height] = 0;
        }
        for (int column = 0; column < size; column++) {
            int height = get(board, row, column);
            count[height] += 1;
        }
        for (int height = 1; height <= size; height++) {
            if (count[height] > 1) return 1;
        }
    }

    // 2. There are no repeated numbers in a column
    for (int column = 0; column < size; column++) {
        for (int height = 0; height <= size; height++) {
            count[height] = 0;
        }
        for (int row = 0; row < size; row++) {
            int height = get(board, row, column);
            count[height] += 1;
        }
        for (int height = 1; height <= size; height++) {
            if (count[height] > 1) return 1;
        }
    }
    
    // 3. Lower bounds for SCP_LEFT constraints
    for (int row = 0; row < size; row++) {
        int constraint = get_constraint(constraints, SCP_LEFT, row);
        if (!constraint) continue; // a missing constraint is marked by a value of zero
        int shadow = 0;
        int count = 0;
        for (int column = 0; column < size; column++) {
            int height = get(board, row, column);
            if (height == 0) break;
            if (height > shadow) {
                shadow = height;
                count++;
            }
        }
        int lower_bound = count;
        if (constraint < lower_bound) return 1;
    }

    // 4. Lower bounds for SCP_RIGHT constraints
    for (int row = 0; row < size; row++) {
        int constraint = get_constraint(constraints, SCP_RIGHT, row);
        if (!constraint) continue;
        int shadow = 0;
        int count = 0;
        for (int column = size - 1; column >= 0; column--) {
            int height = get(board, row, column);
            if (height == 0) break;
            if (height > shadow) {
                shadow = height;
                count++;
            }
        }
        int lower_bound = count;
        if (constraint < lower_bound) return 1;
    }

    // 5. Lower bounds for SCP_TOP constraints
    for (int column = 0; column < size; column++) {
        int constraint = get_constraint(constraints, SCP_TOP, column);
        if (!constraint) continue;
        int shadow = 0;
        int count = 0;
        for (int row = 0; row < size; row++) {
            int height = get(board, row, column);
            if (height == 0) break;
            if (height > shadow) {
                shadow = height;
                count++;
            }
        }
        int lower_bound = count;
        if (constraint < lower_bound) return 1;
    }

    // 6. Lower bounds for SCP_BOTTOM constraints
    for (int column = 0; column < size; column++) {
        int constraint = get_constraint(constraints, SCP_BOTTOM, column);
        if (!constraint) continue;
        int shadow = 0;
        int count = 0;
        for (int row = size - 1; row >= 0; row--) {
            int height = get(board, row, column);
            if (height == 0) break;
            if (height > shadow) {
                shadow = height;
                count++;
            }
        }
        int lower_bound = count;
        if (constraint < lower_bound) return 1;
    }

    // 7. Upper bounds for SCP_LEFT constraints
    for (int row = 0; row < size; row++) {
        int constraint = get_constraint(constraints, SCP_LEFT, row);
        if (!constraint) continue;
        int shadow = 0;
        int hidden = 0;
        for (int column = 0; column < size; column++) {
            int height = get(board, row, column);
            if (height == 0) continue;
            if (height <= shadow) hidden++; else shadow = height;
        }
        int upper_bound = size - hidden;
        if (constraint > upper_bound) return 1;
    }

    // 8. Upper bounds for SCP_RIGHT constraints
    for (int row = 0; row < size; row++) {
        int constraint = get_constraint(constraints, SCP_RIGHT, row);
        if (!constraint) continue;
        int shadow = 0;
        int hidden = 0;
        for (int column = size - 1; column >= 0; column--) {
            int height = get(board, row, column);
            if (height == 0) continue;
            if (height <= shadow) hidden++; else shadow = height;
        }
        int upper_bound = size - hidden;
        if (constraint > upper_bound) return 1;
    }

    // 10. Upper bounds for SCP_TOP constraints
    for (int column = 0; column < size; column++) {
        int constraint = get_constraint(constraints, SCP_TOP, column);
        if (!constraint) continue;
        int shadow = 0;
        int hidden = 0;
        for (int row = 0; row < size; row++) {
            int height = get(board, row, column);
            if (height == 0) continue;
            if (height <= shadow) hidden++; else shadow = height;
        }
        int upper_bound = size - hidden;
        if (constraint > upper_bound) return 1;
    }

    // 11. Upper Bounds for SCP_BOTTOM constraints
    for (int column = 0; column < size; column++) {
        int constraint = get_constraint(constraints, SCP_BOTTOM, column);
        if (!constraint) continue;
        int shadow = 0;
        int hidden = 0;
        for (int row = size - 1; row >= 0; row--) {
            int height = get(board, row, column);
            if (height == 0) continue;
            if (height <= shadow) hidden++; else shadow = height;
        }
        int upper_bound = size - hidden;
        if (constraint > upper_bound) return 1;
    }

    return 0;
}

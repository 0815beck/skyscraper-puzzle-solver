#ifndef SCP_H
#define SCP_H

extern const int SCP_MAX_SIZE;
extern const int SCP_NUM_DIRECTIONS;
extern const int SCP_TOP;
extern const int SCP_BOTTOM;
extern const int SCP_LEFT;
extern const int SCP_RIGHT;

struct s_point { int row; int column; };
struct s_board { int *heights; int size; };
struct s_constraints { int *heights; int size; };
extern const struct s_point END;
int equals_s_point(struct s_point p, struct s_point q);

int get(struct s_board board, int row, int column);
void set(struct s_board board, int row, int column, int height);
int get_constraint(struct s_constraints constraints, int direction, int number);
int set_constraint(struct s_constraints constraints, int direction, int number, int height);
void init_board(struct s_board *board, int size);

int search(struct s_board board, struct s_constraints constraints);
int constraints_fail(struct s_board board, struct s_constraints constraints);
int is_leaf(struct s_board board);
struct s_point get_next(struct s_board board);

void print_board(struct s_board board);
int parse_constraints(char *str, struct s_constraints constraints);

#endif

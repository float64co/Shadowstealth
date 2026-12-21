#ifndef GAME_H
#define GAME_H

#define MAP_W 30
#define MAP_H 14
#define TURNS 40          /* 09:00 to 15:40, ten minutes a move */
#define VIEW_RANGE 9
#define GUARD_SPEED 2
#define LANTERN 2
#define LEVELS 5
#define MAX_CORNERS 8

typedef struct { int x, y; } Pos;

typedef struct {
    const char *name;
    const char *code;                       /* to resume here; "" for the first */
    const char *map[MAP_H];
    Pos route[MAX_CORNERS];
    int corners;
} Level;

void set_level(int n);                      /* counts from 0 */
const char *level_name(void);
const char *level_code(int n);
int find_level(const char *code);           /* -1 if there is no such code */
Pos start_pos(void);
int is_wall(int x, int y);
int is_exit(int x, int y);
int turn_minutes(int turn);                 /* solar time of day */
int in_shadow(int x, int y, int turn);
Pos guard_pos(int turn);
Pos guard_facing(int turn);
int guard_sees(int x, int y, int turn);     /* would a player here be caught? */

/* Try to move and end the turn: 1 moved, 0 blocked, -1 caught. */
int step(Pos *p, int dx, int dy, int turn);

#endif

/* Breadth-first search for the quickest winning moves: checks the level. */
#include <stdio.h>
#include <string.h>
#include "game.h"

static int show;

static int solve(int n)
{
    static char path[TURNS + 1][MAP_H][MAP_W][TURNS + 1];
    static char seen[TURNS + 1][MAP_H][MAP_W];
    const char *keys = " wasd";
    const int dx[] = {0, 0, -1, 0, 1}, dy[] = {0, -1, 0, 1, 0};
    Pos s;
    int t, x, y, k;

    set_level(n);
    s = start_pos();
    memset(seen, 0, sizeof seen);
    memset(path, 0, sizeof path);

    seen[0][s.y][s.x] = 1;
    for (t = 0; t < TURNS; t++)
        for (y = 0; y < MAP_H; y++)
            for (x = 0; x < MAP_W; x++) {
                if (!seen[t][y][x])
                    continue;
                for (k = 0; k < 5; k++) {
                    Pos p = {x, y};

                    if (step(&p, dx[k], dy[k], t) <= 0 || seen[t + 1][p.y][p.x])
                        continue;
                    seen[t + 1][p.y][p.x] = 1;
                    strcpy(path[t + 1][p.y][p.x], path[t][y][x]);
                    path[t + 1][p.y][p.x][t] = keys[k];
                    if (is_exit(p.x, p.y)) {
                        printf("level %d: solvable in %d moves\n", n + 1, t + 1);
                        if (show)
                            printf("  \"%s\"\n", path[t + 1][p.y][p.x]);
                        return 0;
                    }
                }
            }
    printf("level %d: no solution\n", n + 1);
    return 1;
}

/* Pass -v to print the winning moves (spoilers). */
int main(int argc, char **argv)
{
    int n, failed = 0;

    show = argc > 1 && !strcmp(argv[1], "-v");
    for (n = 0; n < LEVELS; n++)
        failed |= solve(n);
    return failed;
}

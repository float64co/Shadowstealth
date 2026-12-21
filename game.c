/* Level, sun and guard. Everything is a function of the turn number. */
#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include "game.h"

#define PI 3.14159265358979323846
#define RAD(d) ((d) * PI / 180.0)

#define LATITUDE 53.48          /* Manchester */
#define DECLINATION (-23.44)    /* winter solstice */

#include "levels.h"

static const Level *level = &levels[0];

void set_level(int n) { level = &levels[n]; }
const char *level_name(void) { return level->name; }
const char *level_code(int n) { return levels[n].code; }

int find_level(const char *code)
{
    int n, i;

    for (n = 1; n < LEVELS; n++) {
        const char *want = levels[n].code;

        for (i = 0; want[i] && toupper((unsigned char)code[i]) == want[i]; i++)
            ;
        if (!want[i] && !code[i])
            return n;
    }
    return -1;
}

Pos start_pos(void)
{
    Pos p = {0, 0};
    int x, y;

    for (y = 0; y < MAP_H; y++)
        for (x = 0; x < MAP_W; x++)
            if (level->map[y][x] == 'P') {
                p.x = x;
                p.y = y;
            }
    return p;
}

static int height(int x, int y)
{
    if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H)
        return 0;
    return level->map[y][x] >= '1' && level->map[y][x] <= '9' ? level->map[y][x] - '0' : 0;
}

int is_wall(int x, int y) { return height(x, y) > 0; }
int is_exit(int x, int y) { return level->map[y][x] == 'E'; }
int turn_minutes(int turn) { return 9 * 60 + 10 * turn; }

/* March from the cell towards the sun, looking for a wall tall enough. */
int in_shadow(int x, int y, int turn)
{
    double lat = RAD(LATITUDE), decl = RAD(DECLINATION);
    double h = RAD(15.0 * (turn_minutes(turn) / 60.0 - 12.0));
    double e = -cos(decl) * sin(h);
    double n = cos(lat) * sin(decl) - sin(lat) * cos(decl) * cos(h);
    double up = sin(lat) * sin(decl) + cos(lat) * cos(decl) * cos(h);
    double flat = hypot(e, n), d;

    if (up <= 0)
        return 1;
    for (d = 0.5; d < MAP_W; d += 0.2) {
        int cx = (int)floor(x + 0.5 + e / flat * d);
        int cy = (int)floor(y + 0.5 - n / flat * d);

        /* a height 1 wall is half a cell tall */
        if ((cx != x || cy != y) && 0.5 * height(cx, cy) > d * up / flat)
            return 1;
    }
    return 0;
}

static int sign(int v) { return (v > 0) - (v < 0); }

static void guard_at(int turn, Pos *pos, Pos *facing)
{
    const Pos *route = level->route;
    Pos p = route[0], f = {1, 0};
    int i = 1, t;

    for (t = 0; t <= GUARD_SPEED * turn; t++) {
        if (p.x == route[i].x && p.y == route[i].y)
            i = (i + 1) % level->corners;
        f.x = sign(route[i].x - p.x);
        f.y = sign(route[i].y - p.y);
        if (t < GUARD_SPEED * turn) {
            p.x += f.x;
            p.y += f.y;
        }
    }
    *pos = p;
    *facing = f;
}

Pos guard_pos(int turn)    { Pos p, f; guard_at(turn, &p, &f); return p; }
Pos guard_facing(int turn) { Pos p, f; guard_at(turn, &p, &f); return f; }

static int line_of_sight(Pos a, int x, int y)
{
    int dx = x - a.x, dy = y - a.y;
    int i, n = 4 * (abs(dx) > abs(dy) ? abs(dx) : abs(dy));

    for (i = 1; i < n; i++)
        if (is_wall((int)floor(a.x + 0.5 + (double)dx * i / n),
                    (int)floor(a.y + 0.5 + (double)dy * i / n)))
            return 0;
    return 1;
}

/*
 * The guard's lantern catches anyone close by, even in shadow. Further off
 * they only see the sunlit, in a 90 degree cone ahead.
 */
int guard_sees(int x, int y, int turn)
{
    Pos g = guard_pos(turn), f = guard_facing(turn);
    int dx = x - g.x, dy = y - g.y;
    int ahead = dx * f.x + dy * f.y;
    int side = abs(dx * f.y - dy * f.x);

    if (abs(dx) <= LANTERN && abs(dy) <= LANTERN)
        return line_of_sight(g, x, y);
    if (ahead <= 0 || side > ahead || dx * dx + dy * dy > VIEW_RANGE * VIEW_RANGE)
        return 0;
    return !in_shadow(x, y, turn) && line_of_sight(g, x, y);
}

int step(Pos *p, int dx, int dy, int turn)
{
    int x = p->x + dx, y = p->y + dy;

    if (is_wall(x, y))
        return 0;
    p->x = x;
    p->y = y;
    if (guard_sees(x, y, turn))
        return -1;
    if (is_exit(x, y))
        return 1;
    return guard_sees(x, y, turn + 1) ? -1 : 1;
}

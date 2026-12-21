/* Shadow Stealth: cross the courtyard before sunset without being seen. */
#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include "game.h"

static int tty;

static void cell(const char *colour, char ch)
{
    if (tty)
        printf("\033[%sm%c\033[0m", colour, ch);
    else
        putchar(ch);
}

static void draw(Pos p, int turn)
{
    Pos g = guard_pos(turn), f = guard_facing(turn);
    int x, y, m = turn_minutes(turn);

    if (tty)
        printf("\033[H\033[2J");
    printf("SHADOW STEALTH   %s   %02d:%02d   moves left %d\n\n",
           level_name(), m / 60, m % 60, TURNS - turn);
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            if (x == p.x && y == p.y)
                cell("1;32", '@');
            else if (x == g.x && y == g.y)
                cell("1;31", f.x > 0 ? '>' : f.x < 0 ? '<' : f.y > 0 ? 'v' : '^');
            else if (is_wall(x, y))
                cell("37", '#');
            else if (is_exit(x, y))
                cell("1;36", 'E');
            else if (guard_sees(x, y, turn))
                cell("30;41", '!');
            else if (in_shadow(x, y, turn))
                cell("34;44", ':');
            else
                cell("30;43", '.');
        }
        putchar('\n');
    }
    printf("\nmove: wasd/arrows   wait: space   quit: q\n"
           ". sunlit   : shadow   ! watched   E exit\n");
    fflush(stdout);
}

/* The next key pressed, with the arrow keys turned into wasd. */
static int read_key(void)
{
    int key = getchar(), c;

    if (key != 27)
        return key;
    c = getchar();
    if (c != '[' && c != 'O') {         /* a lone Escape */
        ungetc(c, stdin);
        return key;
    }
    do                                  /* skip any modifier digits */
        c = getchar();
    while ((c >= '0' && c <= '9') || c == ';');
    switch (c) {
    case 'A': return 'w';
    case 'B': return 's';
    case 'C': return 'd';
    case 'D': return 'a';
    default:  return key;
    }
}

/* Returns 1 for a win, -1 for a loss, 0 if the player quits. */
static int play(void)
{
    Pos p = start_pos();
    int turn = 0;

    draw(p, turn);
    for (;;) {
        int key = read_key(), dx = 0, dy = 0, moved;

        if (key == EOF || key == 'q')
            return 0;
        if (key == 'w') dy = -1;
        else if (key == 's') dy = 1;
        else if (key == 'a') dx = -1;
        else if (key == 'd') dx = 1;
        else if (key != ' ' && key != '.') continue;

        moved = step(&p, dx, dy, turn);
        if (!moved)
            continue;
        if (moved < 0) {
            draw(p, turn);
            printf("\nThe guard has seen you!\n");
            return -1;
        }
        draw(p, ++turn);
        if (is_exit(p.x, p.y)) {
            printf("\nYou slip out unseen.\n");
            return 1;
        }
        if (turn >= TURNS) {
            printf("\nThe sun sets and the gates are locked.\n");
            return -1;
        }
    }
}

int main(int argc, char **argv)
{
    struct termios saved, raw;
    int n = argc > 1 ? atoi(argv[1]) - 1 : 0, result = 0;

    if (n < 0 || n >= LEVELS) {
        fprintf(stderr, "usage: %s [LEVEL 1-%d]\n", argv[0], LEVELS);
        return 2;
    }

    tty = isatty(STDIN_FILENO) && isatty(STDOUT_FILENO);
    if (tty) {
        tcgetattr(STDIN_FILENO, &saved);
        raw = saved;
        raw.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }

    for (; n < LEVELS; n++) {
        int key;

        set_level(n);
        result = play();
        if (result <= 0 || n == LEVELS - 1)
            break;
        printf("Press any key for level %d, or q to stop.\n", n + 2);
        fflush(stdout);
        key = read_key();
        if (key == EOF || key == 'q') {
            n++;
            result = -1;
            break;
        }
    }

    if (result > 0)
        printf("You have beaten all %d levels!\n", LEVELS);
    else if (n > 0)
        printf("To start again from here: %s %d\n", argv[0], n + 1);

    if (tty)
        tcsetattr(STDIN_FILENO, TCSANOW, &saved);
    return 0;
}

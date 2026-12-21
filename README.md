# Shadow Stealth

Cross five guarded grounds on the winter solstice without being seen. The
shadows are cast by the low winter sun and move as the day goes on.

## Build and play

    make
    ./shadowstealth               # start at the beginning
    ./shadowstealth RESUME-CODE   # or carry on from a later level

`w a s d` or the arrow keys to move, space to wait, `q` to quit. Each turn is
ten minutes, starting at 09:00 (solar time). You have 40 turns to reach `E`
before the gates lock at sunset.

Winning a level takes you on to the next. If you're caught, run out of time or
quit after the first level, the game prints a resume code.

| Symbol    | Meaning                        |
|-----------|--------------------------------|
| `@`       | you                            |
| `> < ^ v` | the guard, and the way they face |
| `#`       | wall                           |
| `.`       | sunlit                         |
| `:`       | shadow                         |
| `!`       | watched: don't end up here     |
| `E`       | exit                           |

## Levels

1. **The Courtyard**: long screens and scattered blocks.
2. **The Colonnade**: rows of pillars, plenty of cover and short sight lines.
3. **The Cloisters**: a walled garden with the exit inside it.
4. **The Graveyard**: low headstones, whose shadows shrink towards midday.
5. **The Gatehouse**: three walls, each with its own way through.

Each level starts again at 09:00.

## Rules

- The guard walks a fixed loop, two cells for each move of yours.
- They see sunlit cells in a cone ahead of them, unless a wall is in the way.
- Their lantern catches you within two cells, even in shadow, unless a wall is
  in the way.
- `!` shows what they can see now. They move after you do, and the sun shifts
  too, so a `.` or `:` can be watched by the end of your turn.

## Changing the level

The maps and patrol routes are in `levels.h`. In a map, digits are walls (the
higher the digit, the longer the shadow), `P` is the start and `E` is the exit.

After editing, run `make test` to check that every level can still be won. Then
`./solve -v` prints the winning moves (spoilers).

## License

MIT, see [LICENSE](LICENSE).

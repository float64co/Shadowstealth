# Shadow Stealth

Cross three guarded grounds on the winter solstice without being seen. The shadows are
cast by the Manchester sun and move as the day goes on.

## Build and play

    make
    ./shadowstealth        # start at level 1
    ./shadowstealth 3      # or jump to a level

`w a s d` or the arrow keys to move, space to wait, `q` to quit. Each turn is ten minutes, from
09:00 (solar time). Reach `E` before the gates lock at sunset.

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

Each level starts again at 09:00.

## Rules

- The guard walks a fixed loop, two cells for each move of yours.
- They see sunlit cells in a cone ahead of them, unless a wall is in the way.
- Their lantern catches you within two cells, even in shadow.
- `!` shows what they can see now. They move after you do, so think ahead.

## Changing the level

Edit the maps and patrol routes in `levels.h`, then run `make test` to check
that every level can still be won. `./solve -v` prints the winning moves.

## License

MIT, see [LICENSE](LICENSE).

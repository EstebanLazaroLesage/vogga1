# vogga1

A chess engine in C built on bitboards, that you play against in the terminal.

It's the successor to [vogga0](https://github.com/EstebanLazaroLesage/vogga0),
my first engine, which stored the board as a `char[64]`.

**The main goal was to get better at manipulating bitboards**, not to build the
strongest engine possible. That's why I stopped once the bitboards did their
job: at equal depth, it plays at the same level as vogga0 and answers about
**4 times faster**.

```sh
make && ./vogga1 white
```

## Table of contents

- [Quick start](#quick-start)
- [What's mine and what's AI](#whats-mine-and-whats-ai)
- [Bitboards](#bitboards)
- [Design choices](#design-choices)
- [The AI](#the-ai)
- [Speed](#speed)
- [Strength](#strength)
- [Project structure](#project-structure)
- [What's missing](#whats-missing)
- [Resources](#resources)

## Quick start

You need `cc`, `make` and a terminal with UTF-8 and true-color support. It
builds on macOS only for now, because of `<libc.h>`.

```sh
git clone https://github.com/EstebanLazaroLesage/vogga1.git
cd vogga1
make
./vogga1          # asks which side you want to play
./vogga1 black    # or pick it directly
```

Type a move as its start square followed by its end square:
`e2e4`, `g1f3`. To castle, move the king two squares (`e1g1`, `e1c1`). Pawns
promote to a queen. `Ctrl-D` quits. The board is shown from your side.

## Bitboards

A chessboard has 64 squares, and a `uint64_t` has 64 bits: one bit per square,
from a1 = bit 0 to h8 = bit 63. One integer holds every white pawn, another
every black knight, and so on.

```c
typedef struct s_bitboard
{
	t_bb			pieces[NB_BB];  // one per piece type, plus all the pieces
	t_bb			occupancy[2];   // white pieces, black pieces
	int				turn;           // even: white to move
	int				en_passant;     // target square, -1 if none
	t_castle		white_castle;
	t_castle		black_castle;
}					t_bitboard;
```

Questions about the whole board become a single operation:

| Question | Operation |
|---|---|
| Is this square occupied? | `1ULL << square & pieces[BW]` |
| Where can this knight go? | `g_knight_attacks[square] & ~own_pieces` |
| What can it capture? | `g_knight_attacks[square] & enemy_pieces` |
| Move a piece | `pieces[p] ^= start_bit \| end_bit` |

To go through the pieces, take the lowest bit with `__builtin_ctzll`, then
clear it with `bb &= bb - 1`. The loop runs once per piece, not once per
square.

## Design choices

### Precomputed attacks

Knight, king and pawn attacks only depend on the square, so they are stored in
tables (`include/directions.h`). It's fast, and it removes a classic trap: a
knight on the h-file can't wrap around to the a-file, since the table simply
doesn't contain that square.

Bishops, rooks and queens depend on what stands in their way. `slide_attacks`
walks along each direction until it meets a piece or the edge of the board.

### Play the move, then look

As in vogga0, a move is legal if my king isn't attacked once it has been
played on a copy of the board. That covers pins, the king walking into check
and answering a check, without a special case. The board has no pointers, so
copying it is a single assignment.

### Legal or king-safe

- `is_legal` checks everything. It's for moves typed by the player, where
  nothing is guaranteed.
- `is_king_safe` only checks the king. The generators already know how each
  piece moves, so checking it again would be wasted time.

### One generator, two uses

The generators take a mask of allowed end squares:

- `gen_legal_moves` allows every square except those of its own pieces;
- `gen_capture` only allows the squares held by the opponent.

The quiescence search only wants captures. Before `gen_capture`, 93 % of the
moves generated there were checked, then thrown away. Filtering with a single
`&` before checking the king made the whole search 2.4 times faster.

## The AI

```
best_move ──> minimax ──> quiescence ──> eval
```

- **Minimax with alpha-beta**, 6 half-moves deep. White maximizes, black
  minimizes, and a positive score is always good for white.
- **Move ordering.** Captures first, sorted by MVV-LVA: the most valuable
  victim, then the least valuable attacker. Alpha-beta cuts much earlier.
- **Quiescence.** At depth 0, the AI keeps playing captures until the position
  is quiet, so it doesn't stop in the middle of an exchange.
- **Checkmate scoring.** `100000 + remaining depth`, to prefer the fastest
  mate.
- **Evaluation.** Material plus Tomasz Michniewski's piece-square tables.

The search depth is set by `AI_DEPTH` in `include/ai.h`.

## Speed

Time per move at depth 6, on 40 positions taken from real games, both engines
compiled with `-O2` on an Apple M2 Pro:

| Time per move | vogga0 (`char[64]`) | vogga1 (bitboards) |
|---|---:|---:|
| Average | 1.03 s | **0.27 s** |
| Median | 0.52 s | 0.14 s |
| Maximum | 5.6 s | 1.9 s |

Not all of it comes from the bitboards themselves: vogga0 has no equivalent of
`gen_capture`. Without it, vogga1 was about twice as fast as vogga0.

Move generation gives the expected number of positions from the start (perft):
4,865,609 at depth 5.

## Strength

> **Note:** these measurements were run by AI, not by me.

| Opponent | Depth | Games | W / D / L | Score |
|---|---:|---:|:---:|---:|
| Stockfish 19 at 1350 | 4 | 102 | 86 / 2 / 14 | 85 % |
| Stockfish 19 at 1650 | 6 | 96 | 65 / 14 / 17 | 75 % |
| vogga0 | 6 | 60 | 15 / 28 / 17 | 48 % |

Against Stockfish limited with `UCI_Elo` and given 50 ms per move, that's about
**1840 on Stockfish's scale** (between 1775 and 1920). This isn't a human
rating, and it can't be compared with the figure in vogga0's README: Stockfish
had 1 second per move there.

Against vogga0, the result is a tie within the margin of error. Bitboards make
the engine faster, not stronger at the same depth. All 28 draws were
repetitions, which neither engine detects.

## Project structure

```
include/              one header per module, attack tables
src/
├── main.c            entry point, side selection
├── board/            starting position, playing a move
├── rules/            legality, check, attacked squares, generation, mate
│   └── moves/        movement rules for each piece
├── ai/               best move, minimax, quiescence, evaluation
└── display/          terminal rendering, player input, game loop
```

## What's missing

- **Draws** by repetition, the fifty-move rule and insufficient material.
- **Choosing the promotion piece**, instead of always getting a queen.
- **A time limit** with iterative deepening: some moves still take several
  seconds.
- **A transposition table**, to avoid searching the same position twice.
- **An endgame king**: its table is written, but the evaluation doesn't use it
  yet.
- **Magic bitboards**, to replace the loops of `slide_attacks` with a table
  lookup.

## Resources

- [Chess Programming Wiki](https://www.chessprogramming.org): the reference
  for everything about chess engines
- [Bitboards](https://www.chessprogramming.org/Bitboards)
- [Alpha-Beta](https://www.chessprogramming.org/Alpha-Beta) and
  [Quiescence Search](https://www.chessprogramming.org/Quiescence_Search)
- [Simplified Evaluation Function](https://www.chessprogramming.org/Simplified_Evaluation_Function):
  the piece-square tables used in `include/ai.h`
- [Perft](https://www.chessprogramming.org/Perft): checking move generation by
  counting positions

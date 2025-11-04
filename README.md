# BlackJack

A command-line BlackJack game written in C with support for both Player vs Environment (PvE) and Player vs Player (PvP) modes.

## Features

- **Two Game Modes:**
  - PvE: Play against a computer opponent with intelligent decision-making
  - PvP: Play against another human player
- **Standard BlackJack Rules:**
  - Goal: Get as close to 21 without going over
  - Aces can count as 1 or 11 (automatically optimized)
  - Face cards (J, Q, K) count as 10
- **Smart Computer AI:** Uses probabilistic decision-making based on current score

## Requirements

- GCC compiler or any C compiler
- macOS, Linux, or Windows with appropriate C development tools

## Compilation

```bash
gcc BlackJack.c -o BlackJack
```

## How to Run

```bash
./BlackJack
```

## Gameplay

1. Choose your game mode:
   - Enter `1` for Player vs Environment (Computer)
   - Enter `2` for Player vs Player

2. Enter player name(s)

3. Each player starts with 2 cards

4. On your turn, choose:
   - `1` to Hit (draw another card)
   - `2` to Stand (keep your current hand)

5. Win conditions:
   - Get exactly 21 (BlackJack!)
   - Have a higher score than your opponent without going over 21
   - Your opponent goes over 21 (bust)

## Game Rules

- Players take turns drawing cards
- If your score exceeds 21, you lose (bust)
- If you reach exactly 21, you automatically stand
- When both players stand, the highest score wins
- Equal scores result in a draw

## License

This project is open source and available for educational purposes.

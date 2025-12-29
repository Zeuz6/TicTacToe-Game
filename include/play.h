#ifndef TICTACTOE_PLAY_H
#define TICTACTOE_PLAY_H

#include "raylib.h"
#include <deque>
#include <utility>

/**
 * Manages Tic-Tac-Toe gameplay state and input handling for all supported modes.
 *
 * Board encoding:
 * - 0 = empty
 * - 1 = X
 * - 2 = O
 *
 * Edge cases:
 * - Input is ignored when the game is over.
 * - Clicks outside the board are ignored.
 */
class Play {
private:
    static const int BOARD_SIZE = 3;     ///< Size of the square game board (3x3).
    static const int MAX_SYMBOLS = 3;    ///< Max symbols per player in FORGET/RANDOM modes.

    int board[BOARD_SIZE][BOARD_SIZE];   ///< Board cells (0 empty, 1 X, 2 O).
    bool playerXTurn;                    ///< True when it's X's turn; false for O.
    bool gameOver;                       ///< True when the round ended (win or tie).
    int winner;                          ///< 0 none yet, 1 X won, 2 O won, 3 tie.

    enum Mode { NORMAL, FORGET, RANDOM };///< Supported rule-sets for placing/removing symbols.
    Mode mode;                           ///< Current active game mode.

    std::deque<std::pair<int, int> > xPositions; ///< Tracks X move order (FORGET/RANDOM).
    std::deque<std::pair<int, int> > oPositions; ///< Tracks O move order (FORGET/RANDOM).

    /**
 * Checks rows, columns, and diagonals for a win and sets gameOver/winner accordingly.
 *
 * Edge cases:
 * - If no winner is found and the board is full, marks the game as a tie (winner = 3).
 */
    void CheckWinner();

    /**
 * Returns true if every cell in the board is non-zero.
 *
 * Edge cases:
 * - A full board with no winner is considered a tie by CheckWinner().
 */
    bool IsBoardFull();

    /**
 * Resets the board and all round state (turn, winner, queues).
 *
 * Edge cases:
 * - Also clears placement history used by FORGET/RANDOM modes.
 */
    void ResetGame();

    /**
 * Removes the oldest symbol for the given player from both the board and its tracking deque.
 *
 * @param isX true to remove an X move, false to remove an O move
 *
 * Edge cases:
 * - If the player's deque is empty, nothing happens.
 */
    void RemoveOldestSymbol(bool isX);

    /**
 * Handles click-to-place behavior for NORMAL mode (no automatic removals).
 *
 * Edge cases:
 * - Ignores clicks when gameOver is true.
 * - Ignores clicks outside the board or on occupied cells.
 */
    void HandleInputNormal();

    /**
 * Handles click-to-place behavior for FORGET mode.
 * When a player already has MAX_SYMBOLS on the board, their oldest symbol is removed.
 */
    void HandleInputForget();

    /**
 * Handles click-to-place behavior for RANDOM mode.
 * When a player exceeds MAX_SYMBOLS, a random one of their symbols is removed.
 */
    void HandleInputRandom();

public:
    /**
 * Constructs a new game in NORMAL mode and initializes round state.
 */
    Play();

    /**
 * Main input dispatcher:
 * - SPACE resets the round
 * - T toggles between NORMAL/FORGET/RANDOM and resets
 * - Mouse input places symbols according to current mode
 */
    void HandleInput();

    /**
 * Updates game state each frame (e.g., runs winner checks after input).
 */
    void Update();

    /**
 * @return true if the round has ended (win or tie).
 */
    bool IsGameOver() const { return gameOver; }

    /**
 * @return 0 none, 1 X won, 2 O won, 3 tie.
 */
    int GetWinner() const { return winner; }

    /**
 * Gets the board value for a cell.
 *
 * Edge cases:
 * - Caller must provide valid indices (0..BOARD_SIZE-1).
 */
    int GetBoardValue(int row, int col) const { return board[row][col]; }

    /**
 * @return true if it's X's turn, false if it's O's turn.
 */
    bool IsPlayerXTurn() const { return playerXTurn; }

    /**
 * Cycles the game mode (NORMAL -> FORGET -> RANDOM -> NORMAL) and resets the round.
 */
    void ToggleMode() { mode = static_cast<Mode>((mode + 1) % 3); ResetGame(); }

    /**
 * @return true if current mode is FORGET.
 */
    bool IsForgetMode() const { return mode == FORGET; }

    /**
 * @return true if current mode is RANDOM.
 */
    bool IsRandomMode() const { return mode == RANDOM; }

    /**
 * @return true if current mode is NORMAL.
 */
    bool IsNormalMode() const { return mode == NORMAL; }
};

#endif //TICTACTOE_PLAY_H

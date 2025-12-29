#include "../include/play.h"
#include "raylib.h"
#include <cstdlib> // TODO: Explain?

// TODO: Explain?
Play::Play() : mode(NORMAL) {
    ResetGame();  // TODO: Explain?
}

// TODO: Explain?
void Play::ResetGame() {
    // TODO: Explain below
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;  // TODO: Explain?
        }
    }

    playerXTurn = true;     // TODO: Explain?
    gameOver = false;       // TODO: Explain?
    winner = 0;             // TODO: Explain?

    xPositions.clear();     // TODO: Explain?
    oPositions.clear();     // TODO: Explain?
}

// TODO: Explain?
void Play::Update() {
    HandleInput();          // TODO: Explain?

    // TODO: Explain?
    if (!gameOver) {
        CheckWinner();      // TODO: Explain?
    }
}

// TODO: Implement logic to remove the oldest symbol from the board and tracking deque.
void Play::RemoveOldestSymbol(bool isX) {
    // TODO: Explain?
    std::deque<std::pair<int, int>> &positions = isX ? xPositions : oPositions;

    // TODO: Explain?
    if (positions.empty()) {
        return;
    }

    // TODO: Explain?
    std::pair<int, int> oldest = positions.front();

    // TODO: Explain?
    positions.pop_front();

    // TODO: Explain?
    int row = oldest.first;
    int col = oldest.second;

    // TODO: Explain?
    if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
        board[row][col] = 0; // TODO: Explain?
    }
}

// TODO: Explain?
void Play::HandleInput() {
    // TODO: Explain?
    if (IsKeyPressed(KEY_SPACE)) {
        ResetGame();  // TODO: Explain?
        return;
    }

    // TODO: Explain?
    if (IsKeyPressed(KEY_T)) {
        ToggleMode();  // TODO: Explain?
        return;
    }

    // TODO: Explain below
    if (IsNormalMode()) {
        HandleInputNormal();
    } else if (IsForgetMode()) {
        HandleInputForget();
    } else if (IsRandomMode()) {
        HandleInputRandom();
    }
}

// TODO: Explain?
void Play::HandleInputNormal() {
    // TODO: Explain?
    if (!gameOver && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Vector2 mousePos = GetMousePosition();  // TODO: Explain?

        // TODO: Explain below
        int row = (mousePos.y - 50) / 100;
        int col = (mousePos.x - 50) / 100;

        // TODO: Explain below
        if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == 0) {
            board[row][col] = playerXTurn ? 1 : 2;  // TODO: Explain?
            playerXTurn = !playerXTurn;             // TODO: Explain?
        }
    }
}

// TODO: Implement FORGET mode logic:
void Play::HandleInputForget() {
    // TODO: Explain?
    if (!gameOver && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Vector2 mousePos = GetMousePosition(); // TODO: Explain?

        // TODO: Explain below
        int row = (mousePos.y - 50) / 100;
        int col = (mousePos.x - 50) / 100;

        // TODO: Explain below
        if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == 0) {
            bool isX = playerXTurn; // TODO: Explain?
            std::deque<std::pair<int, int>> &positions = isX ? xPositions : oPositions; // TODO: Explain?

            // TODO: Explain?
            if ((int)positions.size() >= MAX_SYMBOLS) {
                RemoveOldestSymbol(isX); // TODO: Explain?
            }

            board[row][col] = isX ? 1 : 2; // TODO: Explain?
            positions.push_back({row, col}); // TODO: Explain?
            playerXTurn = !playerXTurn; // TODO: Explain?
        }
    }
}



// TODO: Implement RANDOM mode logic:
void Play::HandleInputRandom() {
    // TODO: Explain?
    if (!gameOver && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Vector2 mousePos = GetMousePosition(); // TODO: Explain?

        // TODO: Explain below
        int row = (mousePos.y - 50) / 100;
        int col = (mousePos.x - 50) / 100;

        // TODO: Explain below
        if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == 0) {
            bool isX = playerXTurn; // TODO: Explain?
            std::deque<std::pair<int, int>> &positions = isX ? xPositions : oPositions; // TODO: Explain?

            board[row][col] = isX ? 1 : 2; // TODO: Explain?
            positions.push_back({row, col}); // TODO: Explain?

            // TODO: Explain below
            if ((int)positions.size() > MAX_SYMBOLS) {
                int randomIndex = GetRandomValue(0, (int)positions.size() - 1); // TODO: Explain?
                std::pair<int, int> victim = positions[randomIndex]; // TODO: Explain?

                int victimRow = victim.first; // TODO: Explain?
                int victimCol = victim.second; // TODO: Explain?

                // TODO: Explain?
                if (victimRow >= 0 && victimRow < BOARD_SIZE && victimCol >= 0 && victimCol < BOARD_SIZE) {
                    board[victimRow][victimCol] = 0; // TODO: Explain?
                }

                positions.erase(positions.begin() + randomIndex); // TODO: Explain?
            }

            playerXTurn = !playerXTurn; // TODO: Explain?
        }
    }
}



// TODO: Explain?
void Play::CheckWinner() {
    // TODO: Explain below
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != 0 &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2]) {
            gameOver = true;
            winner = board[i][0];
            return;
        }
    }

    // TODO: Explain below
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] != 0 &&
            board[0][i] == board[1][i] &&
            board[1][i] == board[2][i]) {
            gameOver = true;
            winner = board[0][i];
            return;
        }
    }

    // TODO: Explain?
    if (board[0][0] != 0 &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2]) {
        gameOver = true;
        winner = board[0][0];
        return;
    }

    // TODO: Explain?
    if (board[0][2] != 0 &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0]) {
        gameOver = true;
        winner = board[0][2];
        return;
    }

    // TODO: Explain?
    if (IsBoardFull()) {
        gameOver = true;
        winner = 3;
    }
}

// TODO: Explain?
bool Play::IsBoardFull() {
    // TODO: Explain below
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) return false;
        }
    }
    return true;
}

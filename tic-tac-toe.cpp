#include <bits/stdc++.h>
using namespace std;

#define PLAYER 'O'  // Human
#define AI 'X'      // Computer

// Print the board
void printBoard(char board[3][3]) {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << " " << board[i][j];
            if (j < 2) cout << " |";
        }
        cout << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

// Check if moves left
bool isMovesLeft(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == '_') return true;
    return false;
}

// Evaluate the board
int evaluate(char b[3][3]) {
    for (int row = 0; row < 3; row++) {
        if (b[row][0] == b[row][1] && b[row][1] == b[row][2]) {
            if (b[row][0] == AI) return +10;
            else if (b[row][0] == PLAYER) return -10;
        }
    }
    for (int col = 0; col < 3; col++) {
        if (b[0][col] == b[1][col] && b[1][col] == b[2][col]) {
            if (b[0][col] == AI) return +10;
            else if (b[0][col] == PLAYER) return -10;
        }
    }
    if (b[0][0] == b[1][1] && b[1][1] == b[2][2]) {
        if (b[0][0] == AI) return +10;
        else if (b[0][0] == PLAYER) return -10;
    }
    if (b[0][2] == b[1][1] && b[1][1] == b[2][0]) {
        if (b[0][2] == AI) return +10;
        else if (b[0][2] == PLAYER) return -10;
    }
    return 0;
}

// Minimax
int minimax(char board[3][3], int depth, bool isMax) {
    int score = evaluate(board);
    if (score == 10) return score - depth;
    if (score == -10) return score + depth;
    if (!isMovesLeft(board)) return 0;

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == '_') {
                    board[i][j] = AI;
                    best = max(best, minimax(board, depth + 1, !isMax));
                    board[i][j] = '_';
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == '_') {
                    board[i][j] = PLAYER;
                    best = min(best, minimax(board, depth + 1, !isMax));
                    board[i][j] = '_';
                }
            }
        }
        return best;
    }
}

// Find best move for AI
pair<int,int> findBestMove(char board[3][3]) {
    int bestVal = -1000;
    pair<int,int> bestMove = {-1, -1};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '_') {
                board[i][j] = AI;
                int moveVal = minimax(board, 0, false);
                board[i][j] = '_';

                if (moveVal > bestVal) {
                    bestMove = {i, j};
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

// Check if someone won
bool gameOver(char board[3][3]) {
    int score = evaluate(board);
    if (score == 10) {
        cout << "AI Wins! 🎉\n";
        return true;
    }
    if (score == -10) {
        cout << "You Win! 🎉\n";
        return true;
    }
    if (!isMovesLeft(board)) {
        cout << "It's a Draw! 🤝\n";
        return true;
    }
    return false;
}

// Main game
int main() {
    char board[3][3] = {
        { '_', '_', '_' },
        { '_', '_', '_' },
        { '_', '_', '_' }
    };

    cout << "Welcome to Tic-Tac-Toe vs AI!\n";
    cout << "You are O, AI is X.\n";
    printBoard(board);

    while (true) {
        // Human turn
        int r, c;
        cout << "Enter your move (row[0-2] col[0-2]): ";
        cin >> r >> c;
        if (r < 0 || r > 2 || c < 0 || c > 2 || board[r][c] != '_') {
            cout << "Invalid move, try again.\n";
            continue;
        }
        board[r][c] = PLAYER;
        printBoard(board);
        if (gameOver(board)) break;

        // AI turn
        cout << "AI is thinking...\n";
        pair<int,int> bestMove = findBestMove(board);
        board[bestMove.first][bestMove.second] = AI;
        printBoard(board);
        if (gameOver(board)) break;
    }

    return 0;
}

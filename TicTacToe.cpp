#include <iostream>
#include <vector>
#include <limits>
#include <string>
#include <algorithm>

using namespace std;

const char PLAYER_X = 'X';
const char PLAYER_O = 'O';
const char EMPTY = '.';

struct Move {
    int row;
    int col;
    int priority;
};

struct Result {
    int score;
    Move bestMove;
    long long nodesVisited;
};

class TicTacToe {
private:
    vector<vector<char>> board;

    int evaluate() const {
        for (int row = 0; row < 3; row++) {
            if (board[row][0] == board[row][1] && board[row][1] == board[row][2]) {
                if (board[row][0] == PLAYER_X) return 10;
                if (board[row][0] == PLAYER_O) return -10;
            }
        }

        for (int col = 0; col < 3; col++) {
            if (board[0][col] == board[1][col] && board[1][col] == board[2][col]) {
                if (board[0][col] == PLAYER_X) return 10;
                if (board[0][col] == PLAYER_O) return -10;
            }
        }

        if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
            if (board[0][0] == PLAYER_X) return 10;
            if (board[0][0] == PLAYER_O) return -10;
        }

        if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
            if (board[0][2] == PLAYER_X) return 10;
            if (board[0][2] == PLAYER_O) return -10;
        }

        return 0;
    }

    vector<Move> getSmartMoves(bool isMax) const {
        vector<Move> moves;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    vector<vector<char>> tempBoard = board;
                    tempBoard[i][j] = isMax ? PLAYER_X : PLAYER_O;

                    Move move;
                    move.row = i;
                    move.col = j;

                    TicTacToe tempGame;
                    tempGame.setBoard(tempBoard);

                    if (tempGame.evaluate() == (isMax ? 10 : -10)) {
                        move.priority = 100;
                    } else {
                        tempBoard[i][j] = isMax ? PLAYER_O : PLAYER_X;
                        tempGame.setBoard(tempBoard);

                        if (tempGame.evaluate() == (isMax ? -10 : 10)) {
                            move.priority = 50;
                        } else {
                            if (i == 1 && j == 1) {
                                move.priority = 30;
                            } else if ((i == 0 && j == 0) || (i == 0 && j == 2) ||
                                     (i == 2 && j == 0) || (i == 2 && j == 2)) {
                                move.priority = 20;
                            } else {
                                move.priority = 10;
                            }
                        }
                    }

                    moves.push_back(move);
                }
            }
        }

        sort(moves.begin(), moves.end(), [](const Move& a, const Move& b) {
            return a.priority > b.priority;
        });

        return moves;
    }

    int minimax(int depth, bool isMax, long long& nodesCount) {
        nodesCount++;

        int score = evaluate();

        if (score == 10) return score - depth;
        if (score == -10) return score + depth;
        if (!isMovesLeft()) return 0;

        if (isMax) {
            int best = numeric_limits<int>::min();
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (board[i][j] == EMPTY) {
                        board[i][j] = PLAYER_X;
                        best = max(best, minimax(depth + 1, false, nodesCount));
                        board[i][j] = EMPTY;
                    }
                }
            }
            return best;
        } else {
            int best = numeric_limits<int>::max();
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (board[i][j] == EMPTY) {
                        board[i][j] = PLAYER_O;
                        best = min(best, minimax(depth + 1, true, nodesCount));
                        board[i][j] = EMPTY;
                    }
                }
            }
            return best;
        }
    }

    int alphabeta(int depth, bool isMax, int alpha, int beta, long long& nodesCount) {
        nodesCount++;

        int score = evaluate();

        if (score == 10) return score - depth;
        if (score == -10) return score + depth;
        if (!isMovesLeft()) return 0;

        if (isMax) {
            int best = numeric_limits<int>::min();
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (board[i][j] == EMPTY) {
                        board[i][j] = PLAYER_X;
                        best = max(best, alphabeta(depth + 1, false, alpha, beta, nodesCount));
                        board[i][j] = EMPTY;
                        alpha = max(alpha, best);
                        if (beta <= alpha) return best;
                    }
                }
            }
            return best;
        } else {
            int best = numeric_limits<int>::max();
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (board[i][j] == EMPTY) {
                        board[i][j] = PLAYER_O;
                        best = min(best, alphabeta(depth + 1, true, alpha, beta, nodesCount));
                        board[i][j] = EMPTY;
                        beta = min(beta, best);
                        if (beta <= alpha) return best;
                    }
                }
            }
            return best;
        }
    }

    int alphabetaSmart(int depth, bool isMax, int alpha, int beta, long long& nodesCount) {
        nodesCount++;

        int score = evaluate();

        if (score == 10) return score - depth;
        if (score == -10) return score + depth;
        if (!isMovesLeft()) return 0;

        vector<Move> moves = getSmartMoves(isMax);

        if (isMax) {
            int best = numeric_limits<int>::min();
            for (const Move& move : moves) {
                board[move.row][move.col] = PLAYER_X;
                int val = alphabetaSmart(depth + 1, false, alpha, beta, nodesCount);
                board[move.row][move.col] = EMPTY;

                best = max(best, val);
                alpha = max(alpha, best);
                if (beta <= alpha) return best;
            }
            return best;
        } else {
            int best = numeric_limits<int>::max();
            for (const Move& move : moves) {
                board[move.row][move.col] = PLAYER_O;
                int val = alphabetaSmart(depth + 1, true, alpha, beta, nodesCount);
                board[move.row][move.col] = EMPTY;

                best = min(best, val);
                beta = min(beta, best);
                if (beta <= alpha) return best;
            }
            return best;
        }
    }

public:
    TicTacToe() : board(3, vector<char>(3, EMPTY)) {}

    void setBoard(const vector<vector<char>>& newBoard) {
        board = newBoard;
    }

    void printBoard() const {
        cout << "\n  0 1 2\n";
        for (int i = 0; i < 3; i++) {
            cout << i << " ";
            for (int j = 0; j < 3; j++) {
                cout << board[i][j] << " ";
            }
            cout << "\n";
        }
    }

    bool isMovesLeft() const {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) return true;
            }
        }
        return false;
    }

    Result findBestMoveMinimax(bool isMaxPlayer) {
        Result result;
        result.nodesVisited = 0;
        result.bestMove = {-1, -1};

        int bestVal = isMaxPlayer ? numeric_limits<int>::min() : numeric_limits<int>::max();

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = isMaxPlayer ? PLAYER_X : PLAYER_O;
                    int moveVal = minimax(0, !isMaxPlayer, result.nodesVisited);
                    board[i][j] = EMPTY;

                    if (isMaxPlayer && moveVal > bestVal) {
                        bestVal = moveVal;
                        result.bestMove = {i, j};
                    } else if (!isMaxPlayer && moveVal < bestVal) {
                        bestVal = moveVal;
                        result.bestMove = {i, j};
                    }
                }
            }
        }

        result.score = bestVal;
        return result;
    }

    Result findBestMoveAlphaBeta(bool isMaxPlayer) {
        Result result;
        result.nodesVisited = 0;
        result.bestMove = {-1, -1};

        int bestVal = isMaxPlayer ? numeric_limits<int>::min() : numeric_limits<int>::max();
        int alpha = numeric_limits<int>::min();
        int beta = numeric_limits<int>::max();

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = isMaxPlayer ? PLAYER_X : PLAYER_O;
                    int moveVal = alphabeta(0, !isMaxPlayer, alpha, beta, result.nodesVisited);
                    board[i][j] = EMPTY;

                    if (isMaxPlayer) {
                        if (moveVal > bestVal) {
                            bestVal = moveVal;
                            result.bestMove = {i, j};
                        }
                        alpha = max(alpha, bestVal);
                    } else {
                        if (moveVal < bestVal) {
                            bestVal = moveVal;
                            result.bestMove = {i, j};
                        }
                        beta = min(beta, bestVal);
                    }
                }
            }
        }

        result.score = bestVal;
        return result;
    }

    Result findBestMoveAlphaBetaSmart(bool isMaxPlayer) {
        Result result;
        result.nodesVisited = 0;
        result.bestMove = {-1, -1};

        int bestVal = isMaxPlayer ? numeric_limits<int>::min() : numeric_limits<int>::max();
        int alpha = numeric_limits<int>::min();
        int beta = numeric_limits<int>::max();

        vector<Move> moves = getSmartMoves(isMaxPlayer);

        for (const Move& move : moves) {
            board[move.row][move.col] = isMaxPlayer ? PLAYER_X : PLAYER_O;
            int moveVal = alphabetaSmart(0, !isMaxPlayer, alpha, beta, result.nodesVisited);
            board[move.row][move.col] = EMPTY;

            if (isMaxPlayer) {
                if (moveVal > bestVal) {
                    bestVal = moveVal;
                    result.bestMove = move;
                }
                alpha = max(alpha, bestVal);
            } else {
                if (moveVal < bestVal) {
                    bestVal = moveVal;
                    result.bestMove = move;
                }
                beta = min(beta, bestVal);
            }
        }

        result.score = bestVal;
        return result;
    }

    bool isValidPosition() const {
        int xCount = 0, oCount = 0;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == PLAYER_X) xCount++;
                if (board[i][j] == PLAYER_O) oCount++;
            }
        }

        if (xCount < oCount || xCount > oCount + 1) return false;

        int score = evaluate();
        if (score == 10 && xCount == oCount) return false;
        if (score == -10 && xCount > oCount) return false;

        return true;
    }

    char getCurrentPlayer() const {
        int xCount = 0, oCount = 0;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == PLAYER_X) xCount++;
                if (board[i][j] == PLAYER_O) oCount++;
            }
        }
        return (xCount == oCount) ? PLAYER_X : PLAYER_O;
    }

    bool isGameOver() const {
        return evaluate() != 0 || !isMovesLeft();
    }
};

int main() {
    TicTacToe game;
    vector<vector<char>> board(3, vector<char>(3));

    cout << "Tic-Tac-Toe: Three Algorithm Comparison\n\n";
    cout << "Enter board position (3 rows, use X, O, or . for empty):\n";
    cout << "Example:\n";
    cout << "X.O\n";
    cout << ".X.\n";
    cout << "O..\n\n";

    for (int i = 0; i < 3; i++) {
        string row;
        cout << "Row " << i << ": ";
        cin >> row;

        if (row.length() != 3) {
            cout << "Error: Each row must have exactly 3 characters.\n";
            return 1;
        }

        for (int j = 0; j < 3; j++) {
            char c = toupper(row[j]);
            if (c == 'X' || c == 'O' || c == '.') {
                board[i][j] = c;
            } else {
                cout << "Error: Invalid character. Use X, O, or .\n";
                return 1;
            }
        }
    }

    game.setBoard(board);

    if (!game.isValidPosition()) {
        cout << "Error: Invalid game position.\n";
        return 1;
    }

    cout << "\nCurrent board:";
    game.printBoard();

    if (game.isGameOver()) {
        cout << "Game is already over!\n";
        return 0;
    }

    char currentPlayer = game.getCurrentPlayer();
    bool isMaxPlayer = (currentPlayer == PLAYER_X);

    cout << "Current player: " << currentPlayer << "\n\n";

    cout << "1. MINIMAX\n";
    Result minimaxResult = game.findBestMoveMinimax(isMaxPlayer);
    cout << "Best move: (" << minimaxResult.bestMove.row << ", " << minimaxResult.bestMove.col << ")\n";
    cout << "Score: " << minimaxResult.score << "\n";
    cout << "Nodes: " << minimaxResult.nodesVisited << "\n\n";

    cout << "2. ALPHA-BETA\n";
    Result alphaBetaResult = game.findBestMoveAlphaBeta(isMaxPlayer);
    cout << "Best move: (" << alphaBetaResult.bestMove.row << ", " << alphaBetaResult.bestMove.col << ")\n";
    cout << "Score: " << alphaBetaResult.score << "\n";
    cout << "Nodes: " << alphaBetaResult.nodesVisited << "\n\n";

    cout << "3. ALPHA-BETA WITH HEURISTICS\n";
    Result smartResult = game.findBestMoveAlphaBetaSmart(isMaxPlayer);
    cout << "Best move: (" << smartResult.bestMove.row << ", " << smartResult.bestMove.col << ")\n";
    cout << "Score: " << smartResult.score << "\n";
    cout << "Nodes: " << smartResult.nodesVisited << "\n\n";

    cout << "COMPARISON\n";
    cout << "Algorithm              Nodes     Speedup\n";
    cout << "---------------------------------------\n";

    double speedupAB = (double)minimaxResult.nodesVisited / alphaBetaResult.nodesVisited;
    double speedupSmart = (double)minimaxResult.nodesVisited / smartResult.nodesVisited;

    cout << "Minimax:               " << minimaxResult.nodesVisited << "    1.0x\n";
    cout << "Alpha-Beta:            " << alphaBetaResult.nodesVisited << "    " << speedupAB << "x\n";
    cout << "Alpha-Beta (heuristic):" << smartResult.nodesVisited << "    " << speedupSmart << "x\n\n";

    cout << "EFFICIENCY\n";
    long long savedBasic = minimaxResult.nodesVisited - alphaBetaResult.nodesVisited;
    long long savedSmart = minimaxResult.nodesVisited - smartResult.nodesVisited;

    double percentSavedBasic = (double)savedBasic / minimaxResult.nodesVisited * 100.0;
    double percentSavedSmart = (double)savedSmart / minimaxResult.nodesVisited * 100.0;

    cout << "Alpha-Beta saves:      " << savedBasic << " nodes (" << percentSavedBasic << "%)\n";
    cout << "Heuristic saves:       " << savedSmart << " nodes (" << percentSavedSmart << "%)\n\n";

    bool movesEqual = (minimaxResult.bestMove.row == alphaBetaResult.bestMove.row &&
                      minimaxResult.bestMove.col == alphaBetaResult.bestMove.col &&
                      minimaxResult.bestMove.row == smartResult.bestMove.row &&
                      minimaxResult.bestMove.col == smartResult.bestMove.col);

    cout << "CORRECTNESS CHECK\n";
    if (movesEqual) {
        cout << "All algorithms found the same best move.\n";
        cout << "Move: (" << minimaxResult.bestMove.row << ", " << minimaxResult.bestMove.col << ")\n";
    } else {
        cout << "Algorithms found different moves:\n";
        cout << "Minimax: (" << minimaxResult.bestMove.row << ", " << minimaxResult.bestMove.col << ")\n";
        cout << "Alpha-Beta: (" << alphaBetaResult.bestMove.row << ", " << alphaBetaResult.bestMove.col << ")\n";
        cout << "Heuristic: (" << smartResult.bestMove.row << ", " << smartResult.bestMove.col << ")\n";
    }

    return 0;
}

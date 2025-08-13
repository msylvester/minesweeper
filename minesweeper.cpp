#include <iostream>
#include <vector>
#include <random>
#include <ctime>
#include <iomanip>
#include <cstring>

class Minesweeper {
private:
    int rows, cols, mines;
    std::vector<std::vector<int>> board;
    std::vector<std::vector<bool>> revealed;
    std::vector<std::vector<bool>> flagged;
    bool gameOver;
    bool gameWon;
    char playerName[16];

public:
    Minesweeper(int r, int c, int m) : rows(r), cols(c), mines(m), gameOver(false), gameWon(false) {
        board.resize(rows, std::vector<int>(cols, 0));
        revealed.resize(rows, std::vector<bool>(cols, false));
        flagged.resize(rows, std::vector<bool>(cols, false));
        initializeBoard();
    }

    void initializeBoard() {
        std::srand(std::time(nullptr));
        
        int minesPlaced = 0;
        while (minesPlaced < mines) {
            int r = std::rand() % rows;
            int c = std::rand() % cols;
            
            if (board[r][c] != -1) {
                board[r][c] = -1;
                minesPlaced++;
                
                for (int dr = -1; dr <= 1; dr++) {
                    for (int dc = -1; dc <= 1; dc++) {
                        int nr = r + dr;
                        int nc = c + dc;
                        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && board[nr][nc] != -1) {
                            board[nr][nc]++;
                        }
                    }
                }
            }
        }
    }

    void displayBoard() {
        std::cout << "\n   ";
        for (int c = 0; c < cols; c++) {
            std::cout << std::setw(3) << c;
        }
        std::cout << "\n";
        
        for (int r = 0; r < rows; r++) {
            std::cout << std::setw(2) << r << " ";
            for (int c = 0; c < cols; c++) {
                if (flagged[r][c]) {
                    std::cout << " F ";
                } else if (!revealed[r][c]) {
                    std::cout << " . ";
                } else if (board[r][c] == -1) {
                    std::cout << " * ";
                } else if (board[r][c] == 0) {
                    std::cout << "   ";
                } else {
                    std::cout << " " << board[r][c] << " ";
                }
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }

    void revealCell(int r, int c) {
        if (r < 0 || r >= rows || c < 0 || c >= cols || revealed[r][c] || flagged[r][c]) {
            return;
        }
        
        revealed[r][c] = true;
        
        if (board[r][c] == -1) {
            gameOver = true;
            std::cout << "BOOM! You hit a mine!\n";
            revealAllMines();
            return;
        }
        
        if (board[r][c] == 0) {
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    revealCell(r + dr, c + dc);
                }
            }
        }
        
        checkWin();
    }

    void toggleFlag(int r, int c) {
        if (r >= 0 && r < rows && c >= 0 && c < cols && !revealed[r][c]) {
            flagged[r][c] = !flagged[r][c];
        }
    }

    void revealAllMines() {
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (board[r][c] == -1) {
                    revealed[r][c] = true;
                }
            }
        }
    }

    void checkWin() {
        int revealedCount = 0;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (revealed[r][c]) {
                    revealedCount++;
                }
            }
        }
        
        if (revealedCount == (rows * cols - mines)) {
            gameWon = true;
            std::cout << "Congratulations " << playerName << "! You won!\n";
        }
    }

    void getPlayerName() {
        char buffer[256];
        std::cout << "Enter your name: ";
        std::cin.getline(buffer, sizeof(buffer));
        strcpy(playerName, buffer);
    }

    bool isGameOver() { return gameOver || gameWon; }
    
    void playGame() {
        getPlayerName();
        std::cout << "Welcome to Minesweeper, " << playerName << "!\n";
        std::cout << "Commands:\n";
        std::cout << "r <row> <col> - reveal cell\n";
        std::cout << "f <row> <col> - toggle flag\n";
        std::cout << "q - quit\n\n";
        
        while (!isGameOver()) {
            displayBoard();
            
            char command;
            std::cout << "Enter command: ";
            std::cin >> command;
            
            if (command == 'q') {
                break;
            } else if (command == 'r') {
                int r, c;
                std::cin >> r >> c;
                revealCell(r, c);
            } else if (command == 'f') {
                int r, c;
                std::cin >> r >> c;
                toggleFlag(r, c);
            } else {
                std::cout << "Invalid command!\n";
            }
        }
        
        if (!gameWon && gameOver) {
            displayBoard();
            std::cout << "Game Over!\n";
        }
    }
};

int main() {
    std::cout << "Minesweeper v1.0\n";
    std::cout << "=================\n\n";
    
    int rows, cols, mines;
    std::cout << "Enter board dimensions (rows cols): ";
    std::cin >> rows >> cols;
    std::cout << "Enter number of mines: ";
    std::cin >> mines;
    
    std::cin.ignore();
    
    Minesweeper game(rows, cols, mines);
    game.playGame();
    
    return 0;
}
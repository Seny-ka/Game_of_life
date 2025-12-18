#include <iostream>
#include <vector>
#include <random>

void day_cycle(std::vector<std::vector<char>> &board, std::vector<std::vector<char>> &board2, int &height, int &width) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            board2[i][j] = board[i][j];
        }
    }
    for (int i = 1; i < height-1; i++) {
        for (int j = 1; j < width-1; j++) {
            int count = 0;
            for (int x = -1; x < 2; x++) {
                for (int y = -1; y < 2; y++) {
                    if (x != 0 && y != 0) {
                        if (board2[i + x][j + y] == '*') {count++;}
                    }
                }
            }
            if (board2[i][j] == '*') {
                if (count == 2 || count == 3) {
                    board[i][j] = '*';
                }
                else {
                    board[i][j] = ' ';
                }

            }
            else {
                if (count == 3) {
                    board[i][j] = '*';
                }
            }
        }
    }
}

void printBoard(std::vector<std::vector<char>> &board, int &height, int &width) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            std::cout << board[i][j];
        }
        std::cout << std::endl;
    }
}

int main() {
    int height;
    int width;

    std::cout << "Введите размеры доски X на Y: " << std::endl;
    std::cin >> height >> width;
    std::vector<std::vector<char>> board;
    board.resize(height, std::vector<char>(width));
    std::vector<std::vector<char>> board2;
    board2.resize(height, std::vector<char>(width));

    std::mt19937 gen(time(0));
    std::uniform_int_distribution<> dis(0, 1); // 0 или 1
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            board[i][j] = '#';
        }
    }
    for (int i = 1; i < height-1; i++) {
        for (int j = 1; j < width-1; j++) {
            board[i][j] = dis(gen) ? '*' : ' ';
        }
    }

    std::cout << "Изначальная доска:" << std::endl;
    printBoard(board, height, width);
    std::cout << "Введите количество циклов жизни:" << std::endl;
    int cycle;
    std::cin >> cycle;
    for (int i = 0; i < cycle; i++) {
        day_cycle(board, board2, height, width);
        printBoard(board, height, width);
    }
    // day_cycle(board, board2, height, width);
    std::cout << "Получившиеся доска: " << std::endl;
    printBoard(board, height, width);
}

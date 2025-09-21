//Tic tac toe
#include <iostream>
#include <vector>

class Graphics{
    public:
    void drawBoard(const std::vector<char>& board){
        std::cout << " " << board[0] << " | " << board[1] << " | " << board[2] << " \n";
        std::cout << "---|---|---\n";
        std::cout << " " << board[3] << " | " << board[4] << " | " << board[5] << " \n";
        std::cout << "---|---|---\n";
        std::cout << " " << board[6] << " | " << board[7] << " | " << board[8] << " \n";
    }
};

void HeadsorTails(){
    char choice;
    std::cout << "Choose Heads (H) or Tails (T): ";
    std::cin >> choice;
    choice = toupper(choice);
    char result = (rand() % 2 == 0) ? 'H' : 'T';
    if (choice == result) {
        std::cout << "You won the toss! You will be X and go first.\n";
    } else {
        std::cout << "Computer won the toss! It will be X and go first.\n";
    }
};

class Game{
    private:
    std::vector<char> board;
    char currentPlayer;
    Graphics graphics;
    public:
    Game() : board(9, ' '), currentPlayer('X') {}
    void switchPlayer(){
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
    bool makeMove(int position){
        if (position < 1 || position > 9 || board[position - 1] != ' ') {
            return false;
        }
        board[position - 1] = currentPlayer;
        return true;
    }
    bool checkWin(){
        const int winCombos[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // rows
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // columns
            {0, 4, 8}, {2, 4, 6}             // diagonals
        };
        for (const auto& combo : winCombos) {
            if (board[combo[0]] == currentPlayer &&
                board[combo[1]] == currentPlayer &&
                board[combo[2]] == currentPlayer) {
                return true;
            }
        }
        return false;
    }
    bool isDraw(){
        return std::all_of(board.begin(), board.end(), [](char c){ return c != ' '; });
    }
    void play(){
        graphics.drawBoard(board);
        while (true) {
            int position;
            if (currentPlayer == 'X') {
                std::cout << "Player " << currentPlayer << ", enter your move (1-9): ";
                std::cin >> position;
            } else {
                position = rand() % 9 + 1;
                std::cout << "Computer chooses position " << position << "\n";
            }
            if (!makeMove(position)) {
                std::cout << "Invalid move. Try again.\n";
                continue;
            }
            graphics.drawBoard(board);
            if (checkWin()) {
                std::cout << "Player " << currentPlayer << " wins!\n";
                break;
            }
            if (isDraw()) {
                std::cout << "It's a draw!\n";
                break;
            }
            switchPlayer();
        }
    }
};
int main(){
    srand(static_cast<unsigned int>(time(0)));
    HeadsorTails();
    Game game;
    game.play();
    return 0;
}

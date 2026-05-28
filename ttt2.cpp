#include <iostream>
#include <ctime>

void showBoard(char *spaces);
void playerMove(char *spaces, char playerSign);
void enemyMove(char *spaces, char playerSign);
bool isWin(char *spaces);
bool isTheEnd(char *spaces);

int main(){
    char board[] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '}, sign;
    std::cout << "************** TIC TAC TOE **************\n";
    do{
        std::cout << "Choose your sign (X or O): ";
        std::cin >> sign;
        sign = toupper(sign);
    }while(sign != 'X' && sign != 'O');
    srand(time(0));
    bool isPlayerFirst;
    rand() % 2 == 0 ? isPlayerFirst = false : isPlayerFirst = true;
    if(isPlayerFirst){
        playerMove(board, sign);
    }
    do{
        enemyMove(board, sign);
        if(isWin(board)){
            std::cout << "You lose :(";
            break;
        }
        if(isTheEnd(board)){
            break;
        }
        playerMove(board, sign);
        if(isWin(board)){
            std::cout << "You won :)";
            break;
        }
    }while(isTheEnd(board) == false);
    if(isWin(board) == false){
        std::cout << "It's tie";
    }
    return 0;
}
void showBoard(char *spaces){
    int j = 1, k = 0;
    while(j <= 9){
        for(int i = 1; i <= 17; i++){
            if(j % 3 == 0 && j != 9){
                std::cout << (i % 6 == 0 ? '|' : '_');
            }
            else if((j - 2) % 3 == 0 && (i - 3) % 6 == 0){
                std::cout << spaces[k];
                k++;
            }
            else{
                std::cout << (i % 6 == 0 ? '|' : ' ');
            }
        }
        std::cout << '\n';
        j++;
    }
}
void playerMove(char *spaces, char playerSign){
    int chosenSpace;
    do{
        std::cout << "Choose a position for your sign (1 - 9): ";
        std::cin >> chosenSpace;

        if(chosenSpace < 1 || chosenSpace > 9){
            std::cout << "Wrong value of position\n";
        }
        else if(spaces[chosenSpace - 1] != ' '){
            std::cout << "This position is already occupied\n";
        }
    }while(spaces[chosenSpace - 1] != ' ' || chosenSpace < 1 || chosenSpace > 9);
    spaces[chosenSpace - 1] = playerSign;
    showBoard(spaces);
}
void enemyMove(char *spaces, char playerSign){
    int chosenSpace;
    do{
        srand(time(0));
        chosenSpace = rand() % 9;
    }while(spaces[chosenSpace] != ' ');
    playerSign == 'X' ? spaces[chosenSpace] = 'O' : spaces[chosenSpace] = 'X';
    std::cout << "So my move is:\n";
    showBoard(spaces);
}
bool isWin(char *spaces){
    if(spaces[4] != ' ' && ((spaces[0] == spaces[4] && spaces[0] == spaces[8]) || (spaces[2] == spaces[4] && spaces[2] == spaces[6]))){
        return true;
    }
    for(int i = 0; i < 3; i++){
        if(spaces[i] != ' ' && spaces[i] == spaces[i+3] && spaces[i] == spaces[i+6]){
            return true;
        }
    }
    for(int i = 0; i < 7; i += 3){
        if(spaces[i] != ' ' && spaces[i] == spaces[i+1] && spaces[i] == spaces[i+2]){
            return true;
        }
    }
    return false;
}
bool isTheEnd(char *spaces){
    for(int i = 0; i < 9; i++){
        if(spaces[i] == ' '){
            return false;
        }
    }
    return true;
}
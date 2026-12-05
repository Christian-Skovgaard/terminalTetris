#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

enum gameParams {boardHeight = 20, boardWidth = 30};

typedef enum {orange, brown, red, white} Colour;

typedef struct {
    bool occupied;
    Colour colour;
} BoardSquare;

typedef struct { //was easier to wrap in struct for init board
    BoardSquare squares[boardHeight][boardWidth]; //height first, so will be board.y.x when query
} Board;

typedef struct {
    int x;
    int y;
} Cordinate;

typedef struct {
    Cordinate internalPositions[4];
    int size;
    Cordinate leftCornerPositionOnBoard;
} ActiveBlock;

Board getEmptyBoard() {
    Board board; 
    
    for (int i = 0; i < boardHeight; i++) {
        for (int j = 0; j < boardWidth; j++) {
            board.squares[i][j].occupied = false;
            
        }
    }

    return board;
}

char getCharFromSquare(BoardSquare square) {
    return 'X';
}

ActiveBlock getNewRandomBlock() {
    int middle = boardWidth / 2;

    switch (rand() % 7) { //mod 7, so between 0 and 6
        case 0: // I
            return (ActiveBlock){ { {0,1}, {1,1}, {2,1}, {3,1} }, 4, {middle - 2, 0} };
        case 1: // O
            return (ActiveBlock){ { {0,0}, {1,0}, {0,1}, {1,1} }, 2, {middle - 1, 0} };
        case 2: // T
            return (ActiveBlock){ { {1,0}, {0,1}, {1,1}, {2,1} }, 3, {middle - 1, 0} };
        case 3: // S
            return (ActiveBlock){ { {1,0}, {2,0}, {0,1}, {1,1} }, 3, {middle - 1, 0} };
        case 4: // Z
            return (ActiveBlock){ { {0,0}, {1,0}, {1,1}, {2,1} }, 3, {middle - 1, 0} };
        case 5: // J
            return (ActiveBlock){ { {0,0}, {0,1}, {1,1}, {2,1} }, 3, {middle - 1, 0} };
        default: // L, compiler complains if no default, so defalt instead of 6
            return (ActiveBlock){ { {2,0}, {0,1}, {1,1}, {2,1} }, 3, {middle - 1, 0} };
    }
}

ActiveBlock rotatePiece(ActiveBlock block) { //logic based on mathclass with heavy help for thinking from LLM. Implementation all done and figured out be me tho.
    for (int i = 0; i < 4; i++) {
        Cordinate old = block.internalPositions[i];
        block.internalPositions[i].x = block.size - 1 - old.y;
        block.internalPositions[i].y = old.x;
    }
    return block;
}

Cordinate getRealPosition (Cordinate internalCordinate, Cordinate exstrnalCornerPosition) {
    Cordinate returnCordinate;
    returnCordinate.x = exstrnalCornerPosition.x + internalCordinate.x;
    returnCordinate.y = exstrnalCornerPosition.y + internalCordinate.y;
    
    return returnCordinate;
}

bool isCollitionOnMove (ActiveBlock block, Board board) {

    for (int i = 0; i < 4; i++) {
        Cordinate position = getRealPosition(block.internalPositions[i], block.leftCornerPositionOnBoard);
        if (board.squares[position.y][position.x].occupied) {
            return true;
        }
    }
    return false;
}

int main () {
    srand(time(NULL)); //this has to do with the "seed", if this is not here, the random function used to generate blocks will be generate the same sequence every time. I do not fully understand how it works. LLM was 100% responsible for this implementation.

    //state
    bool running;
    Board board = getEmptyBoard();
    ActiveBlock activeBlock = getNewRandomBlock();


    void render() {

        char lines[boardHeight][boardWidth+2];

        for (int y = 0; y < boardHeight; y++) {
            char boardLine[boardWidth + 3]; //room for two edges
            boardLine[0] = '|';
            for (int x = 0; x < boardWidth; x++) {
                
                //logic for putting different

                boardLine[x+1] = getCharFromSquare(board.squares[y][x]);

            }
            boardLine[boardWidth + 1] = '|';
            boardLine[boardWidth + 2] = '\0';
            printf("%s\n",boardLine);
        }
    }

    render();

    return 0;
}

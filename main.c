#include <SDL2/SDL.h>
#include <stdio.h>

#define ROWS 6
#define COLS 7
#define CELL_SIZE 100
#define WINDOW_WIDTH (COLS * CELL_SIZE)
#define WINDOW_HEIGHT (ROWS * CELL_SIZE)

enum {
    EMPTY = 0,
    PLAYER1 = 1,
    PLAYER2 = 2
};

// --- Fonction pour dessiner un disque rempli ---
void fillCircle(SDL_Renderer *renderer, int x0, int y0, int radius) {
    for (int w = 0; w < radius * 2; w++) {
        for (int h = 0; h < radius * 2; h++) {
            int dx = radius - w;
            int dy = radius - h;
            if ((dx*dx + dy*dy) <= (radius * radius)) {
                SDL_RenderDrawPoint(renderer, x0 + dx, y0 + dy);
            }
        }
    }
}

// --- Réinitialisation du plateau ---
void resetBoard(int board[ROWS][COLS]) {
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c < COLS; ++c)
            board[r][c] = EMPTY;
}

// --- Affichage du plateau et des pions ---
void renderBoard(SDL_Renderer *renderer, int board[ROWS][COLS]) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 150, 255); // bleu
    SDL_RenderClear(renderer);

    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {

            // Bordure noire de chaque case
            SDL_Rect cellRect = { c * CELL_SIZE, r * CELL_SIZE, CELL_SIZE, CELL_SIZE };
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderDrawRect(renderer, &cellRect);

            // Coordonnées du centre du pion
            int centerX = c * CELL_SIZE + CELL_SIZE / 2;
            int centerY = r * CELL_SIZE + CELL_SIZE / 2;
            int radius = (CELL_SIZE - 20) / 2;

            // Couleur du pion
            if (board[r][c] == EMPTY) {
                SDL_SetRenderDrawColor(renderer, 20, 20, 60, 255);
            } else if (board[r][c] == PLAYER1) {
                SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255); // Rouge
            } else if (board[r][c] == PLAYER2) {
                SDL_SetRenderDrawColor(renderer, 230, 230, 0, 255); // Jaune
            }

            // Dessin du pion rond
            fillCircle(renderer, centerX, centerY, radius);
        }
    }

    SDL_RenderPresent(renderer);
}

// --- Déposer un pion dans une colonne ---
int dropPiece(int board[ROWS][COLS], int col, int player, int *outRow) {
    if (col < 0 || col >= COLS) return 0;

    for (int r = ROWS - 1; r >= 0; --r) {
        if (board[r][col] == EMPTY) {
            board[r][col] = player;
            if (outRow) *outRow = r;
            return 1;
        }
    }
    return 0;
}

// --- Vérification alignements ---
int checkDirection(int board[ROWS][COLS], int startRow, int startCol, int dRow, int dCol, int player) {
    int count = 0;

    for (int i = -3; i <= 3; ++i) {
        int r = startRow + i * dRow;
        int c = startCol + i * dCol;

        if (r >= 0 && r < ROWS && c >= 0 && c < COLS && board[r][c] == player) {
            count++;
            if (count >= 4) return 1;
        } else {
            count = 0;
        }
    }
    return 0;
}

int checkWin(int board[ROWS][COLS], int lastRow, int lastCol, int player) {
    if (checkDirection(board, lastRow, lastCol, 0, 1, player)) return 1;  // horizontal
    if (checkDirection(board, lastRow, lastCol, 1, 0, player)) return 1;  // vertical
    if (checkDirection(board, lastRow, lastCol, 1, 1, player)) return 1;  // diagonale \
    if (checkDirection(board, lastRow, lastCol, -1, 1, player)) return 1; // diagonale /
    return 0;
}

int boardIsFull(int board[ROWS][COLS]) {
    for (int c = 0; c < COLS; ++c)
        if (board[0][c] == EMPTY) return 0;
    return 1;
}

// --- Programme principal ---
int main(int argc, char *argv[]) {
    (void)argc; (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Puissance 4 - Joueur 1 (Rouge)",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        0
    );

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    int board[ROWS][COLS];
    resetBoard(board);

    int running = 1;
    int currentPlayer = PLAYER1;
    int gameOver = 0;

    renderBoard(renderer, board);

    while (running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            switch (event.type) {

            case SDL_QUIT:
                running = 0;
                break;

            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT && !gameOver) {
                    int col = event.button.x / CELL_SIZE;
                    int rowPlaced = -1;

                    if (dropPiece(board, col, currentPlayer, &rowPlaced)) {

                        if (checkWin(board, rowPlaced, col, currentPlayer)) {
                            gameOver = 1;
                            SDL_SetWindowTitle(window,
                                currentPlayer == PLAYER1 ?
                                "Puissance 4 - Joueur 1 GAGNE ! (Appuyez sur R)" :
                                "Puissance 4 - Joueur 2 GAGNE ! (Appuyez sur R)");
                        }
                        else if (boardIsFull(board)) {
                            gameOver = 1;
                            SDL_SetWindowTitle(window, "Puissance 4 - Match nul (R pour recommencer)");
                        }
                        else {
                            currentPlayer = (currentPlayer == PLAYER1 ? PLAYER2 : PLAYER1);
                            SDL_SetWindowTitle(window,
                                currentPlayer == PLAYER1 ?
                                "Puissance 4 - Joueur 1 (Rouge)" :
                                "Puissance 4 - Joueur 2 (Jaune)");
                        }

                        renderBoard(renderer, board);
                    }
                }
                break;

            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    running = 0;
                }
                else if (event.key.keysym.sym == SDLK_r) {
                    resetBoard(board);
                    currentPlayer = PLAYER1;
                    gameOver = 0;
                    SDL_SetWindowTitle(window, "Puissance 4 - Joueur 1 (Rouge)");
                    renderBoard(renderer, board);
                }
                break;
            }
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
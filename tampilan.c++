#include "raylib.h"

// Logika cek pemenang (diambil dari logika C++ kamu sebelumnya)
int CheckWinner(int board[3][3]) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != 0 && board[i][0] == board[i][1] && board[i][1] == board[i][2]) return board[i][0];
        if (board[0][i] != 0 && board[0][i] == board[1][i] && board[1][i] == board[2][i]) return board[0][i];
    }
    if (board[0][0] != 0 && board[0][0] == board[1][1] && board[1][1] == board[2][2]) return board[0][0];
    if (board[0][2] != 0 && board[0][2] == board[1][1] && board[1][1] == board[2][0]) return board[0][2];
    return 0;
}

int main() {
    // Inisialisasi Layar
    const int screenWidth = 450;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Tic Tac Toe - Raylib");

    int board[3][3] = {0}; // 0: Kosong, 1: X, 2: O
    int turn = 1;          // 1 untuk X, 2 untuk O
    int winner = 0;

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // --- LOGIKA INPUT ---
        if (winner == 0 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 mousePos = GetMousePosition();
            int col = mousePos.x / (screenWidth / 3);
            int row = mousePos.y / (screenHeight / 3);

            if (board[row][col] == 0) {
                board[row][col] = turn;
                winner = CheckWinner(board);
                turn = (turn == 1) ? 2 : 1;
            }
        }

        if (IsKeyPressed(KEY_R)) { // Tekan R untuk reset
            for(int i=0; i<3; i++) for(int j=0; j<3; j++) board[i][j] = 0;
            winner = 0;
        }

        // --- LOGIKA GAMBAR (TAMPILAN) ---
        BeginDrawing();
        ClearBackground({ 20, 189, 172, 255 }); // Warna Toska Google

        // Gambar Garis Papan
        for (int i = 1; i < 3; i++) {
            DrawLineEx({(float)i*150, 20}, {(float)i*150, 430}, 5, { 13, 161, 146, 255 });
            DrawLineEx({20, (float)i*150}, {430, (float)i*150}, 5, { 13, 161, 146, 255 });
        }

        // Gambar X dan O
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == 1) { // Gambar X
                    DrawText("X", j*150 + 50, i*150 + 30, 100, WHITE);
                } else if (board[i][j] == 2) { // Gambar O
                    DrawCircleLines(j*150 + 75, i*150 + 75, 50, WHITE);
                }
            }
        }

        if (winner != 0) {
            DrawRectangle(0, 150, 450, 150, { 0, 0, 0, 200 });
            DrawText(winner == 1 ? "X MENANG!" : "O MENANG!", 80, 200, 50, YELLOW);
            DrawText("Tekan R untuk Main Lagi", 110, 260, 20, RAYWHITE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
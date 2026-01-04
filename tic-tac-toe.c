#include <stdio.h>

// Global variables
char board[3][3];
char current_marker;
int current_player;

// Initialize board with numbers 1–9
void initialize_board() {
    char ch = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ch++;
        }
    }
}

// Print the board
void print_board() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c ", board[i][0], board[i][1], board[i][2]);
        if (i < 2)
            printf("\n---|---|---\n");
    }
    printf("\n\n");
}

// Place marker on board
int place_marker(int slot) {
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = current_marker;
        return 1;
    }
    return 0;
}

// Check win condition
int is_winner() {
    // Rows & Columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == current_marker &&
            board[i][1] == current_marker &&
            board[i][2] == current_marker)
            return 1;

        if (board[0][i] == current_marker &&
            board[1][i] == current_marker &&
            board[2][i] == current_marker)
            return 1;
    }

    // Diagonals
    if (board[0][0] == current_marker &&
        board[1][1] == current_marker &&
        board[2][2] == current_marker)
        return 1;

    if (board[0][2] == current_marker &&
        board[1][1] == current_marker &&
        board[2][0] == current_marker)
        return 1;

    return 0;
}

// Check draw
int is_draw() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return 0;
        }
    }
    return 1;
}

// Switch player
void switch_player() {
    if (current_player == 1) {
        current_player = 2;
        current_marker = 'O';
    } else {
        current_player = 1;
        current_marker = 'X';
    }
}

int main() {
    int slot;
    int game_over = 0;

    current_player = 1;
    current_marker = 'X';

    initialize_board();

    printf("Welcome to Tic-Tac-Toe Game!\n");
    print_board();

    while (!game_over) {
        printf("Player %d [%c], enter your move (1-9): ",
               current_player, current_marker);
        scanf("%d", &slot);

        if (slot < 1 || slot > 9) {
            printf("❌ Invalid input! Choose between 1 and 9.\n");
            continue;
        }

        if (!place_marker(slot)) {
            printf("❌ Slot already taken! Try again.\n");
            continue;
        }

        print_board();

        if (is_winner()) {
            printf("🎉 Congratulations! Player %d wins!\n", current_player);
            game_over = 1;
        } else if (is_draw()) {
            printf("🤝 It's a Draw!\n");
            game_over = 1;
        } else {
            switch_player();
        }
    }

    return 0;
}
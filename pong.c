#include <stdio.h>


#define WIDTH 80
#define HEIGHT 25
#define PADDLE_SIZE 3
#define WIN_SCORE 21
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define BORDER_CHAR '#'

// Структура для хранения позиции
typedef struct {
    int x, y;
} Position;

// переменные игры
Position ball, paddle1, paddle2;
int ball_dx = 1, ball_dy = 1;
int score1 = 0, score2 = 0;
char game_board[HEIGHT][WIDTH];

// Инициализация игрового поля
void init_game() {
    // Начальная позиция мяча (середина поля)
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;

    // Начальные позиции ракеток
    paddle1.x = 1;
    paddle1.y = HEIGHT / 2 - PADDLE_SIZE / 2;

    paddle2.x = WIDTH - 2;
    paddle2.y = HEIGHT / 2 - PADDLE_SIZE / 2;
}

// Очистка игрового поля
void clear_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game_board[i][j] = ' ';
        }
    }
}

// Отрисовка границ
void draw_borders() {
    // Верхняя и нижняя границы
    for (int i = 0; i < WIDTH; i++) {
        game_board[0][i] = BORDER_CHAR;
        game_board[HEIGHT - 1][i] = BORDER_CHAR;
    }

    // Левая и правая границы
    for (int i = 0; i < HEIGHT; i++) {
        game_board[i][0] = BORDER_CHAR;
        game_board[i][WIDTH - 1] = BORDER_CHAR;
    }
}

// Отрисовка ракеток
void draw_paddles() {
    // Ракетка игрока 1 (левая)
    for (int i = 0; i < PADDLE_SIZE; i++) {
        if (paddle1.y + i >= 0 && paddle1.y + i < HEIGHT) {
            game_board[paddle1.y + i][paddle1.x] = PADDLE_CHAR;
        }
    }

    // Ракетка игрока 2 (правая)
    for (int i = 0; i < PADDLE_SIZE; i++) {
        if (paddle2.y + i >= 0 && paddle2.y + i < HEIGHT) {
            game_board[paddle2.y + i][paddle2.x] = PADDLE_CHAR;
        }
    }
}

// Отрисовка мяча
void draw_ball() {
    if (ball.x >= 0 && ball.x < WIDTH && ball.y >= 0 && ball.y < HEIGHT) {
        game_board[ball.y][ball.x] = BALL_CHAR;
    }
}

// Отображение игрового поля
void display_board() {
    // Просто выводим поле без очистки экрана
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(game_board[i][j]);
        }
        putchar('\n');
    }
    printf("Score: Player 1: %d | Player 2: %d\n", score1, score2);
    printf("\n");
}

// Обработка ввода
int process_input() {
    char input;
    printf("Enter move (A/Z for player 1, K/M for player 2, Space to skip): ");
    scanf(" %c", &input);

    switch (input) {
        case 'A':
        case 'a':
            if (paddle1.y > 1) paddle1.y--;
            break;
        case 'Z':
        case 'z':
            if (paddle1.y + PADDLE_SIZE < HEIGHT - 1) paddle1.y++;
            break;
        case 'K':
        case 'k':
            if (paddle2.y > 1) paddle2.y--;
            break;
        case 'M':
        case 'm':
            if (paddle2.y + PADDLE_SIZE < HEIGHT - 1) paddle2.y++;
            break;
        case ' ':
            // Пропуск хода — ничего не делаем
            break;
        default:
            printf("Invalid input! Use A/Z, K/M, or Space.\n");
            return 0; // Повторяем ввод
    }
    return 1; // Ход выполнен успешно
}

// Обновление позиции мяча
void update_ball() {
    // Обновляем позицию мяча
    ball.x += ball_dx;
    ball.y += ball_dy;

    // Проверка столкновения с верхней и нижней границей
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball_dy *= -1;
    }

    // Проверка столкновения с ракетками
    // С ракеткой игрока 1
    if (ball.x == paddle1.x + 1 && ball.y >= paddle1.y && ball.y < paddle1.y + PADDLE_SIZE) {
        ball_dx *= -1;
    }
    // С ракеткой игрока 2
    else if (ball.x == paddle2.x - 1 && ball.y >= paddle2.y && ball.y < paddle2.y + PADDLE_SIZE) {
        ball_dx *= -1;
    }

    // Проверка забитого гола
    if (ball.x <= 0) {
        score2++;
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
    } else if (ball.x >= WIDTH - 1) {
        score1++;
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
    }
}

// Проверка условия победы
int check_winner() {
    if (score1 >= WIN_SCORE) {
        printf("Congratulations! Player 1 wins with score %d:%d!\n", score1, score2);
        return 1;
    } else if (score2 >= WIN_SCORE) {
        printf("Congratulations! Player 2 wins with score %d:%d!\n", score2, score1);
        return 1;
    }
    return 0;
}

int main() {
    init_game();

    printf("Welcome to ASCII Pong!\n");
    printf("Controls: A/Z - Player 1 up/down, K/M - Player 2 up/down, Space - Skip turn\n");
    printf("First to %d points wins!\n\n", WIN_SCORE);

    while (1) {
        // Обрабатываем ввод
        while (!process_input()) {
            // Ждём корректного ввода
        }

        // Обновляем игру
        update_ball();

        // Очищаем и рисуем игровое поле
        clear_board();
        draw_borders();
        draw_paddles();
        draw_ball();
        display_board();

        // Проверяем победителя
        if (check_winner()) {
            break;
        }
    }

    return 0;
}

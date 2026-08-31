#include <stdio.h>

#define FIELD_W 80
#define FIELD_H 25
#define PAD_H 3
#define WIN_SCORE 21
#define PAD_TOP_MIN 1
#define PAD_TOP_MAX (FIELD_H - 2 - PAD_H + 1) /* = 21 */
#define LEFT_COL 1
#define RIGHT_COL (FIELD_W - 2) /* = 78 */
#define BORDER '#'
#define PADDLE '|'
#define BALL 'O'
#define EMPTY ' '

// Листовые (Вика)
int clamp_paddle(int top) {
    int result;
    if (top < PAD_TOP_MIN) {
        result = PAD_TOP_MIN;
    } else if (top > PAD_TOP_MAX) {
        result = PAD_TOP_MAX;
    } else {
        result = top;
    }

    return result;
}

int bounce_vertical(int ball_y, int dy) {
    int result;
    if (ball_y + dy == 0 || ball_y + dy == FIELD_H - 1) {
        result = -dy;
    } else {
        result = dy;
    }

    return result;
}

int is_ball_on_paddle(int ball_y, int paddle_top) {
    int result;
    if (paddle_top <= ball_y && ball_y <= paddle_top + PAD_H - 1) {
        result = 1;
    } else {
        result = 0;
    }

    return result;
}

int who_scored(int ball_x) {
    int result;
    if (ball_x >= FIELD_W - 1) {
        result = 1;
    } else if (ball_x <= 0) {
        result = 2;
    } else {
        result = 0;
    }

    return result;
}

int check_winner(int score_left, int score_right) {
    int result;
    if (score_left >= WIN_SCORE) {
        result = 1;
    } else if (score_right >= WIN_SCORE) {
        result = 2;
    } else {
        result = 0;
    }

    return result;
}

int is_valid_key(int key) {
    int result;
    if (key == 'a' || key == 'z' || key == 'k' || key == 'm' || key == ' ') {
        result = 1;
    } else {
        result = 0;
    }

    return result;
}

char cell_char(int row, int col, int left_top, int right_top, int ball_x, int ball_y) {
    char result;
    if (row == 0 || row == FIELD_H - 1 || col == 0 || col == FIELD_W - 1) {
        result = BORDER;
    } else if (row == ball_y && col == ball_x) {
        result = BALL;
    } else if (col == LEFT_COL && row >= left_top && row <= left_top + PAD_H - 1) {
        result = PADDLE;
    } else if (col == RIGHT_COL && row >= right_top && row <= right_top + PAD_H - 1) {
        result = PADDLE;
    } else {
        result = EMPTY;
    }
    return result;
}

// Интеграционные (Дима)

int read_move(void) {
    int key = getchar();

    while (key != EOF && !is_valid_key(key)) {
        key = getchar();
    }

    return key;
}

int new_paddle_top(int top, int key, int key_up, int key_down) {
    int result = top;

    if (key == key_up) {
        result = top - 1;
    } else if (key == key_down) {
        result = top + 1;
    }

    result = clamp_paddle(result);

    return result;
}

void draw_field(int left_top, int right_top, int ball_x, int ball_y, int score_left, int score_right) {
    printf("%39d | %d\n", score_left, score_right);

    for (int row = 0; row < FIELD_H; row++) {
        for (int col = 0; col < FIELD_W; col++) {
            char symbol = cell_char(row, col, left_top, right_top, ball_x, ball_y);
            putchar(symbol);
        }
        putchar('\n');
    }
}

// Сборка
int main(void) {
    int left_top = (FIELD_H - PAD_H) / 2;
    int right_top = (FIELD_H - PAD_H) / 2;
    int ball_x = FIELD_W / 2;
    int ball_y = FIELD_H / 2;
    int dx = 1;
    int dy = 1;
    int score_left = 0;
    int score_right = 0;
    while (1) {
        draw_field(left_top, right_top, ball_x, ball_y, score_left, score_right);
        int move = read_move();
        if (move == EOF || check_winner(score_left, score_right)) break;
        left_top = new_paddle_top(left_top, move, 'a', 'z');
        right_top = new_paddle_top(right_top, move, 'k', 'm');
        dy = bounce_vertical(ball_y, dy);
        if ((dx < 0) && (ball_x + dx == LEFT_COL) && is_ball_on_paddle(ball_y + dy, left_top) == 1)
            dx = -dx;
        else if ((dx > 0) && (ball_x + dx == RIGHT_COL) && is_ball_on_paddle(ball_y + dy, right_top) == 1)
            dx = -dx;
        ball_x += dx;
        ball_y += dy;
        int s = who_scored(ball_x);
        if (s == 1) {
            score_left++;
            dx = 1;
        } else if (s == 2) {
            score_right++;
            dx = -1;
        }
        if (s != 0) {
            ball_x = FIELD_W / 2;
            ball_y = FIELD_H / 2;
            dy = 1;
        }
    }
    if (check_winner(score_left, score_right) == 1)
        printf("Поздравляем игрока №1 с победой!");
    else if (check_winner(score_left, score_right) == 2)
        printf("Поздравляем игрока №2 с победой!");
    return 0;
}

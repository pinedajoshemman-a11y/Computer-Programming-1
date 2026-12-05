/*
 * New Year Animation (ASCII) - CCC101 Asynchronous Activity
 * Features: loops, falling snow, fireworks bursts, a countdown,
 * a blinking ASCII face, and a scrolling "HAPPY NEW YEAR" banner.
 * Works on Windows (Sleep/cls) and Linux/macOS (usleep/clear).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
  #include <windows.h>
  #define CLEAR() system("cls")
  #define WAIT(ms) Sleep(ms)
#else
  #include <unistd.h>
  #define CLEAR() system("clear")
  #define WAIT(ms) usleep((ms) * 1000)
#endif

#define W 60
#define H 18

char screen[H][W + 1];

void clear_buffer(void) {
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) screen[y][x] = ' ';
        screen[y][W] = '\0';
    }
}

void draw_buffer(void) {
    CLEAR();
    printf("+");
    for (int x = 0; x < W; x++) printf("-");
    printf("+\n");
    for (int y = 0; y < H; y++) printf("|%s|\n", screen[y]);
    printf("+");
    for (int x = 0; x < W; x++) printf("-");
    printf("+\n");
}

void put_text(int y, int x, const char *s) {
    for (int i = 0; s[i] && x + i < W; i++)
        if (y >= 0 && y < H && x + i >= 0) screen[y][x + i] = s[i];
}

void put_center(int y, const char *s) {
    put_text(y, (W - (int)strlen(s)) / 2, s);
}

/* ---------- Scene 1: countdown 10..1 with falling snow ---------- */
void scene_countdown(void) {
    int snow_x[30], snow_y[30];
    for (int i = 0; i < 30; i++) {
        snow_x[i] = rand() % W;
        snow_y[i] = rand() % H;
    }
    for (int n = 10; n >= 1; n--) {
        for (int frame = 0; frame < 4; frame++) {
            clear_buffer();
            for (int i = 0; i < 30; i++) {
                screen[snow_y[i]][snow_x[i]] = '*';
                snow_y[i]++;
                if (snow_y[i] >= H) { snow_y[i] = 0; snow_x[i] = rand() % W; }
            }
            char num[16];
            sprintf(num, "[ %d ]", n);
            put_center(H / 2, num);
            put_center(2, "COUNTDOWN TO THE NEW YEAR!");
            draw_buffer();
            WAIT(250);
        }
    }
}

/* ---------- Scene 2: fireworks ---------- */
void firework(int cx, int top) {
    /* rocket rises */
    for (int y = H - 1; y > top; y--) {
        clear_buffer();
        screen[y][cx] = '|';
        screen[y + 1 < H ? y + 1 : y][cx] = '.';
        put_center(0, "~ FIREWORKS ~");
        draw_buffer();
        WAIT(60);
    }
    /* explosion grows in rings */
    const char sparks[] = {'*', '+', 'o', '.'};
    for (int r = 1; r <= 6; r++) {
        clear_buffer();
        for (int a = 0; a < 16; a++) {
            double ang = a * 3.14159265 / 8.0;
            /* simple cos/sin approximation avoided: use table */
            static const int dx[16] = {2,2,1,1,0,-1,-1,-2,-2,-2,-1,-1,0,1,1,2};
            static const int dy[16] = {0,1,1,2,2,2,1,1,0,-1,-1,-2,-2,-2,-1,-1};
            (void)ang;
            int x = cx + dx[a] * r;
            int y = top + dy[a] * r / 2;
            if (x >= 0 && x < W && y >= 0 && y < H)
                screen[y][x] = sparks[(r + a) % 4];
        }
        put_center(0, "~ FIREWORKS ~");
        draw_buffer();
        WAIT(120);
    }
}

void scene_fireworks(void) {
    firework(15, 5);
    firework(30, 4);
    firework(45, 6);
}

/* ---------- Scene 3: blinking ASCII face ---------- */
void scene_face(void) {
    const char *open_face[] = {
        "      .-\"\"\"\"\"-.      ",
        "     /  _   _  \\     ",
        "    |  (o) (o)  |    ",
        "    |     ^     |    ",
        "     \\  \\___/  /     ",
        "      '-.....-'      "
    };
    const char *blink_face[] = {
        "      .-\"\"\"\"\"-.      ",
        "     /  _   _  \\     ",
        "    |  (-) (-)  |    ",
        "    |     ^     |    ",
        "     \\  \\___/  /     ",
        "      '-.....-'      "
    };
    /* party hat sits on top */
    const char *hat[] = {
        "          /\\         ",
        "         /__\\        "
    };

    for (int i = 0; i < 12; i++) {
        int closed = (i % 3 == 2);          /* blink every third frame */
        clear_buffer();
        put_center(0, "HAPPY NEW YEAR!");
        for (int h = 0; h < 2; h++) put_center(2 + h, hat[h]);
        for (int f = 0; f < 6; f++)
            put_center(4 + f, closed ? blink_face[f] : open_face[f]);
        put_center(11, closed ? "(blink!)" : "(hello!)");
        put_center(14, i % 2 ? "* . * . * . * . *" : ". * . * . * . * .");
        draw_buffer();
        WAIT(450);
    }
}

/* ---------- Scene 4: scrolling banner ---------- */
void scene_banner(int year) {
    char msg[64];
    sprintf(msg, "*** HAPPY NEW YEAR %d! MAY ALL YOUR CODE COMPILE! ***", year);
    int len = (int)strlen(msg);
    for (int shift = W; shift > -len; shift--) {
        clear_buffer();
        put_text(H / 2, shift, msg);
        put_center(3, "\\o/   \\o/   \\o/");
        put_center(14, "/o\\   /o\\   /o\\");
        draw_buffer();
        WAIT(50);
    }
}

int main(void) {
    srand((unsigned)time(NULL));
    int year = 2027;

    scene_countdown();
    scene_fireworks();
    scene_face();
    scene_banner(year);

    CLEAR();
    printf("\n   Thanks for watching! Happy New Year %d!\n\n", year);
    return 0;
}
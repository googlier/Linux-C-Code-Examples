#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern
typedef struct {
    void (*generate)(int);
} Shape;

void circle_generate(int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if ((i - size / 2) * (i - size / 2) + (j - size / 2) * (j - size / 2) <= (size / 2) * (size / 2)) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void square_generate(int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

Shape shapes[] = { { circle_generate }, { square_generate } };
int shape_count = sizeof(shapes) / sizeof(shapes[0]);

int main() {
    srand(time(NULL));
    int random_shape = rand() % shape_count;
    shapes[random_shape].generate(10);
    return 0;
}
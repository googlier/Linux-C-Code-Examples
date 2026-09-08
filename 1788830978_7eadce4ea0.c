#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10

void* (*factory)(int);

void* create_circle(int size) {
    char* circle = malloc(size + 1);
    if (circle) {
        memset(circle, 'o', size);
        circle[size] = '\0';
    }
    return circle;
}

void* create_square(int size) {
    char* square = malloc(size * size + 1);
    if (square) {
        memset(square, '*', size * size);
        square[size * size] = '\0';
    }
    return square;
}

void draw_shape(void* shape) {
    printf("%s\n", (char*)shape);
}

int main() {
    srand(time(NULL));
    int shape_type = rand() % 2;

    if (shape_type == 0) {
        factory = create_circle;
    } else {
        factory = create_square;
    }

    void* shape = factory(SIZE);
    draw_shape(shape);

    free(shape);
    return 0;
}
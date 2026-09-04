#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern

typedef struct {
    int (*generate)(void);
} ShapeFactory;

int square_generate(void) {
    return rand() % 100;
}

int circle_generate(void) {
    return rand() % 100;
}

ShapeFactory square_factory = {square_generate};
ShapeFactory circle_factory = {circle_generate};

// Strategy design pattern

typedef struct {
    void (*draw)(int size);
} DrawingStrategy;

void draw_square(int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

void draw_circle(int size) {
    for (int i = size; i >= -size; i--) {
        for (int j = size; j >= -size; j--) {
            if (i * i + j * j <= size * size) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

DrawingStrategy square_strategy = {draw_square};
DrawingStrategy circle_strategy = {draw_circle};

int main() {
    srand(time(NULL));

    ShapeFactory* shape_factory = rand() % 2 == 0 ? &square_factory : &circle_factory;
    DrawingStrategy* strategy = rand() % 2 == 0 ? &square_strategy : &circle_strategy;

    int size = shape_factory->generate();
    strategy->draw(size);

    return 0;
}
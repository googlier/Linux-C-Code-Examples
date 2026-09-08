#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int instance = 0;

int get_instance() {
    if (instance == 0) {
        instance = 1;
    }
    return instance;
}

// Factory Design Pattern
typedef void (*ShapeFactoryFunc)(int);

void create_circle(int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i == j || i + j == size - 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void create_square(int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("*");
        }
        printf("\n");
    }
}

void factory(int shape_type, int size) {
    if (shape_type == 1) {
        create_circle(size);
    } else if (shape_type == 2) {
        create_square(size);
    }
}

int main() {
    srand(time(0));

    int shape_type = rand() % 2 + 1;
    int size = rand() % SIZE + 1;

    printf("Shape Type: %d\n", shape_type);
    printf("Size: %d\n", size);

    factory(shape_type, size);

    return 0;
}
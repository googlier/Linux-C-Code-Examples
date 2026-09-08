#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Shape;

void createCircle(void) {
    printf("Creating Circle\n");
}

void createSquare(void) {
    printf("Creating Square\n");
}

Shape shapes[] = { { createCircle }, { createSquare } };

int main(void) {
    srand(time(NULL));
    int choice = rand() % 2;
    shapes[choice].create();
    return 0;
}
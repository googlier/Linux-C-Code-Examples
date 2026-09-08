#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Factory Design Pattern
typedef struct {
    int (*generate)(void);
} Shape;

int generateCircle(void) {
    return rand() % 100;
}

int generateSquare(void) {
    return rand() % 100;
}

Shape shapes[] = {
    {generateCircle},
    {generateSquare}
};

int main() {
    srand(time(NULL));

    int choice = rand() % 2;
    int shape = shapes[choice].generate();

    printf("Generated shape: %d\n", shape);

    return 0;
}
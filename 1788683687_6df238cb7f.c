#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Factory Method
typedef struct {
    int (*generateRandomNumber)(void);
} NumberGenerator;

NumberGenerator* getNumberGenerator(int type) {
    NumberGenerator* generator = (NumberGenerator*)malloc(sizeof(NumberGenerator));
    if (type == 1) {
        generator->generateRandomNumber = (int(*)())rand;
    } else if (type == 2) {
        generator->generateRandomNumber = (int(*)())random;
    } else {
        generator->generateRandomNumber = NULL;
    }
    return generator;
}

int main() {
    srand(time(NULL));

    NumberGenerator* generator = getNumberGenerator(1);

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = generator->generateRandomNumber() % 100;
    }

    printf("Random Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    free(generator);
    return 0;
}
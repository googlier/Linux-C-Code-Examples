#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Factory Pattern
typedef struct {
    int (*generate)(void);
} Generator;

int randomGenerator(void) {
    return rand() % MAX_NUM;
}

Generator createGenerator() {
    Generator g = {randomGenerator};
    return g;
}

int main() {
    srand(time(NULL));
    Generator gen = createGenerator();

    int randomNum = gen.generate();
    printf("Random number: %d\n", randomNum);

    return 0;
}
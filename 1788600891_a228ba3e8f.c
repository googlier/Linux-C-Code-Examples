#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define MAX_NUM 100

typedef struct {
    int number;
} NumberGenerator;

NumberGenerator* NumberGenerator_getInstance() {
    static NumberGenerator instance;
    instance.number = rand() % MAX_NUM;
    return &instance;
}

int main() {
    srand(time(NULL));
    NumberGenerator *generator = NumberGenerator_getInstance();
    printf("Random Number: %d\n", generator->number);
    return 0;
}
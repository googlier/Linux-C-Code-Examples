#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
} NumberGenerator;

NumberGenerator* numberGeneratorCreate() {
    NumberGenerator* generator = (NumberGenerator*)malloc(sizeof(NumberGenerator));
    generator->number = 0;
    return generator;
}

void numberGeneratorSet(NumberGenerator* generator, int number) {
    generator->number = number;
}

int numberGeneratorGet(NumberGenerator* generator) {
    return generator->number;
}

void numberGeneratorDestroy(NumberGenerator* generator) {
    free(generator);
}

int main() {
    srand(time(0));
    NumberGenerator* generator = numberGeneratorCreate();
    numberGeneratorSet(generator, rand() % 100);
    printf("Random number generated: %d\n", numberGeneratorGet(generator));
    numberGeneratorDestroy(generator);
    return 0;
}
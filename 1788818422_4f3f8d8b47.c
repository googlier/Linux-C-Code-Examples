#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Factory Design Pattern
typedef struct {
    void (*generate)(int*);
} Generator;

void randomGenerator(int* num) {
    *num = rand() % MAX_NUM + 1;
}

Generator* createRandomGenerator() {
    Generator* generator = (Generator*)malloc(sizeof(Generator));
    generator->generate = randomGenerator;
    return generator;
}

void destroyGenerator(Generator* generator) {
    free(generator);
}

int main() {
    srand(time(NULL));
    Generator* generator = createRandomGenerator();
    int num;
    generator->generate(&num);
    printf("Random number: %d\n", num);
    destroyGenerator(generator);
    return 0;
}
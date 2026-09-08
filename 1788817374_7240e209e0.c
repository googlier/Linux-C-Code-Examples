#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Pattern
typedef struct {
    int number;
} NumberGenerator;

NumberGenerator* NumberGenerator_GetInstance() {
    static NumberGenerator instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.number = rand() % MAX_NUM;
        initialized = 1;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*generate)();
} NumberGeneratorFactory;

void NumberGeneratorFactory_Create() {
    NumberGenerator* generator = NumberGenerator_GetInstance();
    printf("Generated Number: %d\n", generator->number);
}

int main() {
    NumberGeneratorFactory factory = {NumberGeneratorFactory_Create};
    factory.generate();
    return 0;
}
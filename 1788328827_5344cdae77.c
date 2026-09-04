#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static FILE* file = NULL;

FILE* getFileInstance(const char* filename) {
    if (file == NULL) {
        file = fopen(filename, "w");
    }
    return file;
}

void releaseFileInstance() {
    if (file != NULL) {
        fclose(file);
        file = NULL;
    }
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    fprintf(getFileInstance("output.txt"), "Strategy A: %d\n", num);
}

void strategyB(int num) {
    fprintf(getFileInstance("output.txt"), "Strategy B: %d\n", num);
}

Strategy strategies[] = { {strategyA}, {strategyB} };
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

// Context
void context(int num) {
    int index = rand() % strategyCount;
    strategies[index].execute(num);
}

int main() {
    srand(time(NULL));
    context(42);
    context(100);
    releaseFileInstance();
    return 0;
}
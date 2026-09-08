#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

Strategy* createStrategy(char* type) {
    if (strcmp(type, "add") == 0) {
        Strategy* strategy = malloc(sizeof(Strategy));
        strategy->execute = add;
        return strategy;
    } else if (strcmp(type, "subtract") == 0) {
        Strategy* strategy = malloc(sizeof(Strategy));
        strategy->execute = subtract;
        return strategy;
    }
    return NULL;
}

void runStrategy(Strategy* strategy, int a, int b) {
    if (strategy != NULL) {
        strategy->execute(a, b);
    } else {
        printf("Invalid strategy\n");
    }
}

int main() {
    srand(time(0));
    int a = rand() % 100;
    int b = rand() % 100;
    char* type = rand() % 2 == 0 ? "add" : "subtract";
    Strategy* strategy = createStrategy(type);
    runStrategy(strategy, a, b);
    free(strategy);
    return 0;
}
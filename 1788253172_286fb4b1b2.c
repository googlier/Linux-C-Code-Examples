#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* get_strategy(char* operation) {
    if (strcmp(operation, "add") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = add;
        return strategy;
    } else if (strcmp(operation, "subtract") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = subtract;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char operation[10];
    int a = rand() % 100;
    int b = rand() % 100;

    printf("Random operation: %d %s %d = ", a, operation, b);
    fgets(operation, sizeof(operation), stdin);
    operation[strcspn(operation, "\n")] = 0;

    Strategy* strategy = get_strategy(operation);
    if (strategy) {
        int result = strategy->execute(a, b);
        printf("Result: %d\n", result);
        free(strategy);
    } else {
        printf("Invalid operation\n");
    }

    return 0;
}
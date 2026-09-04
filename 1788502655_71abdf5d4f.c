#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Design Pattern: Strategy
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Executing Strategy A: %d\n", num * 2);
}

void strategyB(int num) {
    printf("Executing Strategy B: %d\n", num * 3);
}

Strategy* createStrategy(char* strategyType) {
    Strategy* strategy;
    if (strcmp(strategyType, "A") == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else if (strcmp(strategyType, "B") == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    } else {
        printf("Invalid strategy type\n");
        return NULL;
    }
    return strategy;
}

int main() {
    char strategyType;
    int num;

    printf("Enter strategy type (A or B): ");
    scanf("%c", &strategyType);

    printf("Enter a number: ");
    scanf("%d", &num);

    Strategy* strategy = createStrategy(&strategyType);
    if (strategy != NULL) {
        strategy->execute(num);
        free(strategy);
    }

    return 0;
}
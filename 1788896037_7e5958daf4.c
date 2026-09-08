#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void add(int* num) {
    *num += 10;
}

void subtract(int* num) {
    *num -= 10;
}

void multiply(int* num) {
    *num *= 10;
}

void divide(int* num) {
    *num /= 10;
}

// Context
void context(Strategy* strategy, int* num) {
    strategy->execute(num);
}

int main() {
    srand(time(NULL));

    int* num = getInstance();
    printf("Initial Value: %d\n", *num);

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int operation = rand() % 4;

    switch (operation) {
        case 0:
            strategy->execute = add;
            break;
        case 1:
            strategy->execute = subtract;
            break;
        case 2:
            strategy->execute = multiply;
            break;
        case 3:
            strategy->execute = divide;
            break;
    }

    context(strategy, num);
    printf("After Operation: %d\n", *num);

    freeInstance();
    free(strategy);

    return 0;
}
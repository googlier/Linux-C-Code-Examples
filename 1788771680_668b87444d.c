#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUM 100

typedef struct {
    int number;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.number = rand() % MAX_NUM;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void printEven(int num) {
    if (num % 2 == 0) {
        printf("%d ", num);
    }
}

void printOdd(int num) {
    if (num % 2 != 0) {
        printf("%d ", num);
    }
}

Strategy strategies[] = {
    {printEven},
    {printOdd}
};

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Random Number: %d\n", instance->number);

    int num = instance->number;
    printf("Even numbers up to %d: ", num);
    for (int i = 0; i <= num; i++) {
        strategies[0].execute(i);
    }
    printf("\nOdd numbers up to %d: ", num);
    for (int i = 0; i <= num; i++) {
        strategies[1].execute(i);
    }
    printf("\n");

    return 0;
}
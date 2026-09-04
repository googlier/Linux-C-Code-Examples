#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int instance = -1;
int* getInstance() {
    if (instance == -1) {
        instance = malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int add(int a) {
    return (*getInstance()) + a;
}

int subtract(int a) {
    return (*getInstance()) - a;
}

Strategy strategies[] = { { add }, { subtract } };

// Factory Design Pattern
Strategy* getStrategy(int choice) {
    if (choice >= 0 && choice < 2) {
        return &strategies[choice];
    }
    return NULL;
}

int main() {
    srand(time(0));

    int a = rand() % 100;
    int choice = rand() % 2;

    Strategy* strategy = getStrategy(choice);
    if (strategy) {
        int result = strategy->execute(a);
        printf("Result: %d\n", result);
    } else {
        printf("Invalid choice\n");
    }

    return 0;
}
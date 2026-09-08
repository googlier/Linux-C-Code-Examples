#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 100

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} NumberHolder;

NumberHolder* getInstance() {
    static NumberHolder* instance = NULL;
    if (instance == NULL) {
        instance = (NumberHolder*)malloc(sizeof(NumberHolder));
        instance->count = 0;
        srand(time(NULL));
        for (int i = 0; i < MAX_NUMBERS; i++) {
            instance->numbers[i] = rand() % 100;
        }
    }
    return instance;
}

// Problem: Generate and print 10 random numbers
int main() {
    NumberHolder* holder = getInstance();
    for (int i = 0; i < 10; i++) {
        printf("%d ", holder->numbers[rand() % holder->count]);
    }
    printf("\n");
    return 0;
}
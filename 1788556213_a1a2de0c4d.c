#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % MAX_NUM;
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
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: Number is %d\n", num);
}

void strategyB(int num) {
    printf("Strategy B: Number is %d\n", num * 2);
}

Strategy strategies[] = { {strategyA}, {strategyB} };

int main() {
    srand(time(NULL));
    int* number = getInstance();
    int index = rand() % 2;
    strategies[index].execute(*number);
    freeInstance();
    return 0;
}
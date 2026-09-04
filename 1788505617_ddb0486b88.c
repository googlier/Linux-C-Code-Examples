#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int data;
    int* numbers;
} NumberHolder;

NumberHolder* getInstance() {
    static NumberHolder* instance = NULL;
    if (instance == NULL) {
        instance = (NumberHolder*)malloc(sizeof(NumberHolder));
        instance->data = 0;
        instance->numbers = (int*)malloc(MAX_NUM * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < MAX_NUM; i++) {
            instance->numbers[i] = rand() % 100;
        }
    }
    return instance;
}

void freeInstance(NumberHolder* instance) {
    if (instance != NULL) {
        free(instance->numbers);
        free(instance);
    }
}

int main() {
    NumberHolder* holder = getInstance();
    printf("Random Number: %d\n", holder->numbers[rand() % MAX_NUM]);
    freeInstance(holder);
    return 0;
}
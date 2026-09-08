#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int number;
} NumberHolder;

typedef struct {
    NumberHolder *number;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->number = (NumberHolder*)malloc(sizeof(NumberHolder));
        instance->number->number = rand() % MAX_NUM + 1;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Random number: %d\n", singleton->number->number);
    free(singleton->number);
    free(singleton);
    return 0;
}
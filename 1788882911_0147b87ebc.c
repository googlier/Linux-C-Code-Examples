#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->value = rand() % MAX_NUM;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int addOne(int num) {
    return num + 1;
}

int subtractOne(int num) {
    return num - 1;
}

Strategy strategies[] = {
    {addOne},
    {subtractOne}
};

int main() {
    srand(time(NULL));
    Singleton *singletonInstance = getInstance();
    if (singletonInstance == NULL) {
        printf("Failed to create singleton instance\n");
        return 1;
    }

    int num = singletonInstance->value;
    printf("Original number: %d\n", num);

    int choice = rand() % 2;
    int result = strategies[choice].execute(num);
    printf("Result after applying strategy: %d\n", result);

    return 0;
}
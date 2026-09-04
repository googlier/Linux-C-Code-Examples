#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy design pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int num) {
    Singleton *singleton = getInstance();
    singleton->data += num;
}

void executeSubtract(int num) {
    Singleton *singleton = getInstance();
    singleton->data -= num;
}

Strategy strategies[] = {
    {executeAdd},
    {executeSubtract}
};

int main() {
    srand(time(NULL));

    int choice = rand() % 2;
    int num = rand() % 10;

    strategies[choice].execute(num);

    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}
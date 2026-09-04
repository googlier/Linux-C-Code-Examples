#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    setData(randomNumber);
    printf("Random Number: %d\n", getData());
    return 0;
}
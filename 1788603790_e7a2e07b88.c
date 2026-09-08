#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

void setData(int data) {
    Singleton* instance = getInstance();
    instance->data = data;
}

int getData() {
    Singleton* instance = getInstance();
    return instance->data;
}

// Problem: Generate a random number between 1 and 100 and store it in the Singleton instance
int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    setData(randomNumber);
    printf("Random Number: %d\n", getData());
    return 0;
}
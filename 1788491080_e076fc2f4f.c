#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
    int (*getData)(void);
} Singleton;

Singleton* getInstance(int initialData) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = initialData;
        instance->getData = (int (*)())getData;
    }
    return instance;
}

int getData(void) {
    Singleton* instance = getInstance(0);
    return instance->data;
}

void setData(int newData) {
    Singleton* instance = getInstance(0);
    instance->data = newData;
}

// Problem: Generate a random number between 1 and 100 and store it using the Singleton Pattern

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    setData(randomNumber);
    printf("Random Number: %d\n", getData());
    return 0;
}
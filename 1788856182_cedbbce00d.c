#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->count = 0;
    }
    return instance;
}

void setData(int value) {
    Singleton* instance = getInstance();
    instance->data = value;
    instance->count++;
}

int getData() {
    Singleton* instance = getInstance();
    return instance->data;
}

int getCount() {
    Singleton* instance = getInstance();
    return instance->count;
}

// Problem: Generate a random number between 1 and 100 and print it
int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    printf("Random Number: %d\n", randomNumber);
    return 0;
}
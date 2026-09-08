#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int (*getData)(void);
    void (*setData)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instance[count].data = 0;
        instance[count].getData = &getData;
        instance[count].setData = &setData;
        count++;
    }

    return instance;
}

int getData() {
    Singleton* instance = getInstance();
    return instance->data;
}

void setData(int value) {
    Singleton* instance = getInstance();
    instance->data = value;
}

// Problem: Implement a function to generate a random number between 1 and 100 and store it in a Singleton instance

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100 + 1;
    setData(randomValue);
    printf("Random value stored in Singleton: %d\n", getData());
    return 0;
}
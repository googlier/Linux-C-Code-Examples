#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern
typedef struct {
    int data[MAX];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void initSingleton() {
    Singleton* instance = getInstance();
    instance->count = 0;
    srand(time(NULL));
}

int getRandomNumber() {
    Singleton* instance = getInstance();
    if (instance->count >= MAX) {
        printf("Buffer overflow!\n");
        return -1;
    }
    int num = rand();
    instance->data[instance->count++] = num;
    return num;
}

int main() {
    initSingleton();
    for (int i = 0; i < 15; i++) {
        printf("Random number: %d\n", getRandomNumber());
    }
    return 0;
}
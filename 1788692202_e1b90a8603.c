#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCE) {
        instance.data = rand();
        instance.count = 1;
        instance_count++;
    }
    return &instance;
}

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int randomNumber = singleton->data % 100 + 1;
    printf("Random Number: %d\n", randomNumber);
    return 0;
}
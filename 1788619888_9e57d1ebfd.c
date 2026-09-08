#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Implement a function to calculate the sum of numbers in a given range using a Singleton pattern
int sumInRange(int start, int end) {
    struct Singleton* singleton = getInstance();
    int sum = 0;
    for (int i = start; i <= end; i++) {
        sum += i + singleton->data;
    }
    return sum;
}

int main() {
    srand(time(NULL));
    int start = rand() % 50;
    int end = start + rand() % 50;
    printf("Sum of numbers from %d to %d: %d\n", start, end, sumInRange(start, end));
    freeInstance();
    return 0;
}
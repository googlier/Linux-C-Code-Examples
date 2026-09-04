#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[SIZE];
    int count;
    int (*add)(struct Singleton*, int);
    int (*getSum)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0};
    if (instance.count == 0) {
        instance.add = (int (*)(struct Singleton*, int))add;
        instance.getSum = (int (*)(struct Singleton*))getSum;
        instance.count = 1;
    }
    return &instance;
}

int add(Singleton* s, int value) {
    if (s->count < SIZE) {
        s->data[s->count++] = value;
        return 1;
    }
    return 0;
}

int getSum(Singleton* s) {
    int sum = 0;
    for (int i = 0; i < s->count; i++) {
        sum += s->data[i];
    }
    return sum;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();

    for (int i = 0; i < SIZE; i++) {
        int value = rand() % 100;
        if (singleton->add(singleton, value)) {
            printf("Added value: %d\n", value);
        } else {
            printf("Failed to add value: %d\n", value);
        }
    }

    printf("Sum of all added values: %d\n", singleton->getSum(singleton));

    return 0;
}
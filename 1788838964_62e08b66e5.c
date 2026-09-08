#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Pattern
typedef struct {
    int data[MAX];
    int count;
    int (*add)(struct Singleton*, int);
    int (*getSum)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        instance.add = &addData;
        instance.getSum = &getSumData;
        initialized = 1;
    }
    return &instance;
}

int addData(Singleton* self, int value) {
    if (self->count < MAX) {
        self->data[self->count++] = value;
        return 0;
    }
    return -1;
}

int getSumData(Singleton* self) {
    int sum = 0;
    for (int i = 0; i < self->count; i++) {
        sum += self->data[i];
    }
    return sum;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();

    for (int i = 0; i < 15; i++) {
        int value = rand() % 100;
        if (singleton->add(singleton, value) == 0) {
            printf("Added: %d\n", value);
        } else {
            printf("Failed to add: %d\n", value);
        }
    }

    printf("Sum of elements: %d\n", singleton->getSum(singleton));

    return 0;
}
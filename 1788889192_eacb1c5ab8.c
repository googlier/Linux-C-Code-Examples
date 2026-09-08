#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_THREADS 5

typedef struct {
    int data[MAX_THREADS];
    int count;
    int lock;
} ThreadSafeStorage;

ThreadSafeStorage* getInstance() {
    static ThreadSafeStorage instance;
    instance.count = 0;
    instance.lock = 0;
    return &instance;
}

void addData(int value) {
    ThreadSafeStorage* instance = getInstance();
    while (__sync_lock_test_and_set(&instance->lock, 1));
    if (instance->count < MAX_THREADS) {
        instance->data[instance->count++] = value;
    }
    __sync_lock_release(&instance->lock);
}

void printData() {
    ThreadSafeStorage* instance = getInstance();
    while (__sync_lock_test_and_set(&instance->lock, 1));
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
    __sync_lock_release(&instance->lock);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        addData(rand() % 100);
    }
    printData();
    return 0;
}
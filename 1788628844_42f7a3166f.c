#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.instance = &instance;
        instance.data = rand() % 100;
        initialized = 1;
    }
    return instance.instance;
}

void* producer(void* arg) {
    Singleton* singleton = getSingletonInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        singleton->data = rand() % 100;
    }
    return NULL;
}

void* consumer(void* arg) {
    Singleton* singleton = getSingletonInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Data: %d\n", singleton->data);
    }
    return NULL;
}

int main() {
    srand(time(0));

    pthread_t producer_thread, consumer_thread;

    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    return 0;
}
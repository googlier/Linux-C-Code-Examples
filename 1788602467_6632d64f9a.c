#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a thread-safe Singleton class in C using POSIX threads

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

    if (instance == NULL) {
        pthread_mutex_lock(&mutex);
        if (instance == NULL) {
            instance = (Singleton *)malloc(sizeof(Singleton));
            instance->data = data;
            instance->instance = instance;
        }
        pthread_mutex_unlock(&mutex);
    }

    return instance;
}

int main() {
    srand(time(0));
    int data = rand() % 100;

    Singleton *singleton1 = getInstance(data);
    Singleton *singleton2 = getInstance(data);

    if (singleton1 == singleton2) {
        printf("Singleton works correctly: Both instances point to the same address\n");
    } else {
        printf("Singleton does not work correctly: Instances point to different addresses\n");
    }

    return 0;
}
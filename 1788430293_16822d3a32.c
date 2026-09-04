#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE struct Singleton
INSTANCE* getInstance();

INSTANCE* instance = NULL;

INSTANCE* getInstance() {
    if (instance == NULL) {
        instance = (INSTANCE*)malloc(sizeof(INSTANCE));
        // Initialize instance members here
    }
    return instance;
}

// Problem: Implement a simple producer-consumer scenario using the Singleton pattern

typedef struct {
    int value;
    int consumed;
} Buffer;

Buffer buffer;

void* producer(void* arg) {
    while (1) {
        buffer.value = rand() % 100;
        buffer.consumed = 0;
        printf("Produced: %d\n", buffer.value);
        sleep(1);
    }
    return NULL;
}

void* consumer(void* arg) {
    while (1) {
        if (buffer.consumed == 0) {
            printf("Consumed: %d\n", buffer.value);
            buffer.consumed = 1;
        }
        sleep(1);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t producerThread, consumerThread;

    pthread_create(&producerThread, NULL, producer, NULL);
    pthread_create(&consumerThread, NULL, consumer, NULL);

    pthread_join(producerThread, NULL);
    pthread_join(consumerThread, NULL);

    return 0;
}
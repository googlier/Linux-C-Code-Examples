#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* factory(const char* type) {
    if (strcmp(type, "producer") == 0) {
        return (void*)malloc(sizeof(int) * SIZE);
    } else if (strcmp(type, "consumer") == 0) {
        return (void*)malloc(sizeof(int) * SIZE);
    }
    return NULL;
}

void* producer(void* data) {
    int* buffer = (int*)data;
    for (int i = 0; i < SIZE; i++) {
        buffer[i] = rand() % 100;
        printf("Produced: %d\n", buffer[i]);
    }
    return NULL;
}

void* consumer(void* data) {
    int* buffer = (int*)data;
    for (int i = 0; i < SIZE; i++) {
        printf("Consumed: %d\n", buffer[i]);
    }
    free(data);
    return NULL;
}

int main() {
    srand(time(NULL));
    void* producerData = factory("producer");
    void* consumerData = factory("consumer");

    producer(producerData);
    consumer(consumerData);

    return 0;
}
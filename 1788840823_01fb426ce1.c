#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_BUFFER_SIZE 100

typedef struct {
    int buffer[MAX_BUFFER_SIZE];
    int count;
} SingletonBuffer;

SingletonBuffer* getInstance() {
    static SingletonBuffer* instance = NULL;
    if (instance == NULL) {
        instance = (SingletonBuffer*)malloc(sizeof(SingletonBuffer));
        instance->count = 0;
    }
    return instance;
}

void insert(int value) {
    SingletonBuffer* instance = getInstance();
    if (instance->count < MAX_BUFFER_SIZE) {
        instance->buffer[instance->count++] = value;
    }
}

int get(int index) {
    SingletonBuffer* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->buffer[index];
    }
    return -1; // Invalid index
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    insert(value);
    printf("Inserted value: %d\n", value);
    printf("Retrieved value: %d\n", get(0));
    return 0;
}
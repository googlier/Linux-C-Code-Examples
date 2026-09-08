#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_BUFFER_SIZE 100

typedef struct {
    int buffer[MAX_BUFFER_SIZE];
    int count;
} Singleton;

Singleton* SingletonInstance = NULL;

Singleton* getInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = (Singleton*)malloc(sizeof(Singleton));
        if (SingletonInstance == NULL) {
            return NULL;
        }
        SingletonInstance->count = 0;
    }
    return SingletonInstance;
}

void insert(int value) {
    Singleton* instance = getInstance();
    if (instance != NULL && instance->count < MAX_BUFFER_SIZE) {
        instance->buffer[instance->count++] = value;
    }
}

void display() {
    Singleton* instance = getInstance();
    if (instance != NULL) {
        for (int i = 0; i < instance->count; i++) {
            printf("%d ", instance->buffer[i]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        insert(rand() % 100);
    }
    display();
    return 0;
}
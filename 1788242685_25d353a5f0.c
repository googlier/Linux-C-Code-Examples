#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data[MAX_OBJECTS];
    int count;
    int next;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->count = 0;
        instance->next = 0;
    }
    return instance;
}

int SingletonAdd(int value) {
    Singleton* instance = SingletonGetInstance();
    if (instance == NULL) {
        return -1;
    }
    if (instance->count < MAX_OBJECTS) {
        instance->data[instance->count++] = value;
        return 0;
    }
    return -1;
}

void SingletonPrint() {
    Singleton* instance = SingletonGetInstance();
    if (instance == NULL) {
        return;
    }
    printf("Singleton Data:\n");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        if (SingletonAdd(rand() % 100) != 0) {
            printf("Failed to add value to Singleton\n");
        }
    }
    SingletonPrint();
    return 0;
}
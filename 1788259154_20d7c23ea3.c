#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern Implementation

#define MAX_INSTANCES 5

typedef struct Singleton {
    int data;
    struct Singleton* (*GetInstance)();
    void (*SetData)(int);
    int (*GetData)();
    struct Singleton* instances[MAX_INSTANCES];
} Singleton;

Singleton* SingletonGetInstance();
void SingletonSetData(int data);
int SingletonGetData();

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->GetInstance = SingletonGetInstance;
        instance->SetData = SingletonSetData;
        instance->GetData = SingletonGetData;
        for (int i = 0; i < MAX_INSTANCES; i++) {
            instance->instances[i] = NULL;
        }
    }
    return instance;
}

void SingletonSetData(int data) {
    Singleton* instance = SingletonGetInstance();
    instance->data = data;
}

int SingletonGetData() {
    Singleton* instance = SingletonGetInstance();
    return instance->data;
}

// Problem: Implement a function to create a new instance of a Singleton pattern

int main() {
    SingletonSetData(10);
    printf("Data: %d\n", SingletonGetData());
    return 0;
}
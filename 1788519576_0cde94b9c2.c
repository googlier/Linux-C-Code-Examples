#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int value;
    int index;
} Object;

Object* SingletonObject[MAX_OBJECTS];
int SingletonCount = 0;

Object* GetSingletonObject(int value) {
    for (int i = 0; i < SingletonCount; i++) {
        if (SingletonObject[i]->value == value) {
            return SingletonObject[i];
        }
    }
    if (SingletonCount >= MAX_OBJECTS) {
        printf("Singleton limit reached\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->value = value;
    obj->index = SingletonCount;
    SingletonObject[SingletonCount++] = obj;
    return obj;
}

void FreeSingletonObjects() {
    for (int i = 0; i < SingletonCount; i++) {
        free(SingletonObject[i]);
    }
    SingletonCount = 0;
}

// Problem: Generate a random number and ensure it's unique using Singleton pattern

int GenerateUniqueRandomNumber() {
    srand(time(NULL));
    int value;
    do {
        value = rand() % 100; // Generate a random number between 0 and 99
    } while (GetSingletonObject(value) != NULL);
    return value;
}

int main() {
    int uniqueNumber = GenerateUniqueRandomNumber();
    printf("Unique random number: %d\n", uniqueNumber);
    FreeSingletonObjects();
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;
struct Singleton {
    int data;
    struct Singleton* (*GetInstance)();
};

struct Singleton* GetSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
        instance->GetInstance = GetSingletonInstance;
    }
    return instance;
}

void SetData(int value) {
    GetSingletonInstance()->data = value;
}

int GetData() {
    return GetSingletonInstance()->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    SetData(randomValue);
    printf("Random value stored in Singleton: %d\n", GetData());
    return 0;
}
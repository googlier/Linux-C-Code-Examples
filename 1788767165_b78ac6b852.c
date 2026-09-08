#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define Singleton(type) \
    static type* instance = NULL; \
    type* getInstance() { \
        if(instance == NULL) { \
            instance = (type*)malloc(sizeof(type)); \
        } \
        return instance; \
    }

typedef struct {
    int data;
} Data;

Singleton(Data)

void setData(int value) {
    getInstance()->data = value;
}

int getData() {
    return getInstance()->data;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    setData(randomValue);
    printf("Random Value: %d\n", getData());
    return 0;
}
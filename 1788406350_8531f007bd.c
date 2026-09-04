#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton pattern implementation
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setSingletonData(int value) {
    getInstance()->data = value;
}

int getSingletonData() {
    return getInstance()->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % ARRAY_SIZE;
    
    setSingletonData(randomValue);
    printf("Singleton Data: %d\n", getSingletonData());
    
    return 0;
}
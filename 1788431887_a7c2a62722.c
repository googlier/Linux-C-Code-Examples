#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton instance;
    static int isInitialized = 0;
    if (!isInitialized) {
        instance.data = newData;
        instance.instance = &instance;
        isInitialized = 1;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton *singletonInstance = getInstance(randomData);
    printf("Singleton data: %d\n", singletonInstance->data);
    return 0;
}
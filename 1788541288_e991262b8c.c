#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton(void* instance, void (*createInstance)()) {
    static void* instancePtr = NULL;
    if (instancePtr == NULL) {
        instancePtr = createInstance();
    }
    return instancePtr;
}

typedef struct {
    int data;
} MySingleton;

MySingleton* createMySingleton() {
    MySingleton* instance = (MySingleton*)malloc(sizeof(MySingleton));
    instance->data = rand() % 100;
    return instance;
}

int main() {
    srand(time(NULL));
    MySingleton* singleton = (MySingleton*)Singleton(singleton, createMySingleton);
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}
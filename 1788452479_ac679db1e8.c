#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* SingletonGetInstance() {
    static int instance = 0;
    static int initialized = 0;
    if (!initialized) {
        instance = rand() % MAX;
        initialized = 1;
    }
    return (void*)instance;
}

int main() {
    srand(time(NULL));
    int* instance1 = (int*)SingletonGetInstance();
    int* instance2 = (int*)SingletonGetInstance();
    if (*instance1 == *instance2) {
        printf("Singleton pattern works correctly. Instance values: %d, %d\n", *instance1, *instance2);
    } else {
        printf("Singleton pattern fails. Instance values: %d, %d\n", *instance1, *instance2);
    }
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* SingletonInstance = NULL;

void* GetSingleton() {
    if (SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(int));
        * (int*)SingletonInstance = rand() % 100;
    }
    return SingletonInstance;
}

int main() {
    srand(time(NULL));
    printf("Singleton Value: %d\n", *(int*)GetSingleton());
    printf("Singleton Value: %d\n", *(int*)GetSingleton());
    return 0;
}
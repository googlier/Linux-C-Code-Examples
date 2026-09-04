#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton_GetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int* instance1 = (int*)Singleton_GetInstance();
    int* instance2 = (int*)Singleton_GetInstance();
    *instance1 = rand() % 100;
    printf("Random number: %d\n", *instance2);
    return 0;
}
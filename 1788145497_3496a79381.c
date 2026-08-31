#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        srand(time(0));
        *((int*)instance) = rand() % 100;
    }
    return instance;
}

int main() {
    int* singletonInstance = (int*)SingletonGetInstance();
    printf("Singleton Instance Value: %d\n", *singletonInstance);
    return 0;
}
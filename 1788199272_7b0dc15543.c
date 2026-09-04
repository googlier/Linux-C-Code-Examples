#include <stdio.h>
#include <stdlib.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        *(int*)instance = 42;
    }
    return instance;
}

int main() {
    void* singletonInstance = SingletonGetInstance();
    printf("Singleton value: %d\n", *(int*)singletonInstance);
    return 0;
}
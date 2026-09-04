#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        if (instance == NULL) {
            exit(1);
        }
    }
    return instance;
}

void SingletonFreeInstance(void* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    printf("Random number: %d\n", random_number);
    void* instance = SingletonGetInstance();
    printf("Singleton instance address: %p\n", instance);
    SingletonFreeInstance(instance);
    return 0;
}
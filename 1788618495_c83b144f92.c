#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;

    printf("Generated random number: %d\n", num);

    void* instance = SingletonGetInstance();
    printf("Singleton instance address: %p\n", instance);

    return 0;
}
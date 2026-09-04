#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

int main() {
    srand(time(NULL));

    int* singletonInstance = (int*)SingletonGetInstance();

    if (*singletonInstance == 0) {
        *singletonInstance = rand();
    }

    printf("Singleton instance value: %d\n", *singletonInstance);

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    void* instance = singletonGetInstance();
    printf("Singleton instance address: %p\n", instance);
    printf("Random number: %d\n", random_number);
    return 0;
}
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
        // Initialize singleton instance here
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomNum = rand() % 100;

    printf("Random number: %d\n", randomNum);

    void* singleton = singletonGetInstance();
    printf("Singleton instance address: %p\n", singleton);

    return 0;
}
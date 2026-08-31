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
    int number = rand() % 100 + 1;

    void* instance = SingletonGetInstance();
    if (instance == NULL) {
        printf("Singleton instance created with number: %d\n", number);
    } else {
        printf("Singleton instance already exists with number: %d\n", number);
    }

    return 0;
}
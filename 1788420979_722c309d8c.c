#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonInstance = NULL;

void* SingletonGetInstance() {
    if(SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(void));
    }
    return SingletonInstance;
}

void SingletonDestroy() {
    if(SingletonInstance != NULL) {
        free(SingletonInstance);
        SingletonInstance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int number = rand() % 100;

    if(SingletonGetInstance() == NULL) {
        printf("Singleton instance created, number: %d\n", number);
    } else {
        printf("Singleton instance already exists\n");
    }

    SingletonDestroy();

    if(SingletonGetInstance() == NULL) {
        printf("Singleton instance recreated, number: %d\n", number);
    } else {
        printf("Singleton instance already exists\n");
    }

    return 0;
}
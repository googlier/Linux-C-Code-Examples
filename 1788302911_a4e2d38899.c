#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void));
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int random = rand() % 100;

    if (random < 50) {
        printf("Singleton instance created\n");
        SingletonGetInstance();
    } else {
        printf("Singleton instance already exists\n");
        SingletonGetInstance();
    }

    return 0;
}
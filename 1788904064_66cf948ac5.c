#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void));
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;

    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Both instances are the same (Singleton pattern)\n");
    } else {
        printf("Instances are different\n");
    }

    printf("Random number: %d\n", randomNumber);

    return 0;
}
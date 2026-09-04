#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void (*createInstance)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = createInstance();
    }
    return instance;
}

void CreateInstance() {
    printf("Instance created\n");
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        SingletonGetInstance(CreateInstance);
    } else {
        printf("Instance already created\n");
    }

    return 0;
}
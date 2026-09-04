#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void (*CreateInstance)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = CreateInstance();
    }
    return instance;
}

void CreateMyInstance() {
    printf("Creating instance\n");
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        SingletonGetInstance(CreateMyInstance);
    } else {
        SingletonGetInstance(CreateMyInstance);
    }

    return 0;
}
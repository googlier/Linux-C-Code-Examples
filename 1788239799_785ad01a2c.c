#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton(void* (*createInstance)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = createInstance();
    }
    return instance;
}

void* CreateInstance() {
    static int count = 0;
    printf("Instance created: %d\n", count);
    count++;
    return NULL;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    if (choice == 0) {
        Singleton(CreateInstance);
    } else if (choice == 1) {
        CreateInstance();
    } else {
        printf("No instance created\n");
    }

    return 0;
}
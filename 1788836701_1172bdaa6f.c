#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void* (*creator)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = creator();
    }
    return instance;
}

void* CreateMySingleton() {
    static int data = 42;
    printf("Singleton data: %d\n", data);
    return &data;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    if (choice == 0) {
        SingletonGetInstance(CreateMySingleton);
    } else {
        SingletonGetInstance(CreateMySingleton);
    }
    return 0;
}
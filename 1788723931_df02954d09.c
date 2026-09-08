#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        if (instance != NULL) {
            printf("Singleton instance created\n");
        } else {
            printf("Failed to create Singleton instance\n");
        }
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3;
    switch (choice) {
        case 0:
            printf("Using Singleton design pattern\n");
            void* instance = SingletonGetInstance();
            break;
        case 1:
            printf("Using Factory design pattern\n");
            // Factory code here
            break;
        case 2:
            printf("Using Observer design pattern\n");
            // Observer code here
            break;
    }
    return 0;
}
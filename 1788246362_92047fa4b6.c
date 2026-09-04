#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        *instance = "Singleton Instance";
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        printf("Using Singleton Pattern\n");
        void* instance = singletonGetInstance();
        printf("%s\n", (char*)instance);
    } else {
        printf("Using Factory Pattern\n");
        void* instance = malloc(sizeof(void*));
        *instance = "Factory Instance";
        printf("%s\n", (char*)instance);
        free(instance);
    }

    return 0;
}
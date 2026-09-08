#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Strategy(void* context) {
    return context;
}

void* Context(void* strategy) {
    return strategy;
}

void* Client() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        void* strategy = Strategy(NULL);
        void* context = Context(strategy);
        printf("Strategy: NULL\n");
        printf("Context: %p\n", context);
    } else {
        void* strategy = Strategy("Hello, World!");
        void* context = Context(strategy);
        printf("Strategy: Hello, World!\n");
        printf("Context: %p\n", context);
    }
    return NULL;
}

int main() {
    Client();
    return 0;
}
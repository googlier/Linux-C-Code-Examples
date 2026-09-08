#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factoryMethod(int choice) {
    if (choice == 1) {
        return (void*)malloc(sizeof(int));
    } else if (choice == 2) {
        return (void*)malloc(sizeof(float));
    } else {
        return (void*)malloc(sizeof(double));
    }
}

void* prototypePattern(int type) {
    void* prototype = factoryMethod(type);
    return prototype;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3 + 1;
    void* instance = prototypePattern(choice);
    free(instance);
    return 0;
}
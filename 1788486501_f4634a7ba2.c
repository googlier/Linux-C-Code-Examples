#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        * (void**) instance = SingletonGetInstance();
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    printf("Random Number: %d\n", randomNumber);
    return 0;
}
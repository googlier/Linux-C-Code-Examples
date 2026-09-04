#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* SingletonGetInstance() {
    static int instance = 0;
    if (instance == 0) {
        instance = 1;
        return (void*)1;
    }
    return NULL;
}

int main() {
    srand(time(0));
    int random_number = rand() % (MAX + 1);

    printf("Random Number: %d\n", random_number);

    void* instance = SingletonGetInstance();
    if (instance != NULL) {
        printf("Singleton Instance Created\n");
    } else {
        printf("Singleton Instance Already Exists\n");
    }

    return 0;
}
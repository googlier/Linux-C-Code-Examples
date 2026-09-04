#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* SingletonGetInstance(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void));
    }
    return instance;
}

int main() {
    srand(time(NULL));

    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton works\n");
    } else {
        printf("Singleton fails\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}
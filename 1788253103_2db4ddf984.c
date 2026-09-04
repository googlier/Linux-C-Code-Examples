#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton(void* arg) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* ptr1 = Singleton(NULL);
    void* ptr2 = Singleton(NULL);
    if (ptr1 == ptr2) {
        printf("Singleton works\n");
    } else {
        printf("Singleton failed\n");
    }
    return 0;
}
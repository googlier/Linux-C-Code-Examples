#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    if (s1 == s2) {
        printf("Singleton pattern works! Both variables point to the same instance.\n");
    } else {
        printf("Singleton pattern failed! Variables point to different instances.\n");
    }

    printf("Data in Singleton: %d\n", s1->data);

    free(s1);
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));

    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("s1 data: %d\n", s1->data);
    printf("s2 data: %d\n", s2->data);

    if (s1 == s2) {
        printf("Both pointers point to the same instance\n");
    } else {
        printf("Both pointers point to different instances\n");
    }

    free(s1);
    free(s2);

    return 0;
}
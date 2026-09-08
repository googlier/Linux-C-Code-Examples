#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("Singleton instance value: %d\n", s1->instance);
    printf("Singleton instance value: %d\n", s2->instance);

    if (s1 == s2) {
        printf("Both variables point to the same instance\n");
    } else {
        printf("Both variables point to different instances\n");
    }

    free(s1);
    free(s2);

    return 0;
}
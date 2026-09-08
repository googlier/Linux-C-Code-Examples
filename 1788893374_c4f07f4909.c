#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance() {
    static Singleton *instance[MAX_INSTANCES] = {NULL};
    static int count = 0;

    if (count < MAX_INSTANCES) {
        if (instance[count] == NULL) {
            instance[count] = (Singleton*)malloc(sizeof(Singleton));
            instance[count]->data = rand() % 100;
        }
        count++;
        return instance[count-1];
    } else {
        printf("Max instances reached!\n");
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    Singleton *s1 = getInstance();
    Singleton *s2 = getInstance();

    printf("s1 data: %d\n", s1->data);
    printf("s2 data: %d\n", s2->data);

    if (s1 == s2) {
        printf("Singleton pattern enforced!\n");
    } else {
        printf("Singleton pattern violated!\n");
    }

    for (int i = 0; i < MAX_INSTANCES; i++) {
        free(s1->instance[i]);
    }

    return 0;
}
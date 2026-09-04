#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance[MAX_INSTANCES] = { NULL };

Singleton* getInstance() {
    static int count = 0;
    if (count < MAX_INSTANCES) {
        if (instance[count] == NULL) {
            instance[count] = (Singleton*)malloc(sizeof(Singleton));
            instance[count]->data = rand() % 100;
        }
        count++;
        return instance[count - 1];
    }
    return NULL;
}

void freeInstance(Singleton* s) {
    free(s);
}

int main() {
    srand(time(NULL));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();
    Singleton* s3 = getInstance();

    printf("Data in s1: %d\n", s1->data);
    printf("Data in s2: %d\n", s2->data);
    printf("Data in s3: %d\n", s3->data);

    freeInstance(s1);
    freeInstance(s2);
    freeInstance(s3);

    return 0;
}
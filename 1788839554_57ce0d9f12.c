#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 5
typedef struct Singleton {
    int data;
    struct Singleton *instance[MAX_OBJECTS];
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance[MAX_OBJECTS] = {0};
    static int count = 0;

    if (count < MAX_OBJECTS) {
        instance[count] = (Singleton*)malloc(sizeof(Singleton));
        instance[count]->data = value;
        instance[count]->instance[0] = instance[count];
        count++;
    }

    return instance[0];
}

void display(Singleton *obj) {
    printf("Data: %d\n", obj->data);
}

int main() {
    srand(time(0));

    Singleton *obj1 = getInstance(rand() % 100);
    Singleton *obj2 = getInstance(rand() % 100);

    display(obj1);
    display(obj2);

    if (obj1 == obj2) {
        printf("Both objects are the same\n");
    } else {
        printf("Objects are different\n");
    }

    free(obj1->instance[0]);
    free(obj2->instance[0]);

    return 0;
}
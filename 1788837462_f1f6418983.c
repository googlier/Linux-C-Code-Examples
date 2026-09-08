#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        if (instance[count] == NULL) {
            instance[count] = (Singleton *)malloc(sizeof(Singleton));
            instance[count]->data = data;
            instance[count]->instance = instance[count];
        }
        count++;
        return instance[count - 1];
    } else {
        return instance[0];
    }
}

// Function to generate random numbers
int randomNum(int lower, int upper) {
    srand(time(0));
    return (rand() % (upper - lower + 1)) + lower;
}

int main() {
    int data1 = randomNum(1, 100);
    int data2 = randomNum(1, 100);

    Singleton *singleton1 = getInstance(data1);
    Singleton *singleton2 = getInstance(data2);

    printf("Singleton1 Data: %d\n", singleton1->data);
    printf("Singleton2 Data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both singletons are the same instance.\n");
    } else {
        printf("Both singletons are different instances.\n");
    }

    return 0;
}
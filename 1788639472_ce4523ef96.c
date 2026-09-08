#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
#define SingletonClass(type) \
    typedef struct { \
        type data; \
    } type##Singleton; \
    type##Singleton* type##SingletonGetInstance() { \
        static type##Singleton instance; \
        return &instance; \
    }

SingletonClass(MyData)

int main() {
    srand(time(NULL));

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    MyDataSingletonGetInstance()->data = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        MyDataSingletonGetInstance()->data += array[i];
    }

    printf("Sum of array elements: %d\n", MyDataSingletonGetInstance()->data);

    return 0;
}
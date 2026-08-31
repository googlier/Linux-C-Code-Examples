#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClass(name) \
typedef struct { \
    void (*getInstance)(void); \
    void (*doSomething)(void); \
} name; \
\
name instance; \
\
void instance_getInstance(void) { \
    static name instance = { \
        .getInstance = instance_getInstance, \
        .doSomething = instance_doSomething \
    }; \
    if (instance.getInstance == instance_getInstance) { \
        instance.doSomething = instance_doSomething; \
        instance.getInstance = instance_getInstance; \
    } \
    printf("Instance created\n"); \
} \
\
void instance_doSomething(void) { \
    printf("Doing something\n"); \
} \
\
void name_getInstance(void) { \
    instance_getInstance(); \
} \
\
void name_doSomething(void) { \
    instance_doSomething(); \
}

SingletonClass(MySingleton)

int main(void) {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice) {
        MySingleton_getInstance();
        MySingleton_doSomething();
    } else {
        printf("No operation\n");
    }

    return 0;
}
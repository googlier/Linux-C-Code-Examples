#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* SingletonGetInstance(void);
void SingletonFreeInstance(void);
void SingletonDoSomething(void);

static void* instance = NULL;

typedef struct {
    void (*do_something)(void);
} Singleton;

void* SingletonGetInstance(void) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->do_something = SingletonDoSomething;
    }
    return instance;
}

void SingletonFreeInstance(void) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

void SingletonDoSomething(void) {
    printf("Singleton instance doing something\n");
}

int main(void) {
    srand(time(NULL));
    int choice = rand() % 3;

    switch (choice) {
        case 0:
            SingletonGetInstance()->do_something();
            break;
        case 1:
            SingletonGetInstance()->do_something();
            SingletonFreeInstance();
            break;
        case 2:
            SingletonFreeInstance();
            break;
        default:
            break;
    }

    return 0;
}
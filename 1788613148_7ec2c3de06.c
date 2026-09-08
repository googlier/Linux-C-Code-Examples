#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;

    struct Singleton() {
        data = rand() % 100;
    }

    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    int getData() {
        return data;
    }
};

struct Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    int max = array[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }

    struct Singleton* singleton = Singleton::getInstance();
    int singletonData = singleton->getData();

    printf("Max element in array: %d\n", max);
    printf("Singleton data: %d\n", singletonData);

    return 0;
}
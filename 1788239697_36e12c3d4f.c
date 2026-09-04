#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;
struct Singleton {
    int data;
    struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->data = rand() % 100;
        }
        return instance;
    }
    void setData(int newData) {
        instance->data = newData;
    }
    int getData() {
        return instance->data;
    }
};

int main() {
    srand(time(NULL));
    struct Singleton* singleton = Singleton::getInstance();
    printf("Initial data: %d\n", singleton->getData());

    // Change data using another instance
    struct Singleton* singleton2 = Singleton::getInstance();
    singleton2->setData(rand() % 100);
    printf("Changed data: %d\n", singleton->getData());

    // Clean up
    free(instance);

    return 0;
}
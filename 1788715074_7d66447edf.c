#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->data = 0;
        }
        return instance;
    }
    void setData(int d) {
        instance->data = d;
    }
    int getData() {
        return instance->data;
    }
};

int main() {
    struct Singleton* s1 = s1->getInstance();
    s1->setData(10);
    printf("Data: %d\n", s1->getData());
    return 0;
}
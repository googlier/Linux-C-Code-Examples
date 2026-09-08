#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void* operator_new(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void operator_delete(void* ptr) {
    free(ptr);
}

class Singleton {
private:
    static Singleton* instance;
    int data;

    Singleton() {
        data = rand() % 100;
    }

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    int getData() {
        return data;
    }
};

Singleton* Singleton::instance = NULL;

int main() {
    srand(time(0));
    Singleton* s1 = Singleton::getInstance();
    Singleton* s2 = Singleton::getInstance();

    printf("Data: %d\n", s1->getData());
    printf("Data: %d\n", s2->getData());

    return 0;
}
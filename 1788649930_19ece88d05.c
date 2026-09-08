#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
#define INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    int data[ARRAY_SIZE];
    Singleton() {
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            data[i] = rand() % 100;
        }
    }
public:
    INSTANCE {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    ~Singleton() {
        delete[] data;
    }
    int getElement(int index) {
        if (index >= 0 && index < ARRAY_SIZE) {
            return data[index];
        }
        return -1;
    }
};

int main() {
    Singleton* singleton = Singleton::INSTANCE();
    int index = rand() % ARRAY_SIZE;
    printf("Element at index %d: %d\n", index, singleton->getElement(index));
    return 0;
}
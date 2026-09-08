#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

class Singleton {
private:
    static Singleton* instance;
    int* data;

    Singleton() {
        data = (int*)malloc(sizeof(int) * MAX_VALUE);
        srand(time(NULL));
        for (int i = 0; i < MAX_VALUE; i++) {
            data[i] = rand() % 1000;
        }
    }

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    int getValue(int index) {
        if (index < 0 || index >= MAX_VALUE) {
            return -1;
        }
        return data[index];
    }

    ~Singleton() {
        free(data);
    }
};

Singleton* Singleton::instance = NULL;

// Problem: Find the maximum value in the singleton's data array

int main() {
    Singleton* singleton = Singleton::getInstance();
    int max = INT_MIN;
    for (int i = 0; i < MAX_VALUE; i++) {
        int value = singleton->getValue(i);
        if (value > max) {
            max = value;
        }
    }
    printf("Maximum value: %d\n", max);
    return 0;
}
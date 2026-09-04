#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE getInstance()
#define SINGLETON_DECLARE static Singleton* instance = NULL;
#define SINGLETON_CREATE if (instance == NULL) { instance = new Singleton(); }
#define SINGLETON_DELETE delete instance;
#define SINGLETON_ACCESS instance->

class Singleton {
private:
    Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void display() {
        printf("Singleton instance\n");
    }
};

// Problem: Implement a program that uses the Singleton pattern to ensure only one instance of a logger is created and used throughout the program.

int main() {
    srand(time(NULL));

    // Create instances of Singleton
    SINGLETON_CREATE

    // Display the Singleton instance
    SINGLETON_ACCESS display();

    // Clean up
    SINGLETON_DELETE

    return 0;
}
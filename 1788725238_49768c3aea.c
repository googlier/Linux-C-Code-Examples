#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
struct Singleton {
    static Singleton* instance;
    int data;
private:
    Singleton() : data(0) {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void setData(int d) { data = d; }
    int getData() { return data; }
};

Singleton* Singleton::instance = NULL;

// Problem: Generate and display a random number and update the singleton instance with it
int main() {
    srand(time(0));
    int randomNumber = rand() % MAX;
    Singleton* singleton = Singleton::getInstance();
    singleton->setData(randomNumber);
    printf("Random Number: %d\n", singleton->getData());
    return 0;
}
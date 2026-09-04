#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    int data;

    // Private constructor to prevent instantiation outside the class
    Singleton() {
        data = rand() % 100;
    }

public:
    // Static method to get the instance of the class
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    // Method to get the data
    int getData() {
        return data;
    }

    // Method to set the data
    void setData(int newData) {
        data = newData;
    }
};

int main() {
    srand(time(0));

    // Get the instance of the Singleton class
    Singleton* singleton = Singleton::getInstance();

    // Print the data from the Singleton instance
    printf("Data: %d\n", singleton->getData());

    // Set new data and print it
    singleton->setData(rand() % 100);
    printf("New Data: %d\n", singleton->getData());

    return 0;
}
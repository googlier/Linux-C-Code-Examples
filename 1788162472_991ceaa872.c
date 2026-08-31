#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE(type) ((type*)Singleton::GetInstance())

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* GetInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }
};

Singleton* Singleton::instance = nullptr;

// Problem: Implement a function to generate and print a Fibonacci sequence of a given length
void PrintFibonacci(int length) {
    if (length <= 0) return;
    int a = 0, b = 1, c;
    printf("%d ", a);
    if (length == 1) return;
    printf("%d ", b);
    for (int i = 2; i < length; i++) {
        c = a + b;
        printf("%d ", c);
        a = b;
        b = c;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int length = rand() % 10 + 1;
    printf("Fibonacci sequence of length %d:\n", length);
    PrintFibonacci(length);
    return 0;
}
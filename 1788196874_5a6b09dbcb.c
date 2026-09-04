#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance() \
{ \
    static Singleton* instance = NULL; \
    if (instance == NULL) \
    { \
        instance = new Singleton(); \
    } \
    return instance; \
}

class Singleton
{
private:
    static Singleton* instance;
    int data;
    Singleton() : data(0) {}

public:
    INSTANCE
    int getData() { return data; }
    void setData(int value) { data = value; }
};

Singleton* Singleton::instance = NULL;

// Problem: Implement a function to find the nth Fibonacci number using the Singleton pattern

int fibonacci(int n)
{
    Singleton* singleton = Singleton::getInstance();
    if (n <= 1)
    {
        singleton->setData(n);
        return n;
    }
    else
    {
        int a = fibonacci(n - 1);
        int b = fibonacci(n - 2);
        int result = a + b;
        singleton->setData(result);
        return result;
    }
}

int main()
{
    srand(time(NULL));
    int n = rand() % 10 + 1;
    printf("Fibonacci number at position %d is %d\n", n, fibonacci(n));
    return 0;
}
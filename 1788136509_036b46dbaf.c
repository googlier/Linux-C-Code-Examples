```c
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
    Singleton() {}

public:
    INSTANCE
    void printMessage(const char* message) {
        printf("%s\n", message);
    }
};

Singleton* Singleton::instance = NULL;

int main()
{
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = Singleton::getInstance();
    singleton->printMessage("Random value generated: ");
    printf("%d\n", randomValue);

    return 0;
}
```
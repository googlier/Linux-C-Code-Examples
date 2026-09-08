#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define SingletonClass(classname) \
    classname* GetInstance() \
    { \
        static classname instance; \
        return &instance; \
    } \
    classname(const classname&); \
    classname& operator=(const classname&)

class DataProcessor
{
    SingletonClass(DataProcessor)

public:
    void ProcessData(int data)
    {
        printf("Processing data: %d\n", data);
    }
};

int main()
{
    srand(time(NULL));

    int data = rand() % 100;

    DataProcessor::GetInstance()->ProcessData(data);

    return 0;
}
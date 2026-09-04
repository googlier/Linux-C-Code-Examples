#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClass(class_name) \
    class_name* GetInstance() { \
        static class_name instance; \
        return &instance; \
    } \
    class_name(class_name const&) = delete; \
    void operator=(class_name const&) = delete;

class DataProvider {
public:
    SingletonClass(DataProvider)
    int GetData() {
        return data;
    }
    void SetData(int d) {
        data = d;
    }
private:
    DataProvider() : data(0) {}
    int data;
};

int main() {
    srand(time(0));
    DataProvider* provider = DataProvider::GetInstance();
    provider->SetData(rand() % 100);
    printf("Random number: %d\n", provider->GetData());
    return 0;
}
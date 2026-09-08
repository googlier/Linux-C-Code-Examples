#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL
#define GET_INSTANCE if(instance == NULL) {instance = new Singleton;}

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
    int data;

public:
    static Singleton* getInstance() {
        if(instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void setData(int d) {
        data = d;
    }

    int getData() {
        return data;
    }
};

// Problem: Implement a function to shuffle an array using Fisher-Yates algorithm
void shuffle(int arr[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    GET_INSTANCE
    Singleton* singletonInstance = Singleton::getInstance();
    singletonInstance->setData(n);

    printf("Shuffling array...\n");
    shuffle(arr, n);

    printf("Shuffled array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Singleton data: %d\n", singletonInstance->getData());

    return 0;
}
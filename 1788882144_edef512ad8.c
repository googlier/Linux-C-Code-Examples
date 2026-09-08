#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE static Singleton* getInstance()
#define DELETE deleteInstance()
#define INSTANCE_RETURN return getInstance()
#define DELETE_RETURN return deleteInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
    ~Singleton() {}

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    static void deleteInstance() {
        if (instance != NULL) {
            delete instance;
            instance = NULL;
        }
    }
};

INSTANCE
DELETE

// Problem: Implement a function to shuffle an array of integers

void shuffleArray(int arr[], int n) {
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

    shuffleArray(arr, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    DELETE_RETURN
}
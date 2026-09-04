#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_BUFF_SIZE 256

typedef struct {
    char buffer[MAX_BUFF_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int init = 0;
    if (!init) {
        instance.count = 0;
        memset(instance.buffer, 0, MAX_BUFF_SIZE);
        init = 1;
    }
    return &instance;
}

// Function to generate random string
void generateRandomString(char *str, int size) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < size; ++i) {
        int index = rand() % (sizeof(charset) - 1);
        str[i] = charset[index];
    }
    str[size] = '\0';
}

int main() {
    srand(time(NULL));
    int numStrings = rand() % 10 + 1;
    Singleton *singleton = getInstance();

    for (int i = 0; i < numStrings; ++i) {
        generateRandomString(singleton->buffer, MAX_BUFF_SIZE - 1);
        singleton->count++;
    }

    printf("Generated %d random strings:\n", singleton->count);
    printf("%s\n", singleton->buffer);

    return 0;
}
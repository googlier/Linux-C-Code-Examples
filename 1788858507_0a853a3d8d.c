#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

// Singleton design pattern
typedef struct {
    char *data;
} Singleton;

Singleton* getInstance(const char *input) {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = strdup(input);
    }
    return &instance;
}

// Strategy design pattern
typedef struct {
    void (*execute)(const char*);
} Strategy;

void printStrategy(const char *data) {
    printf("Data: %s\n", data);
}

void reverseStrategy(const char *data) {
    char buffer[MAX_STR_LEN];
    strcpy(buffer, data);
    int len = strlen(buffer);
    for (int i = 0; i < len / 2; i++) {
        char temp = buffer[i];
        buffer[i] = buffer[len - i - 1];
        buffer[len - i - 1] = temp;
    }
    printf("Reversed Data: %s\n", buffer);
}

void executeStrategy(Strategy *strategy, const char *data) {
    strategy->execute(data);
}

int main() {
    const char *input = "Hello, World!";
    
    // Singleton usage
    Singleton *instance = getInstance(input);
    printf("Singleton Data: %s\n", instance->data);
    
    // Strategy usage
    Strategy strategies[2] = {{printStrategy}, {reverseStrategy}};
    for (int i = 0; i < 2; i++) {
        executeStrategy(&strategies[i], input);
    }

    return 0;
}
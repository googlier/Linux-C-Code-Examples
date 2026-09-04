#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*encrypt)(char*);
} EncryptionStrategy;

void encryptWithCaesar(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = (str[i] - 'A' + 3) % 26 + 'A';
    }
}

void encryptWithVigenere(char* str) {
    char key[] = "KEY";
    int key_len = strlen(key);
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = (str[i] - 'A' + key[i % key_len] - 'A') % 26 + 'A';
    }
}

EncryptionStrategy* getEncryptionStrategy(char* algorithm) {
    if (strcmp(algorithm, "caesar") == 0) {
        static EncryptionStrategy strategy = {encryptWithCaesar};
        return &strategy;
    } else if (strcmp(algorithm, "vigenere") == 0) {
        static EncryptionStrategy strategy = {encryptWithVigenere};
        return &strategy;
    } else {
        return NULL;
    }
}

int main() {
    char text[MAX_LEN];
    printf("Enter text to encrypt: ");
    fgets(text, MAX_LEN, stdin);
    text[strcspn(text, "\n")] = 0; // Remove newline

    EncryptionStrategy* strategy = getEncryptionStrategy("caesar");
    if (strategy) {
        strategy->encrypt(text);
        printf("Encrypted text: %s\n", text);
    } else {
        printf("Invalid encryption algorithm\n");
    }

    Singleton* instance = getInstance();
    printf("Singleton data: %d\n", instance->data);

    return 0;
}
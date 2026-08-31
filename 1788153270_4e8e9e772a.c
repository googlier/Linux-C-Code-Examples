#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    char* data;
    int length;
} String;

String* create_string(const char* str) {
    String* s = (String*)malloc(sizeof(String));
    s->data = strdup(str);
    s->length = strlen(str);
    return s;
}

void free_string(String* s) {
    free(s->data);
    free(s);
}

void reverse_string(String* s) {
    char temp;
    for (int i = 0; i < s->length / 2; i++) {
        temp = s->data[i];
        s->data[i] = s->data[s->length - i - 1];
        s->data[s->length - i - 1] = temp;
    }
}

int main() {
    srand(time(NULL));
    int len = rand() % MAX_LEN + 1;
    char* random_str = (char*)malloc(len);
    for (int i = 0; i < len - 1; i++) {
        random_str[i] = 'a' + rand() % 26;
    }
    random_str[len - 1] = '\0';

    String* s = create_string(random_str);
    printf("Original String: %s\n", s->data);

    reverse_string(s);
    printf("Reversed String: %s\n", s->data);

    free_string(s);
    free(random_str);
    return 0;
}

#include "fittrack.h"

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n') {
        if (c == EOF) {
            // Handle EOF condition
            clearerr(stdin);
            break;
        }
    }
}

void getStringInput(char *buffer, int size) {
    if (size <= 0) return;
    
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else if (len == (size_t)(size - 1)) {
            // Buffer was filled, clear remaining input
            clearInputBuffer();
        }
        trimWhitespace(buffer);
        
        // SECURITY FIX: Replace '|' with '-' to prevent CSV corruption
        for(int i = 0; buffer[i] != '\0'; i++) {
            if(buffer[i] == '|' || buffer[i] == '\t' || buffer[i] == '\n' || buffer[i] == '\r') {
                buffer[i] = '-';
            }
        }
    } else {
        buffer[0] = '\0';  // Handle fgets error
    }
}

// Integer Validation
int getValidatedInt(const char *prompt, int min, int max) {
    int value;
    int status;
    while (1) {
        printf("%s", prompt);
        status = scanf("%d", &value);
        clearInputBuffer();
        
        if (status == 1 && value >= min && value <= max) {
            return value;
        }
        printf(" >> [ERROR] Invalid input. Please enter a number between %d and %d.\n", min, max);
    }
}

// Float Validation
float getValidatedFloat(const char *prompt, float min, float max) {
    float value;
    int status;
    while (1) {
        printf("%s", prompt);
        status = scanf("%f", &value);
        clearInputBuffer();
        
        if (status == 1 && value >= min && value <= max) {
            return value;
        }
        printf(" >> [ERROR] Invalid input. Please enter a number between %.1f and %.1f.\n", min, max);
    }
}

// String Manipulation
void trimWhitespace(char *str) {
    if (str == NULL || *str == '\0') return;

    char *start = str;
    char *end;

    // Find the first non-space char
    while(isspace((unsigned char)*start)) start++;

    if(*start == '\0') {
        *str = '\0';
        return;
    }

    // Shift string to beginning using memmove (safe for overlap)
    if (start > str) {
        size_t len = strlen(start);
        memmove(str, start, len + 1);  // +1 for null terminator
    }

    // Trim trailing spaces
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    
    *(end + 1) = '\0';
}

// Date Helper
void getCurrentDate(char *buffer) {
    time_t t = time(NULL);
    if (t == (time_t)-1) {
        strcpy(buffer, "1970-01-01");
        return;
    }
    
    struct tm tm = *localtime(&t);
    snprintf(buffer, 20, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

// UX Helper
void waitForUser() {
    printf("\nPress Enter to continue...");
    clearInputBuffer();  // Clear any leftover newline
    getchar();
}
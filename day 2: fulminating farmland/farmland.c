#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *readFile(const char *filename);
int move(const char *instructions);
char *maximizeDistance(const char *instructions);

int main(){
    const char *filename = "input.txt";
    char *content = readFile(filename);
    if (!content) {
        fprintf(stderr, "Failed to read file content.\n");
        return 1;
    }

    printf("Final distance: %d\n", move(content));
    
    char *maximizedInstructions = maximizeDistance(content);
    printf("Maximized distance: %d\n", move(maximizedInstructions));

    free(content);
    return 0;
}

char *readFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        perror("Failed to seek to end of file");
        fclose(file);
        return NULL;
    }

    long fileSize = ftell(file);
    if (fileSize < 0) {
        perror("Failed to get file size");
        fclose(file);
        return NULL;
    }
    rewind(file);

    char *buffer = malloc(fileSize + 1);
    if (!buffer) {
        fclose(file);
        return NULL;
    }

    size_t bytesRead = fread(buffer, 1, fileSize, file);
    if (bytesRead != (size_t)fileSize) {
        perror("Failed to read file");
        free(buffer);
        fclose(file);
        return NULL;
    }

    buffer[bytesRead] = '\0';
    fclose(file);
    return buffer;
}

int move(const char *instructions){
    const char waypoints[] = "roygbv";
    size_t distance = 0;

    for (size_t i=0; instructions[i] != '\0'; i++) {
        char instruction = instructions[i];
        
        if (instruction == '\n') {
            continue; 
        }

        do {
            distance++;
        } while (waypoints[distance % 6] != instruction);
    }

    return distance;
}

char *maximizeDistance(const char *instructions){
    const char order[] = "rvbgyo";
    size_t count[sizeof order - 1] = {0};
    size_t length = strlen(instructions);

    for (size_t i=0; i<length; i++) {
        char instruction = instructions[i];
        if (instruction == '\n' || instruction == '\r') {
            continue; 
        }

        const char *found = strchr(order, instruction);
        count[(size_t)(found - order)]++;
    }

    char *result = malloc(length + 1);
    if (!result) {
        return NULL; 
    }

    size_t index = 0;
    for (size_t i=0; i<sizeof order - 1; i++){
        while (count[i] > 0) {
            result[index++] = order[i];
            count[i]--;
        }
    }

    result[index] = '\0';
    return result;
}
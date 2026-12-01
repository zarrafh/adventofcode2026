#include <stdio.h>
#include <stdlib.h>

// 2 Column Row where [0] is the number and [1] is the frequency it appears
typedef int FreqPair[2];

int *readIDs(const char *filename, size_t *outCount);
FreqPair *buildFrequencyArray(const int *arr, size_t n, size_t *outUnique);
static int compareFreqDesc(const void *a, const void *b);
void sortFrequencyArray(FreqPair *freq, size_t uniqueCount);
void printFreq(const FreqPair *freq, size_t uniqueCount);
void printThree(const FreqPair *freq, size_t uniqueCount);

int main(){
    const char *filename = "input.txt";
    size_t count = 0;
    int *numbers = readIDs(filename, &count);
    if (!numbers){
        fprintf(stderr, "No numbers read from file or memory allocation failed.\n");
        return 1;
    }

    size_t uniqueCount = 0;
    FreqPair *freq = buildFrequencyArray(numbers, count, &uniqueCount);
    free(numbers);

    if (!freq){
        fprintf(stderr, "Failed to build frequency array.\n");
        return 1;
    }
    sortFrequencyArray(freq, uniqueCount);
    printThree(freq, uniqueCount);
    // printFreq(freq, uniqueCount);
    free(freq);
    return 0;
}

// Reads integers into a dynamically allocated 1D array
int *readIDs(const char *filename, size_t *outCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return NULL;
    }

    size_t capacity = 16;
    size_t count = 0;
    int *arr = malloc(capacity * sizeof(int));
    if (!arr) {
        fclose(file);
        return NULL;
    }

    int value;
    while (fscanf(file, "%d", &value) == 1) {
        if (count >= capacity) {
            capacity *= 2;
            int *temp = realloc(arr, capacity * sizeof(int));
            if (!temp) {
                free(arr);
                fclose(file);
                return NULL;
            }
            arr = temp;
        }
        arr[count++] = value;
    }
    fclose(file);

    if (count == 0){
        free(arr);
        *outCount = 0;
        return NULL;
    }

    int *exact = realloc(arr, count * sizeof(int));
    *outCount = count;
    return exact ? exact : arr;
}

// Organizes the numbers into a frequency array
FreqPair *buildFrequencyArray(const int *arr, size_t n, size_t *outUnique){
    if (!arr || n == 0) {
        *outUnique = 0;
        return NULL;
    }

    FreqPair *freq = malloc(n * sizeof(FreqPair));
    if (!freq){
        return NULL;
    }

    size_t uniqueCount = 0;
    for (size_t i = 0; i < n; i++){
        int found = 0;
        for (size_t j = 0; j < uniqueCount; j++){
            if (freq[j][0] == arr[i]){
                freq[j][1]++;
                found = 1;
                break;
            }
        }
        if (!found){
            freq[uniqueCount][0] = arr[i];
            freq[uniqueCount][1] = 1;
            uniqueCount++;
        }
    }
    
    FreqPair *exact = realloc(freq, uniqueCount * sizeof(FreqPair));
    *outUnique = uniqueCount;
    return exact ? exact : freq;
}

// Compares two frequency pairs for sorting in descending order
static int compareFreqDesc(const void *a, const void *b){
    const int *rowA = (const int *)a;
    const int *rowB = (const int *)b;

    if (rowB[1] != rowA[1]){
        return (rowB[1] > rowA[1]) - (rowB[1] < rowA[1]);
    }
    return (rowA[0] > rowB[0]) - (rowA[0] < rowB[0]);
}

// Sorts the 2D array from most to least appearances 
void sortFrequencyArray(FreqPair *freq, size_t uniqueCount){
    if (!freq || uniqueCount < 2){
        return;
    }
    qsort(freq, uniqueCount, sizeof(FreqPair), compareFreqDesc);
}

// Testing to look at all of the frequencies
void printFreq(const FreqPair *freq, size_t uniqueCount){
    printf("Number\tFrequency\n");
    for (size_t i = 0; i < uniqueCount; i++){
        printf("%d\t%d\n", freq[i][0], freq[i][1]);
    }
}

void printThree(const FreqPair *freq, size_t uniqueCount){
    int calc = 1;
    int calc2 = 1;
    printf("Top 3 Numbers by Frequency:\n");
    for (size_t i = 0; i < uniqueCount && i < 3; i++){
        printf("%d\t%d\n", freq[i][0], freq[i][1]);
    }

    for (size_t i = 0; i < uniqueCount && i < 3; i++){
        calc *= freq[i][0];
    }
    printf("Product of top 3 frequencies: %d\n", calc);

    printf("Bottom 3 numbers by Frequency:\n");
    for (size_t i = uniqueCount; i > 0 && i > uniqueCount - 3; i--){
        printf("%d\t%d\n", freq[i - 1][0], freq[i - 1][1]);
    }

    for (size_t i = uniqueCount; i > 0 && i > uniqueCount - 3; i--){
        calc2 *= freq[i - 1][0];
    }
    printf("Product of bottom 3 frequencies: %d\n", calc2);
}
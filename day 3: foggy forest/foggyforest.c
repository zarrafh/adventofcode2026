#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *cells;
    size_t length;
} GridRow;

typedef struct {
    size_t row;
    size_t col;
} GridPoint;

typedef struct {
    size_t aligned;
    size_t includingRotations;
} SquareCounts;

char *readFile(const char *filename);
int countSquares(const char *content, SquareCounts *counts);
static int isHashAt(const GridRow *rows, size_t rowCount, ptrdiff_t row, ptrdiff_t col);
static int isAtOrBefore(ptrdiff_t row, ptrdiff_t col, ptrdiff_t otherRow, ptrdiff_t otherCol);

int main(void) {
    const char *filename = "input.txt";
    char *content = readFile(filename);
    if (!content) {
        fprintf(stderr, "Failed to read file content.\n");
        return 1;
    }

    SquareCounts counts;
    if (countSquares(content, &counts) != 0) {
        free(content);
        return 1;
    }

    printf("Grid-aligned squares: %zu\n", counts.aligned);
    printf("Squares including rotations: %zu\n", counts.includingRotations);
    free(content);
    return 0;
}

int countSquares(const char *content, SquareCounts *counts) {
    size_t contentLength = strlen(content);
    size_t rowCount = 0;

    for (size_t i = 0; i < contentLength; i++) {
        if (content[i] == '\n') {
            rowCount++;
        }
    }
    if (contentLength > 0 && content[contentLength - 1] != '\n') {
        rowCount++;
    }
    if (rowCount == 0) {
        counts->aligned = 0;
        counts->includingRotations = 0;
        return 0;
    }

    GridRow *rows = malloc(rowCount * sizeof(*rows));
    if (!rows) {
        perror("Failed to allocate grid rows");
        return 1;
    }

    size_t rowIndex = 0;
    size_t lineStart = 0;
    while (lineStart < contentLength) {
        size_t lineEnd = lineStart;
        while (lineEnd < contentLength && content[lineEnd] != '\n') {
            lineEnd++;
        }

        size_t lineLength = lineEnd - lineStart;
        if (lineLength > 0 && content[lineStart + lineLength - 1] == '\r') {
            lineLength--;
        }
        rows[rowIndex++] = (GridRow){content + lineStart, lineLength};
        lineStart = lineEnd + 1;
    }

    size_t alignedCount = 0;
    for (size_t row = 0; row < rowCount; row++) {
        for (size_t left = 0; left < rows[row].length; left++) {
            if (rows[row].cells[left] != '#') {
                continue;
            }

            for (size_t right = left + 1; right < rows[row].length; right++) {
                if (rows[row].cells[right] != '#') {
                    continue;
                }

                size_t sideLength = right - left;
                if (sideLength >= rowCount - row) {
                    continue;
                }

                GridRow bottom = rows[row + sideLength];
                if (right < bottom.length &&
                    bottom.cells[left] == '#' &&
                    bottom.cells[right] == '#') {
                    alignedCount++;
                }
            }
        }
    }

    size_t hashCount = 0;
    for (size_t row = 0; row < rowCount; row++) {
        for (size_t col = 0; col < rows[row].length; col++) {
            if (rows[row].cells[col] == '#') {
                hashCount++;
            }
        }
    }

    GridPoint *hashes = NULL;
    if (hashCount > 0) {
        hashes = malloc(hashCount * sizeof(*hashes));
        if (!hashes) {
            perror("Failed to allocate grid points");
            free(rows);
            return 1;
        }
    }

    size_t hashIndex = 0;
    for (size_t row = 0; row < rowCount; row++) {
        for (size_t col = 0; col < rows[row].length; col++) {
            if (rows[row].cells[col] == '#') {
                hashes[hashIndex++] = (GridPoint){row, col};
            }
        }
    }

    size_t rotatedCount = 0;
    for (size_t pIndex = 0; pIndex < hashCount; pIndex++) {
        GridPoint p = hashes[pIndex];
        for (size_t qIndex = pIndex + 1; qIndex < hashCount; qIndex++) {
            GridPoint q = hashes[qIndex];
            ptrdiff_t rowDelta = (ptrdiff_t)q.row - (ptrdiff_t)p.row;
            ptrdiff_t colDelta = (ptrdiff_t)q.col - (ptrdiff_t)p.col;
            if (rowDelta == 0 || colDelta == 0) {
                continue;
            }

            /* Rotate the edge vector 90 degrees in row/column coordinates. */
            ptrdiff_t otherPRow = (ptrdiff_t)p.row + colDelta;
            ptrdiff_t otherPCol = (ptrdiff_t)p.col - rowDelta;
            ptrdiff_t otherQRow = (ptrdiff_t)q.row + colDelta;
            ptrdiff_t otherQCol = (ptrdiff_t)q.col - rowDelta;

            if (!isHashAt(rows, rowCount, otherPRow, otherPCol) ||
                !isHashAt(rows, rowCount, otherQRow, otherQCol)) {
                continue;
            }

            /* Count only from the topmost-leftmost corner to avoid duplicates. */
            if (!isAtOrBefore((ptrdiff_t)p.row, (ptrdiff_t)p.col,
                              otherPRow, otherPCol) ||
                !isAtOrBefore((ptrdiff_t)p.row, (ptrdiff_t)p.col,
                              otherQRow, otherQCol)) {
                continue;
            }

            rotatedCount++;
        }
    }

    free(hashes);
    free(rows);
    counts->aligned = alignedCount;
    counts->includingRotations = alignedCount + rotatedCount;
    return 0;
}

static int isHashAt(const GridRow *rows, size_t rowCount, ptrdiff_t row, ptrdiff_t col) {
    if (row < 0 || col < 0 || (size_t)row >= rowCount) {
        return 0;
    }

    size_t rowIndex = (size_t)row;
    size_t colIndex = (size_t)col;
    return colIndex < rows[rowIndex].length &&
           rows[rowIndex].cells[colIndex] == '#';
}

static int isAtOrBefore(ptrdiff_t row, ptrdiff_t col,
                        ptrdiff_t otherRow, ptrdiff_t otherCol) {
    return row < otherRow || (row == otherRow && col <= otherCol);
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
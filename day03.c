#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <math.h>

#define BUFA_SIZE 536  // max chars in one line

bool tree_flag(char c) {
    switch (c) {
        case '#': return true;
        case '.': return false;
        default: {
            printf("Read unexpected char [0x%02zX] in grid!\n", (size_t) c);
            assert(0 && "Bad input");
        }
    }
}

int main() {
    /* input03.txt is a text file using just chars from the '#.' set
     * it should represent a square grid, so the length of one line is
     * the total number of lines (excluding final LF before EOF)
     * see https://adventofcode.com/2026/day/3/input
     */
    static const char FILENAME[] = "input03.txt";
    bool* grid;     
    // setting max possible size for grid
    grid = (bool*) calloc(BUFA_SIZE*BUFA_SIZE, sizeof(bool));   // should be about 280 KB, since bools are stored as ints
    if (!grid) { printf("Could not get memory for grid!\n"); return 1; }
    FILE *stream;
    static char line_bufa[BUFA_SIZE];
    
    stream = fopen(FILENAME, "r");
    if (stream == NULL) { 
        printf("Failed to open file to-read: %s\n", FILENAME);
        return 2;
    }
    
    size_t n = 0;
    size_t line_len = 0;
    size_t prev_line_len = line_len;
    bool is_bad_grid = false;
    while (fgets(line_bufa, BUFA_SIZE, stream)) {
        for (char* s = line_bufa; *s; s++) {
            if (*s != '\n') {
                grid[n++] = tree_flag(*s);
            } else { 
                line_len = (size_t) (s - line_bufa);
                if (line_len != 0 && n > line_len // ignore empty lines and don't check for 1st line
                    && line_len != prev_line_len) { 
                        is_bad_grid = true; 
                        goto stream_close; 
                    }
                if (line_len > 0) { prev_line_len = line_len; }  // again, ignore, empty lines
                continue; 
            }
        }
    } 
stream_close:
    fclose(stream);
    if (is_bad_grid || floor(sqrt(n)) != ceil(sqrt(n))) { goto bad_grid; }
    assert(sqrt(n) == prev_line_len && "line length mismatch or float mismatch");
    
    size_t l = prev_line_len;
    size_t square_count = 0;
    for (size_t m = 2; m <= l; m++) {
        // j is the row index, i is the column index
        for (size_t j = 0; j <= l-m; j++) {
            for (size_t i = 0; i <= l-m; i++) {
                if (grid[i+l*j] && grid[i+m-1+l*j] 
                    && grid[i+l*(m-1)+l*j] && grid[i+(l+1)*(m-1)+l*j]) { 
                        square_count++; 
                }
            }
        }
    }
    free(grid);
    printf("The total number of squares in the grid is: %zu\n", square_count);
    return 0;
    
bad_grid:
    free(grid);
    printf("Input is not a 2D square grid\n"); 
    exit(3);
}

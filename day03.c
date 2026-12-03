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

bool within_sq_bounds(int col, int row, size_t len) {
    return (col >= 0 && col < (int) len && row >= 0 && row < (int) len);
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
    // Part I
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
    
    // Part II
    size_t rotated_squares = 0;
    
    // I tried to be "smart" about the bounds initially, but ooga-booga brute-force search with simple bounds works best
    // the (absolute) range is 1..max_delta, as the 0 delta on one axis represents the non-rotated (edge-aligned) squares
    int max_delta = l;
    // j is the row index, i is the column index
    for (int j = 0; j < (int) l; j++) {
        for (int i = 0; i < (int) l; i++) {
            if (grid[i+l*j]) {
                // search for another "tree" to the NW of it, since we traverse the grid in the order we read (W->E, N->S)
                for (int dx = -1; dx >= -max_delta; dx--) {
                    int min_delta_y = 0-(ceil(sqrt(max_delta*max_delta-dx*dx)));  // could just use -max_delta for simplicity
                    for (int dy = min_delta_y; dy <= -1; dy++) {
                        int i2 = i+dx;
                        int j2 = j+dy;
                        if (within_sq_bounds(i2, j2, l) && grid[i2+l*j2]) {
                            // take the square below this edge (counter-clockwise direction overall) as the one above will have been picked up by earlier (i,j) pairs
                            // (the vertex coordinates for the other square are obtained by a factor of (-1) in front of the dy-s and dx-s below)
                            int i3 = i2 - dy;
                            int j3 = j2 + dx;
                            int i4 = i - dy;
                            int j4 = j + dx;
                            if (within_sq_bounds(i3, j3, l) && within_sq_bounds(i4, j4, l) 
                                && grid[i3+l*j3] && grid[i4+l*j4]) {
                                    rotated_squares++;
                            }
                        }
                    }
                }
            }
        }
    }
            
    free(grid);
    printf("The total number of (edge-aligned) squares within the grid is: %zu\n", square_count);
    printf("The total number of squares (including non-aligned rotations) in the grid is: %zu+%zu = %zu\n", square_count, rotated_squares, square_count+rotated_squares);
    return 0;
    
bad_grid:
    free(grid);
    printf("Input is not a 2D square grid\n"); 
    exit(3);
}

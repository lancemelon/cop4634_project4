/*
 * matrix.cpp
 * COP4634 Systems & Networks I - Project 4: Memory Management
 *
 * Authors: Lance Penaflor, Jay McIntosh
 *
 * Compares the time needed to write and read a large two-dimensional
 * array of chars in row-major and column-major order. Each row is exactly
 * one page (4096 bytes), so row-major access touches pages sequentially
 * while column-major access jumps to a new page on every element.
 *
 * Four experiments are timed, each repeated REPETITIONS times:
 *   1. Write Row   2. Write Col   3. Read Row   4. Read Col
 */

#include <cstdio>
#include <ctime>

// Matrix geometry: one row is exactly one 4096-byte page.
static const int ROWS = 20480;
static const int COLS = 4096;
static const int REPETITIONS = 10;

// The matrix is ~80 MB: too large for the stack, and global storage avoids
// a dynamic allocation. It lives in the zero-filled .bss segment, so no
// initialization is needed.
static char matrix[ROWS][COLS];

// Receives every value read so the compiler cannot discard the read loops.
static volatile char sink;

/* Write a new value to every element, visiting elements row by row. */
static void writeRow(char value)
{
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            matrix[r][c] = value;
}

/* Write a new value to every element, visiting elements column by column. */
static void writeCol(char value)
{
    for (int c = 0; c < COLS; c++)
        for (int r = 0; r < ROWS; r++)
            matrix[r][c] = value;
}

/* Read every element, visiting elements row by row. */
static void readRow()
{
    char last = 0;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            last = matrix[r][c];
    sink = last;
}

/* Read every element, visiting elements column by column. */
static void readCol()
{
    char last = 0;
    for (int c = 0; c < COLS; c++)
        for (int r = 0; r < ROWS; r++)
            last = matrix[r][c];
    sink = last;
}

/* Elapsed time between two timespecs, in seconds. */
static double elapsedSeconds(const timespec &start, const timespec &stop)
{
    return (stop.tv_sec - start.tv_sec) +
           (stop.tv_nsec - start.tv_nsec) / 1e9;
}

/*
 * Time REPETITIONS runs of one experiment and print the average.
 * The value argument only matters for the write experiments; it changes
 * every repetition so each pass stores a new character.
 */
static void runExperiment(const char *name, void (*writer)(char),
                          void (*reader)())
{
    timespec start, stop;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < REPETITIONS; i++) {
        if (writer)
            writer(static_cast<char>('A' + i));
        else
            reader();
    }
    clock_gettime(CLOCK_MONOTONIC, &stop);

    printf("%-10s average: %.6f s\n", name,
           elapsedSeconds(start, stop) / REPETITIONS);
}

int main()
{
    printf("Matrix: %d rows x %d cols (%d bytes/row), %d repetitions\n",
           ROWS, COLS, COLS, REPETITIONS);

    runExperiment("Write Row", writeRow, nullptr);
    runExperiment("Write Col", writeCol, nullptr);
    runExperiment("Read Row", nullptr, readRow);
    runExperiment("Read Col", nullptr, readCol);

    return 0;
}

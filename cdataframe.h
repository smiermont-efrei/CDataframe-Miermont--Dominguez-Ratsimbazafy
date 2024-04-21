#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "functions.h"

#define MAX_ROWS 1000
#define MAX_COLS 10
#define MAX_COL_NAME_LEN 50
#define MAX_CELL_LEN 100
#define REALOC_SIZE 256

//Column structure
typedef struct
{
    char name[MAX_COL_NAME_LEN];
    char data[MAX_ROWS][MAX_CELL_LEN];
    int num_rows;
}COLUMN;


// DataFrame structure
typedef struct {
    COLUMN columns[MAX_COLS];
    int num_cols;
} DataFrame;


// Function to add a column into the DataFrame
void add_column(DataFrame *df, const char *col_name) {
    if (df->num_cols < MAX_COLS) {
        strcpy(df->columns[df->num_cols].name, col_name);
        df->columns[df->num_cols].num_rows = 0;
        df->num_cols++;
    } else {
        printf("You reached the maximum number of columns.\n");
    }
}

// Function to add a value into a specific column in the DataFrame
void add_value_to_column(DataFrame *df, const char *col_name, const char *value) {
    for (int i = 0; i < df->num_cols; i++) {
        if (strcmp(df->columns[i].name, col_name) == 0) {
            strcpy(df->columns[i].data[df->columns[i].num_rows], value);
            df->columns[i].num_rows++;
            return;
        }
    }
    printf("Column not found : %s\n", col_name);
}

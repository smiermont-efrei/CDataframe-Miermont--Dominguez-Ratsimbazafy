#ifndef C_PROJECT_FUNCTIONS_H
#define C_PROJECT_FUNCTIONS_H
#include <stddef.h>
#define REALLOC_SIZE 256

typedef struct {
    char *title;
    int *data;
    int physical_size;
    int logical_size;
} COLUMN;

typedef struct {
    COLUMN **columns;
    int num_columns;
} CDATAFRAME;

// functions for column
COLUMN *create_column(char *title);
int insert_value(COLUMN *col, int value);
void delete_column(COLUMN **col);
void print_col(COLUMN *col);
int count_value_occurrences(COLUMN *col, int value);
int get_value_at_position(COLUMN *col, int position);
int count_values_greater_than(COLUMN *col, int value);
int count_values_less_than(COLUMN *col, int value);

//functions for cdataframe
CDATAFRAME *create_empty_cdataframe(int num_columns);
void hard_fill_cdataframe(CDATAFRAME *cdataframe, int *values, int num_values);

//display functions
void print_cdataframe(CDATAFRAME *df);
void print_partial_cdataframe(CDATAFRAME *df, int row_limit);
void print_partial_columns_cdataframe(CDATAFRAME *df, int col_limit);

//usual operations functions
void insert_row_cdataframe(CDATAFRAME *df, int *row_values);
void delete_row_cdataframe(CDATAFRAME *df, int row_index);
void add_column_to_cdataframe(CDATAFRAME *df, char *title);
void delete_column_from_cdataframe(CDATAFRAME *df, int column_index);
void rename_column(CDATAFRAME *df, int column_index, char *new_title);
int value_exists_in_cdataframe(CDATAFRAME *df, int value);
void set_value_at_position(COLUMN *col, int position, int new_value);
void display_column_names(CDATAFRAME *df);

//analysis and statistics functions
int count_value_occurrences_in_dataframe(CDATAFRAME *df, int value);
int count_values_greater_than_in_dataframe(CDATAFRAME *df, int value);
int count_values_less_than_in_dataframe(CDATAFRAME *df, int value);

#

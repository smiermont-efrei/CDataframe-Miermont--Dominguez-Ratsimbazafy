#include "function.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

COLUMN *create_column(char *title) {
    COLUMN *new_column = malloc(sizeof(COLUMN));
    if (!new_column) {
        perror("Failed to allocate memory for column");
        return NULL;
    }

    new_column->title = malloc(strlen(title) + 1);
    if (!new_column->title) {
        perror("Failed to allocate memory for title");
        free(new_column);
        return NULL;
    }
    strcpy(new_column->title, title);
    new_column->data = NULL;
    new_column->physical_size = 0;
    new_column->logical_size = 0;
    return new_column;
}

int insert_value(COLUMN *col, int value) {
    if (col->logical_size == col->physical_size) {
        int new_physical_size = col->physical_size + REALLOC_SIZE;
        int *new_data = realloc(col->data, new_physical_size * sizeof(int));
        if (!new_data) {
            perror("Failed to reallocate memory for data");
            return 0;
        }
        col->data = new_data;
        col->physical_size = new_physical_size;
    }
    col->data[col->logical_size++] = value;
    return 1;
}

void delete_column(COLUMN **col) {
    if (col && *col) {
        free((*col)->title);
        free((*col)->data);
        free(*col);
        *col = NULL;
    }
}

void print_col(COLUMN *col) {
    if (!col || !col->data) {
        printf("The column is empty or does not exist.\n");
        return;
    }
    for (int i = 0; i < col->logical_size; i++) {
        printf("[%d] %d\n", i, col->data[i]);
    }
}

int count_value_occurrences(COLUMN *col, int x) {
    int count = 0;
    for (int i = 0; i < col->logical_size; i++) {
        if (col->data[i] == x) {
            count++;
        }
    }
    return count;
}

int get_value_at_position(COLUMN *col, int position) {
    if (position >= 0 && position < col->logical_size) {
        return col->data[position];
    } else {
        printf("Position %d out of bounds. Max position is %d.\n", position, col->logical_size - 1);
        return -1;
    }
}

int count_values_greater_than(COLUMN *col, int x) {
    int count = 0;
    for (int i = 0; i < col->logical_size; i++) {
        if (col->data[i] > x) {
            count++;
        }
    }
    return count;
}

int count_values_less_than(COLUMN *col, int x) {
    int count = 0;
    for (int i = 0; i < col->logical_size; i++) {
        if (col->data[i] < x) {
            count++;
        }
    }
    return count;
}

CDATAFRAME *create_empty_cdataframe(int num_columns) {
    CDATAFRAME *dataframe = malloc(sizeof(CDATAFRAME));
    if (!dataframe) {
        perror("Failed to allocate memory for dataframe");
        return NULL;
    }
    dataframe->columns = calloc(num_columns, sizeof(COLUMN*));
    if (!dataframe->columns) {
        perror("Failed to allocate memory for column pointers");
        free(dataframe);
        return NULL;
    }
    dataframe->num_columns = num_columns;
    return dataframe;
}

void hard_fill_cdataframe(CDATAFRAME *cdataframe, int *values, int num_values) {
    if (!cdataframe || !values) {
        printf("Invalid input to hard fill the dataframe.\n");
        return;
    }
    int values_per_column = num_values / cdataframe->num_columns;
    int value_index = 0;
    for (int i = 0; i < cdataframe->num_columns; i++) {
        if (!cdataframe->columns[i]) {
            cdataframe->columns[i] = create_column("Predefined Column");
        }
        for (int j = 0; j < values_per_column && value_index < num_values; j++) {
            insert_value(cdataframe->columns[i], values[value_index++]);
        }
    }
}
void print_cdataframe(CDATAFRAME *df) {
    if (!df || df->num_columns == 0) {
        printf("DataFrame is empty or does not exist.\n");
        return;
    }
    int max_rows = 0;

    // Find the maximum number of rows in any column
    for (int i = 0; i < df->num_columns; i++) {
        if (df->columns[i]->logical_size > max_rows) {
            max_rows = df->columns[i]->logical_size;
        }
    }

    printf("Printing entire DataFrame horizontally:\n");
    // Print column titles first for clarity
    for (int i = 0; i < df->num_columns; i++) {
        printf("%s\t", df->columns[i]->title);
    }
    printf("\n");

    // Iterate over each row
    for (int row = 0; row < max_rows; row++) {
        for (int col = 0; col < df->num_columns; col++) {
            if (row < df->columns[col]->logical_size) {
                printf("%d\t", df->columns[col]->data[row]);  // Print data and a tab space
            } else {
                printf("\t");  // Print a tab space if there is no data
            }
        }
        printf("\n");  // New line after each row
    }
}

void print_partial_cdataframe(CDATAFRAME *df, int row_limit) {
    if (!df || df->num_columns == 0) {
        printf("DataFrame is empty or does not exist.\n");
        return;
    }
    int max_rows = 0;

    // Determine the maximum rows to print, which is the lesser of the max rows in any column or the user-specified limit
    for (int i = 0; i < df->num_columns; i++) {
        if (df->columns[i]->logical_size > max_rows) {
            max_rows = df->columns[i]->logical_size;
        }
    }
    max_rows = (row_limit < max_rows) ? row_limit : max_rows;

    printf("Printing up to %d rows of the DataFrame horizontally:\n", max_rows);
    // Print column titles first for clarity
    for (int i = 0; i < df->num_columns; i++) {
        printf("%s\t", df->columns[i]->title);
    }
    printf("\n");

    // Iterate over each row, up to the max_rows
    for (int row = 0; row < max_rows; row++) {
        for (int col = 0; col < df->num_columns; col++) {
            if (row < df->columns[col]->logical_size) {
                printf("%d\t", df->columns[col]->data[row]);  // Print data and a tab space
            } else {
                printf("\t");  // Print a tab space if there is no data
            }
        }
        printf("\n");  // New line after each row
    }
}
void print_partial_columns_cdataframe(CDATAFRAME *df, int col_limit) {
    if (!df || df->num_columns == 0) {
        printf("DataFrame is empty or does not exist.\n");
        return;
    }
    int cols_to_print = (col_limit < df->num_columns) ? col_limit : df->num_columns;

    printf("Printing the first %d columns of the DataFrame:\n", cols_to_print);
    // Print column titles first for clarity
    for (int i = 0; i < cols_to_print; i++) {
        printf("%s\t", df->columns[i]->title);
    }
    printf("\n");

    // Find the maximum number of rows in the columns to be printed
    int max_rows = 0;
    for (int i = 0; i < cols_to_print; i++) {
        if (df->columns[i]->logical_size > max_rows) {
            max_rows = df->columns[i]->logical_size;
        }
    }

    // Print rows of each column
    for (int row = 0; row < max_rows; row++) {
        for (int col = 0; col < cols_to_print; col++) {
            if (row < df->columns[col]->logical_size) {
                printf("%d\t", df->columns[col]->data[row]);
            } else {
                printf("\t");  // Align columns with missing data
            }
        }
        printf("\n");
    }
}
void insert_row_cdataframe(CDATAFRAME *df, int *row_values) {
    if (!df || df->num_columns == 0) {
        printf("DataFrame has no columns or does not exist.\n");
        return;
    }

    for (int i = 0; i < df->num_columns; i++) {
        if (!insert_value(df->columns[i], row_values[i])) {
            printf("Failed to insert value %d into column %d.\n", row_values[i], i);
        }
    }
    printf("Row added successfully.\n");
}
void delete_row_cdataframe(CDATAFRAME *df, int row_index) {
    if (!df) {
        printf("DataFrame does not exist.\n");
        return;
    }
    for (int i = 0; i < df->num_columns; i++) {
        COLUMN *col = df->columns[i];
        if (row_index < col->logical_size) {
            // Shift all elements down from row_index
            for (int j = row_index; j < col->logical_size - 1; j++) {
                col->data[j] = col->data[j + 1];
            }
            col->logical_size--;  // Decrease the size of the column
        }
    }
    printf("Row %d deleted successfully.\n", row_index);
}
void delete_column_from_cdataframe(CDATAFRAME *df, int column_index) {
    if (!df || df->num_columns == 0) {
        printf("No columns to delete.\n");
        return;
    }
    if (column_index < 0 || column_index >= df->num_columns) {
        printf("Column index out of range.\n");
        return;
    }

    // Free the column memory
    delete_column(&df->columns[column_index]);

    // Shift remaining columns to fill the gap
    for (int i = column_index; i < df->num_columns - 1; i++) {
        df->columns[i] = df->columns[i + 1];
    }

    // Decrease the count of columns
    df->num_columns--;

    // Optionally resize the columns array to release unused memory (this step is optional and not always necessary)
    COLUMN **new_columns = realloc(df->columns, df->num_columns * sizeof(COLUMN*));
    if (new_columns) {
        df->columns = new_columns;
    }

    printf("Column %d deleted successfully.\n", column_index);
}
void rename_column(CDATAFRAME *df, int column_index, char *new_title) {
    if (!df || df->num_columns == 0) {
        printf("DataFrame does not exist or has no columns.\n");
        return;
    }
    if (column_index < 0 || column_index >= df->num_columns) {
        printf("Column index out of range.\n");
        return;
    }

    COLUMN *col = df->columns[column_index];
    free(col->title);  // Free the existing title memory
    col->title = malloc(strlen(new_title) + 1);  // Allocate memory for the new title
    if (col->title == NULL) {
        perror("Failed to allocate memory for new title");
        return;
    }
    strcpy(col->title, new_title);  // Copy the new title into the column's title field

    printf("Column %d renamed to '%s' successfully.\n", column_index, new_title);
}
int value_exists_in_cdataframe(CDATAFRAME *df, int value) {
    if (!df || df->num_columns == 0) {
        printf("DataFrame does not exist or has no columns.\n");
        return 0;
    }
    for (int i = 0; i < df->num_columns; i++) {
        COLUMN *col = df->columns[i];
        for (int j = 0; j < col->logical_size; j++) {
            if (col->data[j] == value) {
                printf("Value %d found in column '%s'.\n", value, col->title);
                return 1;
            }
        }
    }
    printf("Value %d not found in any column.\n", value);
    return 0;
}
// Function to set (replace) the value in a specific cell
void set_value_at_position(COLUMN *col, int position, int new_value) {
    if (!col || position < 0 || position >= col->logical_size) {
        printf("Invalid column or position.\n");
        return;
    }
    col->data[position] = new_value;
    printf("Value at position %d in column '%s' updated to %d.\n", position, col->title, new_value);
}
void display_column_names(CDATAFRAME *df) {
    if (!df || df->num_columns == 0) {
        printf("DataFrame is empty or does not exist.\n");
        return;
    }
    printf("Column names in the DataFrame:\n");
    for (int i = 0; i < df->num_columns; i++) {
        printf("%d: %s\n", i, df->columns[i]->title);
    }
}
int count_value_occurrences_in_dataframe(CDATAFRAME *df, int value) {
    int total_count = 0;
    if (!df || df->num_columns == 0) {
        printf("DataFrame does not exist or has no columns.\n");
        return 0;
    }
    for (int i = 0; i < df->num_columns; i++) {
        COLUMN *col = df->columns[i];
        for (int j = 0; j < col->logical_size; j++) {
            if (col->data[j] == value) {
                total_count++;
            }
        }
    }
    return total_count;
}
int count_values_greater_than_in_dataframe(CDATAFRAME *df, int value) {
    int total_count = 0;
    if (!df || df->num_columns == 0) {
        printf("DataFrame does not exist or has no columns.\n");
        return 0;
    }
    for (int i = 0; i < df->num_columns; i++) {
        COLUMN *col = df->columns[i];
        for (int j = 0; j < col->logical_size; j++) {
            if (col->data[j] > value) {
                total_count++;
            }
        }
    }
    return total_count;
}
int count_values_less_than_in_dataframe(CDATAFRAME *df, int value) {
    int total_count = 0;
    if (!df || df->num_columns == 0) {
        printf("DataFrame does not exist or has no columns.\n");
        return 0;
    }
    for (int i = 0; i < df->num_columns; i++) {
        COLUMN *col = df->columns[i];
        for (int j = 0; j < col->logical_size; j++) {
            if (col->data[j] < value) {
                total_count++;
            }
        }
    }
    return total_count;
}



#include <stdio.h>
#include <stdlib.h>
#include "function.h"

int main() {
    int option;
    CDATAFRAME *mydataframe = NULL;

    while (1) {
        printf("\nPlease choose an option for the DataFrame:\n");
        printf("1. Create a new DataFrame\n");
        printf("2. Hard fill the DataFrame with predefined values\n");
        printf("3. Perform operations on a specific column\n");
        printf("4. Display the entire DataFrame\n");
        printf("5. Display a part of the DataFrame rows\n");
        printf("6. Display a part of the DataFrame columns\n");
        printf("7. Usual Operations Menu\n");
        printf("8. Analysis and Statistics Menu \n");
        printf("9 Exit\n");
        printf("> ");
        if (scanf("%d", &option) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (option) {
            case 1:
                printf("Enter the number of columns for the DataFrame: ");
                int num_columns;
                if (scanf("%d", &num_columns) != 1 || num_columns <= 0) {
                    printf("Invalid number of columns.\n");
                    while (getchar() != '\n');
                    continue;
                }
                mydataframe = create_empty_cdataframe(num_columns);
                if (mydataframe) {
                    printf("DataFrame created with %d columns successfully.\n", num_columns);
                } else {
                    printf("Failed to create DataFrame.\n");
                }
                break;
            case 2:
                if (mydataframe == NULL) {
                    printf("No DataFrame to fill. Create one first.\n");
                    break;
                }
                int values[100];
                for (int i = 0; i < 100; i++) {
                    values[i] = i + 1;
                }
                hard_fill_cdataframe(mydataframe, values, 100);
                printf("DataFrame hard filled with values from 1 to 100.\n");
                break;
            case 3:
                if (mydataframe == NULL) {
                    printf("Create a DataFrame first.\n");
                    break;
                }
                printf("Enter the index of the column to operate on (0 to %d): ", mydataframe->num_columns - 1);
                int column_index;
                if (scanf("%d", &column_index) != 1 || column_index < 0 || column_index >= mydataframe->num_columns) {
                    printf("Invalid column index.\n");
                    while (getchar() != '\n');
                    continue;
                }
                COLUMN *col = mydataframe->columns[column_index];
                int col_option;
                do {
                    printf("\nColumn %d - Choose an option:\n", column_index);
                    printf("1. Add a value to the column\n");
                    printf("2. Print the column\n");
                    printf("3. Count occurrences of a value\n");
                    printf("4. Get value at a specific position\n");
                    printf("5. Count values greater than a value in column\n");
                    printf("6. Count values less than a value column\n");
                    printf("7. Delete the column\n");
                    printf("8. Go back to DataFrame menu\n");
                    printf("> ");
                    if (scanf("%d", &col_option) != 1) {
                        printf("Invalid input. Please enter a number.\n");
                        while (getchar() != '\n');
                        continue;
                    }
                    switch (col_option) {
                        case 1:
                            printf("Enter an integer value to add: ");
                            int value;
                            if (scanf("%d", &value) != 1) {
                                printf("Invalid input. Please enter an integer.\n");
                                while (getchar() != '\n');
                                continue;
                            }
                            if (insert_value(col, value)) {
                                printf("Value added successfully to column %d.\n", column_index);
                            } else {
                                printf("Failed to add value to column %d.\n", column_index);
                            }
                            break;
                        case 2:
                            print_col(col);
                            break;
                        case 3:
                            printf("Enter the value to count occurrences for: ");
                            if (scanf("%d", &value) != 1) {
                                printf("Invalid input. Please enter an integer.\n");
                                while (getchar() != '\n');
                                continue;
                            }
                            int count = count_value_occurrences(col, value);
                            printf("The value %d occurs %d times in column %d.\n", value, count, column_index);
                            break;
                        case 4:
                            printf("Enter the position to get the value from: ");
                            int position;
                            if (scanf("%d", &position) != 1) {
                                printf("Invalid input. Please enter an integer.\n");
                                while (getchar() != '\n');
                                continue;
                            }
                            int val_at_pos = get_value_at_position(col, position);
                            if (val_at_pos != -1) {
                                printf("The value at position %d is %d in column %d.\n", position, val_at_pos, column_index);
                            }
                            break;
                        case 5:
                            printf("Enter the value to compare: ");
                            if (scanf("%d", &value) != 1) {
                                printf("Invalid input. Please enter an integer.\n");
                                while (getchar() != '\n');
                                continue;
                            }
                            int greater_count = count_values_greater_than(col, value);
                            printf("There are %d values greater than %d in column %d.\n", greater_count, value, column_index);
                            break;
                        case 6:
                            printf("Enter the value to compare: ");
                            if (scanf("%d", &value) != 1) {
                                printf("Invalid input. Please enter an integer.\n");
                                // Clear the buffer
                                while (getchar() != '\n');
                                continue;
                            }
                            int less_count = count_values_less_than(col, value);
                            printf("There are %d values less than %d in column %d.\n", less_count, value, column_index);
                            break;
                        case 7:
                            delete_column(&mydataframe->columns[column_index]);
                            printf("Column %d deleted successfully.\n", column_index);
                            break;
                        case 8:
                            break;
                        default:
                            printf("Invalid option. Please try again.\n");
                    }
                } while (col_option != 8);
                break;
            case 4:
                if (mydataframe == NULL) {
                    printf("No DataFrame to display. Create one first.\n");
                } else {
                    print_cdataframe(mydataframe);
                }
                break;
            case 5:
                if (mydataframe == NULL) {
                    printf("No DataFrame to display. Create one first.\n");
                } else {
                    printf("Enter the number of rows to display: ");
                    int rows_to_display;
                    if (scanf("%d", &rows_to_display) != 1 || rows_to_display < 1) {
                        printf("Invalid input. Please enter a positive number.\n");
                        while (getchar() != '\n');  // Clear the input buffer
                        continue;
                    }
                    print_partial_cdataframe(mydataframe, rows_to_display);
                }
                break;
            case 6:  // Assuming '6' is the next logical option number
                if (mydataframe == NULL) {
                    printf("No DataFrame to display. Create one first.\n");
                } else {
                    printf("Enter the number of columns to display: ");
                    int cols_to_display;
                    if (scanf("%d", &cols_to_display) != 1 || cols_to_display < 1) {
                        printf("Invalid input. Please enter a positive number.\n");
                        while (getchar() != '\n');  // Clear the input buffer
                        continue;
                    }
                    print_partial_columns_cdataframe(mydataframe, cols_to_display);
                }
                break;
            case 7: {
                int additional_option = 0;  // Correctly declare and initialize the variable within the scope
                do {
                    printf("\nUsual Operations Menu:\n");
                    printf("1. Add a column \n");
                    printf("2. Delete a row from Cdataframe\n");
                    printf("3. Rename a column\n");
                    printf("4. Check if a value exists\n");
                    printf("5. Set value at a position\n");
                    printf("6. Dispaly columns names\n");
                    printf("> ");
                    if (scanf("%d", &additional_option) != 1) {
                        printf("Invalid input. Please enter a number.\n");
                        while (getchar() != '\n'); // Clear the input buffer
                        continue;
                    }
                    switch (additional_option) {
                        case 1:  // Assuming '1' is now "Add a column"
                            if (mydataframe == NULL) {
                                printf("No DataFrame available. Create one first.\n");
                            } else {
                                char title[100];  // Assumes title length is less than 100 characters
                                printf("Enter the title for the new column: ");
                                scanf("%99s", title);  // Read up to 99 characters to leave space for the null terminator
                                add_column_to_cdataframe(mydataframe, title);
                            }
                            break;
                        case 2:
                            if (mydataframe == NULL || mydataframe->num_columns == 0) {
                                printf("No DataFrame available or it has no columns.\n");
                            } else {
                                printf("Enter the row index to delete: ");
                                int row_index;
                                if (scanf("%d", &row_index) != 1 || row_index < 0) {
                                    printf("Invalid input. Please enter a valid row index.\n");
                                    while (getchar() != '\n');  // Clear the input buffer
                                    continue;
                                }
                                delete_row_cdataframe(mydataframe, row_index);
                            }
                            break;

                        case 3:  // Assuming '3' is "Rename a column"
                            if (mydataframe == NULL || mydataframe->num_columns == 0) {
                                printf("No DataFrame or no columns available to rename.\n");
                            } else {
                                int column_index;
                                printf("Enter the index of the column to rename: ");
                                if (scanf("%d", &column_index) != 1 || column_index < 0 || column_index >= mydataframe->num_columns) {
                                    printf("Invalid column index. Please enter a valid index.\n");
                                    while (getchar() != '\n');  // Clear the input buffer
                                    continue;
                                }
                                char new_title[100];  // Assume the maximum title length is 100 characters
                                printf("Enter the new title for the column: ");
                                scanf("%99s", new_title);  // Read up to 99 characters to leave space for the null terminator

                                rename_column(mydataframe, column_index, new_title);
                            }
                            break;
                        case 4:  // Assuming '4' is "Check existence of a value"
                            if (mydataframe == NULL || mydataframe->num_columns == 0) {
                                printf("No DataFrame or columns available to search.\n");
                            } else {
                                int search_value;
                                printf("Enter the value to search for: ");
                                if (scanf("%d", &search_value) != 1) {
                                    printf("Invalid input. Please enter a valid integer.\n");
                                    while (getchar() != '\n');  // Clear the input buffer
                                    continue;
                                }
                                value_exists_in_cdataframe(mydataframe, search_value);
                            }
                            break;
                        case 5:  // Assuming '5' is "Access or Replace a cell value"
                            if (mydataframe == NULL || mydataframe->num_columns == 0) {
                                printf("No DataFrame or columns available.\n");
                            } else {
                                int col_index, row_index;
                                printf("Enter the column index: ");
                                if (scanf("%d", &col_index) != 1 || col_index < 0 || col_index >= mydataframe->num_columns) {
                                    printf("Invalid column index.\n");
                                    while (getchar() != '\n');
                                    continue;
                                }
                                printf("Enter the row index: ");
                                if (scanf("%d", &row_index) != 1 || row_index < 0 || row_index >= mydataframe->columns[col_index]->logical_size) {
                                    printf("Invalid row index.\n");
                                    while (getchar() != '\n');
                                    continue;
                                }

                                // Access the current value
                                int current_value = get_value_at_position(mydataframe->columns[col_index], row_index);
                                printf("Current value at column %d, row %d: %d\n", col_index, row_index, current_value);

                                // Ask if user wants to replace it
                                char answer;
                                printf("Do you want to replace this value? (y/n): ");
                                scanf(" %c", &answer);  // Notice the leading space in the format string to skip any leftover newline characters
                                if (answer == 'y' || answer == 'Y') {
                                    int new_value;
                                    printf("Enter the new value: ");
                                    if (scanf("%d", &new_value) != 1) {
                                        printf("Invalid input for new value.\n");
                                        while (getchar() != '\n');
                                        continue;
                                    }
                                    set_value_at_position(mydataframe->columns[col_index], row_index, new_value);
                                }
                            }
                            break;
                        case 6:
                            if (mydataframe == NULL) {
                                printf("No DataFrame available. Create one first.\n");
                            } else {
                                display_column_names(mydataframe);
                            }
                            break;
                        default:
                            printf("Invalid option. Please try again.\n");
                    }
                } while (additional_option != 3);
                break;
            }
            case 8:
                while (1) {
                    printf("\nAnalysis and Statistics Menu:\n");
                    printf("1. Display the number of rows in each column\n");
                    printf("2. Display the number of columns\n");
                    printf("3. Count ocurrences in dataframe of x\n");
                    printf("4. Count values greater than x\n");
                    printf("5. Count values smaller than x\n");
                    printf("6. Return to Main Menu\n");
                    printf("> ");
                    int analysis_option;
                    if (scanf("%d", &analysis_option) != 1) {
                        printf("Invalid input. Please enter a number.\n");
                        while (getchar() != '\n');
                        continue;
                    }

                    switch (analysis_option) {
                        case 1:
                            if (mydataframe == NULL || mydataframe->num_columns == 0) {
                                printf("No DataFrame or no columns available.\n");
                            } else {
                                printf("Number of rows in each column:\n");
                                for (int i = 0; i < mydataframe->num_columns; i++) {
                                    printf("Column '%s': %d rows\n", mydataframe->columns[i]->title, mydataframe->columns[i]->logical_size);
                                }
                            }
                            break;
                        case 2:
                            if (mydataframe == NULL || mydataframe->num_columns == 0) {
                                printf("No DataFrame available or it has no columns.\n");
                            } else {
                                printf("The DataFrame has %d columns.\n", mydataframe->num_columns);
                            }
                            break;
                        case 3:
                            if (mydataframe == NULL || mydataframe->num_columns == 0) {
                                printf("No DataFrame or columns available to search in.\n");
                            } else {
                                int search_value;
                                printf("Enter the value to count the occurrences of x: ");
                                if (scanf("%d", &search_value) != 1) {
                                    printf("Invalid input. Please enter a valid integer.\n");
                                    while (getchar() != '\n');  // Clear the input buffer
                                    continue;
                                }
                                int count = count_value_occurrences_in_dataframe(mydataframe, search_value);
                                printf("The value %d appears %d times in the DataFrame.\n", search_value, count);
                            }
                            break;
                        case 4:  // Assuming '4' is "Count values greater than x"
                            if (mydataframe == NULL || mydataframe->num_columns == 0) {
                                printf("No DataFrame or columns available to search in.\n");
                            } else {
                                int threshold_value;
                                printf("Enter the threshold value to count cells greater than: ");
                                if (scanf("%d", &threshold_value) != 1) {
                                    printf("Invalid input. Please enter a valid integer.\n");
                                    while (getchar() != '\n');  // Clear the input buffer
                                    continue;
                                }
                                int count = count_values_greater_than_in_dataframe(mydataframe, threshold_value);
                                printf("There are %d cells with values greater than %d in the DataFrame.\n", count, threshold_value);
                            }
                            break;
                        case 5:  // Assuming '5' is "Count values less than x"
                            if (mydataframe == NULL || mydataframe->num_columns == 0) {
                                printf("No DataFrame or columns available to search in.\n");
                            } else {
                                int threshold_value;
                                printf("Enter the threshold value to count cells less than: ");
                                if (scanf("%d", &threshold_value) != 1) {
                                    printf("Invalid input. Please enter a valid integer.\n");
                                    while (getchar() != '\n');  // Clear the input buffer
                                    continue;
                                }
                                int count = count_values_less_than_in_dataframe(mydataframe, threshold_value);
                                printf("There are %d cells with values less than %d in the DataFrame.\n", count, threshold_value);
                            }
                            break;
                        default:
                            printf("Invalid option. Please try again.\n");
                    }
                    if (analysis_option == 3) break;  // Break out of the Analysis and Statistics Menu
                }
                break;
            case 9:
                printf("Exiting...\n");
                // cleanup code here...
                return 0;

            default:
                printf("Invalid option. Please try again.\n");
        }
    }
}

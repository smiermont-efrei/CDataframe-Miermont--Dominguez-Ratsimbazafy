COLUMN *create_column(char *title);
void add_column(DataFrame *df, const char *col_name);
void add_value_to_column(DataFrame *df, const char *col_name, const char *value);

#include <stdio.h>
#include <string.h>
#include "column.h"

#define MAX_ROWS 1000
#define MAX_COLS 10
#define MAX_COL_NAME_LEN 50
#define MAX_CELL_LEN 100
#define REALOC_SIZE 256

// creation of an empty column
struct node
{
    int value;
    struct node *succ;
};

/*-Definition of type NODE*/
typedef struct node NODE;

/*-Definition of type LIST-*/
typedef NODE* LIST;

/*-Creation of a list and filling it*/
int main()
{
    LIST L = NULL;
    NODE *new, *tmp;
    int N;
    scanf("%d", &N);
    for (int i = 0; i < N; i++)
    {
        new = (NODE*) malloc(sizeof(NODE));
        new->value = i*10-2;    //filling
        new->succ = NULL;
        if (L == NULL)
        {
            L = new;
            tmp = L;
        }
        else
        {
            tmp->succ = new ;
            tmp = tmp->succ;
        }
    }
    
//Column structure
typedef struct
{
    char name[MAX_COL_NAME_LEN];
    char data[MAX_ROWS][MAX_CELL_LEN];
    int num_rows;
}COLUMN;

COLUMN *create_column(char *title);
void filling(char *title);

    return 0;
}

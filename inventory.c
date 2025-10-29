#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLEN 19
#define TABLESIZE 300007

typedef struct item
{
    char name[MAXLEN + 1];
    int quantity;
    int saleprice;
} item;

typedef struct node
{
    item *iPtr;
    struct node *next;
} node;

typedef struct hashtable
{
    node **lists;
    int size;
} hashtable;

int hashfunc(char *word, int size)
{
    int len = strlen(word);
    int res = 0;
    for (int i = 0; i < len; i++)
        res = (1151 * res + (word[i] - 'a')) % size;
    return res;
}

hashtable create_hashtable()
{
    hashtable *ht = malloc(sizeof(hashtable));
    ht->size = TABLESIZE;
    ht->lists = malloc(sizeof(node *) * TABLESIZE);
    for (int i = 0; i < TABLESIZE; i++)
    {
        ht->lists[i] = NULL;
    }
    return *ht;
}

// Insert item
void insert_item(hashtable *ht, char *name, int quantity, int price)
{
    int index = hashfunc(name, ht->size);
    node *newNode = malloc(sizeof(node));
    newNode->iPtr = malloc(sizeof(item));
    strcpy(newNode->iPtr->name, name);
    newNode->iPtr->quantity = quantity;
    newNode->iPtr->saleprice = price;
    newNode->next = ht->lists[index];
    ht->lists[index] = newNode;
}

// Buy item
void buy_item(hashtable *ht, char *name, int quantity, int totalprice, int *total_cash, int *time_complexity, FILE *out) {
    int index = hashfunc(name, ht->size);
    node *temp = ht->lists[index];
    int found = 0;
    int complexity = 1;

    while (temp != NULL) {
        if (strcmp(temp->iPtr->name, name) == 0) {
            found = 1;
            temp->iPtr->quantity += quantity;
            break;
        }
        temp = temp->next;
        complexity++;
    }

    if (!found) {
        insert_item(ht, name, quantity, totalprice / quantity);
    }

    *total_cash -= totalprice;
    *time_complexity += complexity;
    fprintf(out, "%s %d %d\n", name, (found ? temp->iPtr->quantity : quantity), *total_cash);
}

void sell_item(hashtable *ht, char *name, int quantity, int *total_cash, int *time_complexity, FILE *out) {
    int index = hashfunc(name, ht->size);
    node *temp = ht->lists[index];
    int complexity = 1;
    int sold_quantity = 0;
    int revenue = 0;

    while (temp != NULL) {
        if (strcmp(temp->iPtr->name, name) == 0) {
            sold_quantity = (temp->iPtr->quantity >= quantity) ? quantity : temp->iPtr->quantity;
            temp->iPtr->quantity -= sold_quantity;
            revenue = sold_quantity * temp->iPtr->saleprice;
            break;
        }
        temp = temp->next;
        complexity++;
    }

    *total_cash += revenue;
    *time_complexity += complexity;
    fprintf(out, "%s %d %d\n", name, temp->iPtr->quantity, *total_cash);
}


// Change item price
void change_price(hashtable *ht, char *name, int new_price, int* total_complexity) {
    int index = hashfunc(name, ht->size);
    node *temp = ht->lists[index];
    int complexity = 1;

    while (temp != NULL) {
        if (strcmp(temp->iPtr->name, name) == 0) {
            temp->iPtr->saleprice = new_price;
            *total_complexity += complexity;  // Add complexity for this operation
            return;
        }
        temp = temp->next;
        complexity++;
    }
    // If the item wasn't found, it's an error because change_price assumes the item exists.
}


void insert_item(hashtable* ht, char* name, int quantity, int price);
void buy_item(hashtable* ht, char* name, int quantity, int totalprice, int* total_cash, int* total_complexity, FILE* out);
void sell_item(hashtable* ht, char* name, int quantity, int* total_cash, int* total_complexity, FILE* out);
void change_price(hashtable* ht, char* name, int new_price, int* total_complexity);

int main(int argc, char *argv[])
{
    // usage error
    if (argc < 3)
    {
        printf("Usage: %s <input file> <output file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    FILE *out = fopen(argv[2], "w");

    if (fp == NULL || out == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }
    else
    {
        // scan in n
        int n, total_complexity = 0, total_cash = 100000;
        fscanf(fp, "%d", &n);

        // create hashtable
        hashtable ht = create_hashtable();

        char command[MAXLEN + 1], item_name[MAXLEN + 1];
        int quantity, price;

        // loop through n commands
        for (int i = 0; i < n; i++)
        {
            fscanf(fp, "%s", command);
            if (strcmp(command, "buy") == 0)
            {
                fscanf(fp, "%s %d %d", item_name, &quantity, &price);
                buy_item(&ht, item_name, quantity, price, &total_cash, &total_complexity, out);
            }
            else if (strcmp(command, "sell") == 0)
            {
                fscanf(fp, "%s %d", item_name, &quantity);
                sell_item(&ht, item_name, quantity, &total_cash, &total_complexity, out);
            }
            else if (strcmp(command, "change") == 0)
            {
                fscanf(fp, "%s %d", item_name, &price);
                change_price(&ht, item_name, price, &total_complexity);
            }
        }

        fprintf(out, "%d\n%d\n", total_cash, total_complexity);
    }
}
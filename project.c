#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    char name[50];
    char category[50];
    float price;
    int quantity;
};

void addRecord();
void displayRecords();
void insertRecord();
void deleteRecord();
void searchRecord();
void writeIntro();

int main() {
    int choice;
    writeIntro();
    while (1) {
        printf("\n========== ONLINE SHOPPING SYSTEM ==========\n");
        printf("1. Add Product Records\n");
        printf("2. Display All Products\n");
        printf("3. Insert New Product\n");
        printf("4. Delete a Product\n");
        printf("5. Search a Product\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: insertRecord(); break;
            case 4: deleteRecord(); break;
            case 5: searchRecord(); break;
            case 6: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void writeIntro() {
    FILE *fp;
    fp = fopen("shopping.txt", "w");
    if (fp == NULL) return;
    fprintf(fp, "Online shopping has revolutionized the way we buy products.\n");
    fprintf(fp, "From electronics to clothing, everything is available at the click of a button.\n");
    fprintf(fp, "Below are details of some available products in the store.\n\n");
    fclose(fp);
}

void addRecord() {
    FILE *fp;
    struct Product p;
    char ch;
    fp = fopen("shopping.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    do {
        getchar();
        printf("\nEnter Product Name: ");
        scanf("%[^\n]s", p.name);
        getchar();
        printf("Enter Product Category: ");
        scanf("%[^\n]s", p.category);
        printf("Enter Price: ");
        scanf("%f", &p.price);
        printf("Enter Quantity: ");
        scanf("%d", &p.quantity);
        fprintf(fp, "%s | %s | %.2f | %d\n", p.name, p.category, p.price, p.quantity);
        printf("Add another product? (y/n): ");
        scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');
    fclose(fp);
    printf("Product(s) added successfully!\n");
}

void displayRecords() {
    FILE *fp;
    char line[200];
    fp = fopen("shopping.txt", "r");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("\n");
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }
    fclose(fp);
}

void insertRecord() {
    addRecord();
}

void deleteRecord() {
    FILE *fp, *temp;
    struct Product p;
    char name[50];
    int found = 0;
    fp = fopen("shopping.txt", "r");
    temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    char line[200];
    for (int i = 0; i < 3; i++) {
        if (fgets(line, sizeof(line), fp))
            fputs(line, temp);
    }
    getchar();
    printf("Enter Product Name to delete: ");
    scanf("%[^\n]s", name);
    while (fscanf(fp, " %[^|]| %[^|]| %f | %d\n", p.name, p.category, &p.price, &p.quantity) == 4) {
        if (strcmp(p.name, name) != 0)
            fprintf(temp, "%s | %s | %.2f | %d\n", p.name, p.category, p.price, p.quantity);
        else
            found = 1;
    }
    fclose(fp);
    fclose(temp);
    remove("shopping.txt");
    rename("temp.txt", "shopping.txt");
    if (found)
        printf("Product deleted successfully.\n");
    else
        printf("Product not found.\n");
}

void searchRecord() {
    FILE *fp;
    struct Product p;
    char name[50];
    int found = 0;
    fp = fopen("shopping.txt", "r");
    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }
    char line[200];
    for (int i = 0; i < 3; i++)
        fgets(line, sizeof(line), fp);
    getchar();
    printf("Enter Product Name to search: ");
    scanf("%[^\n]s", name);
    while (fscanf(fp, " %[^|]| %[^|]| %f | %d\n", p.name, p.category, &p.price, &p.quantity) == 4) {
        if (strcmp(p.name, name) == 0) {
            printf("\nProduct Found:\n");
            printf("Product Name: %s\n", p.name);
            printf("Category: %s\n", p.category);
            printf("Price: %.2f\n", p.price);
            printf("Quantity: %d\n", p.quantity);
            found = 1;
            break;
        }
    }

	

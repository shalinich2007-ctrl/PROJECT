#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Village {
    int houseNo;
    int housemates;
    char headName[50];
    float income;
    char occupation[50];
};

// Function declarations
void addRecord();
void displayRecords();
void insertRecord();
void deleteRecord();
void searchRecord();

int main() {
    int choice;

    while (1) {
        printf("\n========== VILLAGE DATA MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Villager Records\n");
        printf("2. Display All Records\n");
        printf("3. Insert New Record\n");
        printf("4. Delete a Record\n");
        printf("5. Search a Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: insertRecord(); break;
            case 4: deleteRecord(); break;
            case 5: searchRecord(); break;
            case 6: printf("Exiting program...\n"); exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

// Add new records (append mode)
void addRecord() {
    FILE *fp;
    struct Village v;
    char ch;

    fp = fopen("village.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    do {
        printf("\nEnter House Number: ");
        scanf("%d", &v.houseNo);

        printf("Enter Number of Housemates: ");
        scanf("%d", &v.housemates);

        printf("Enter House Head Name (no spaces): ");
        scanf("%s", v.headName);

        printf("Enter Income: ");
        scanf("%f", &v.income);

        printf("Enter Occupation (no spaces): ");
        scanf("%s", v.occupation);

        fprintf(fp, "%d %d %s %.2f %s\n", v.houseNo, v.housemates, v.headName, v.income, v.occupation);

        printf("Add another record? (y/n): ");
        scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');

    fclose(fp);
    printf("Record(s) added successfully!\n");
}

// Display all records in table format
void displayRecords() {
    FILE *fp;
    struct Village v;
    fp = fopen("village.txt", "r");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n%-10s %-15s %-20s %-15s %-20s\n", 
           "HouseNo", "Housemates", "HeadName", "Income", "Occupation");
    printf("--------------------------------------------------------------------------\n");

    while (fscanf(fp, "%d %d %s %f %s", 
                  &v.houseNo, &v.housemates, v.headName, &v.income, v.occupation) == 5) {
        printf("%-10d %-15d %-20s %-15.2f %-20s\n", 
               v.houseNo, v.housemates, v.headName, v.income, v.occupation);
    }

    fclose(fp);
}

// Insert new record (same as add)
void insertRecord() {
    addRecord();
}

// Delete a record by house number
void deleteRecord() {
    FILE *fp, *temp;
    struct Village v;
    int houseNo, found = 0;

    fp = fopen("village.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter House Number to delete: ");
    scanf("%d", &houseNo);

    while (fscanf(fp, "%d %d %s %f %s", 
                  &v.houseNo, &v.housemates, v.headName, &v.income, v.occupation) == 5) {
        if (v.houseNo != houseNo)
            fprintf(temp, "%d %d %s %.2f %s\n", v.houseNo, v.housemates, v.headName, v.income, v.occupation);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);
    remove("village.txt");
    rename("temp.txt", "village.txt");

    if (found)
        printf("Record deleted successfully.\n");
    else
        printf("Record not found.\n");
}

// Search record by house number
void searchRecord() {
    FILE *fp;
    struct Village v;
    int houseNo, found = 0;

    fp = fopen("village.txt", "r");
    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }

    printf("Enter House Number to search: ");
    scanf("%d", &houseNo);

    while (fscanf(fp, "%d %d %s %f %s", 
                  &v.houseNo, &v.housemates, v.headName, &v.income, v.occupation) == 5) {
        if (v.houseNo == houseNo) {
            printf("\nRecord Found:\n");
            printf("House No: %d\n", v.houseNo);
            printf("No. of Housemates: %d\n", v.housemates);
            printf("House Head Name: %s\n", v.headName);
            printf("Income: %.2f\n", v.income);
            printf("Occupation: %s\n", v.occupation);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Record not found!\n");

    fclose(fp);
}

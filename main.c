#include <stdio.h>
#include <string.h>
#include <time.h>

int main() {

    int choice;
    char expenseName[50];
    char category[30];
    float amount;
   

    printf("====================================\n");
    printf("       PERSONAL EXPENSE TRACKER     \n");
    printf("====================================\n");

    printf("\n1. Add Expense");
    printf("\n2. View All Expenses");
    printf("\n3. Calculate Total Expenses");
    printf("\n4. Search Expenses");
    printf("\n5. Monthly Summary");
    printf("\n6. Exit");

    printf("\n\nEnter your choice: ");
    scanf("%d", &choice);

   switch(choice) {

    case 1:
    printf("\n--- ADD NEW EXPENSE ---\n");

    printf("Enter expense name: ");
    scanf(" %[^\n]", expenseName);

    printf("Enter amount: ");
    scanf("%f", &amount);

    printf("Enter category: ");
    scanf(" %[^\n]", category);

    printf("\nExpense added successfully!\n");
    FILE *file = fopen("expenses.txt", "a");

if (file != NULL) {
    time_t now = time(NULL);
struct tm *date = localtime(&now);

fprintf(file, "%s, %.2f, %s, %d-%02d\n",
        expenseName, amount, category,
        date->tm_year + 1900,
        date->tm_mon + 1);
    fclose(file);
    printf("Expense saved successfully!\n");
}
else {
    printf("Error saving expense!\n");
}

    break;

    case 2: {
    FILE *file = fopen("expenses.txt", "r");

    printf("\n--- ALL EXPENSES ---\n");

    if (file == NULL) {
        printf("No expenses found!\n");
    }
    else {
        char line[150];

        while (fgets(line, sizeof(line), file)) {
            printf("%s", line);
        }

        fclose(file);
    }

    break;
}

  case 3: {
    FILE *file = fopen("expenses.txt", "r");
    float total = 0, amount;
    char name[50], category[30];
    int year, month;

    printf("\n--- TOTAL EXPENSES ---\n");

    if (file == NULL) {
        printf("No expenses found!\n");
    }
    else {
        while (fscanf(file,
            " %49[^,], %f, %29[^,], %d-%d",
            name, &amount, category, &year, &month) == 5) {

            total += amount;
        }

        printf("Total Expenses: Rs. %.2f\n", total);

        fclose(file);
    }

    break;
}

case 4: {
    FILE *file = fopen("expenses.txt", "r");
    char searchName[50];
    char line[150];
    int found = 0;

    printf("\n--- SEARCH EXPENSES ---\n");

    if (file == NULL) {
        printf("No expenses found!\n");
    } else {
        printf("Enter expense name to search: ");
        scanf(" %49[^\n]", searchName);

        while (fgets(line, sizeof(line), file)) {
            if (strstr(line, searchName) != NULL) {
                printf("Found: %s", line);
                found = 1;
            }
        }

        if (found == 0) {
            printf("Expense not found!\n");
        }

        fclose(file);
    }

    break;
}

        case 5: {
    FILE *file = fopen("expenses.txt", "r");
    float total = 0, amount;
    char name[50], category[30];
    int year, month;

    time_t now = time(NULL);
    struct tm *date = localtime(&now);

    int currentYear = date->tm_year + 1900;
    int currentMonth = date->tm_mon + 1;

    printf("\n--- MONTHLY EXPENSE SUMMARY ---\n");

    if (file == NULL) {
        printf("No expenses found!\n");
    }
    else {
        while (fscanf(file,
            " %49[^,], %f, %29[^,], %d-%d",
            name, &amount, category, &year, &month) == 5) {

            if (year == currentYear && month == currentMonth) {
                total += amount;
            }
        }

        printf("Month: %02d-%d\n", currentMonth, currentYear);
        printf("Total Expenses: Rs. %.2f\n", total);

        fclose(file);
    }

    break;
}

    case 6: {
    printf("\nThank you for using Personal Expense Tracker!\n");
    printf("Goodbye!\n");
    break;
}
default:
    printf("\nInvalid choice! Please try again.\n");
    break;
}
return 0;   
}
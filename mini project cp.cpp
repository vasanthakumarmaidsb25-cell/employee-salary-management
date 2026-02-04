#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// -----------------------------
// Structures
// -----------------------------
typedef struct {
    char name[50];
    double allowance;
    double bonus;
    double monthly_salary;
} User;

typedef struct {
    double food, travel, sports, family, social, govt, kids, extras, others;
} Expenses;

// -----------------------------
// Globals
// -----------------------------
User user;
Expenses expenses;
int user_exists = 0;

// -----------------------------
// Utilities
// -----------------------------
void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int valid_name(const char *name) {
    if (name[0] == '\0') return 0;
    for (int i = 0; name[i]; i++) {
        if (!isalpha((unsigned char)name[i]) && !isspace((unsigned char)name[i])) return 0;
    }
    return 1;
}

double input_positive(const char *msg) {
    double val;
    int rc;
    do {
        printf("%s", msg);
        rc = scanf("%lf", &val);
        if (rc != 1) {
            printf("Error: Please enter a numeric value.\n");
            clear_input();
            val = -1;
            continue;
        }
        if (val < 0) printf("Error: Value cannot be negative.\n");
    } while (val < 0);
    clear_input();
    return val;
}

int input_int_choice(const char *msg, int min, int max) {
    int choice;
    int rc;
    do {
        printf("%s", msg);
        rc = scanf("%d", &choice);
        if (rc != 1) {
            printf("Error: Please enter an integer.\n");
            clear_input();
            continue;
        }
        clear_input();
        if (choice < min || choice > max) {
            printf("Error: Choice must be between %d and %d.\n", min, max);
        }
    } while (choice < min || choice > max);
    return choice;
}

const char* category_name(int id) {
    switch(id) {
        case 1: return "Food";
        case 2: return "Travel";
        case 3: return "Sports";
        case 4: return "Family";
        case 5: return "Social Life";
        case 6: return "Govt Expenses";
        case 7: return "Kids";
        case 8: return "Extras";
        case 9: return "Others";
        default: return "Unknown";
    }
}

double* category_ref(int id) {
    switch(id) {
        case 1: return &expenses.food;
        case 2: return &expenses.travel;
        case 3: return &expenses.sports;
        case 4: return &expenses.family;
        case 5: return &expenses.social;
        case 6: return &expenses.govt;
        case 7: return &expenses.kids;
        case 8: return &expenses.extras;
        case 9: return &expenses.others;
        default: return NULL;
    }
}

// -----------------------------
// User Functions
// -----------------------------
void add_user() {
    if (user_exists) {
        printf("Error: Only one user allowed.\n");
        return;
    }
    printf("Enter name: ");
    if (fgets(user.name, sizeof(user.name), stdin) == NULL) {
        printf("Error reading name.\n");
        return;
    }
    user.name[strcspn(user.name, "\n")] = 0;

    if (!valid_name(user.name)) {
        printf("Error: Name must contain only letters and spaces.\n");
        return;
    }

    user.allowance = input_positive("Enter allowance: ");
    user.bonus = input_positive("Enter bonus: ");
    user.monthly_salary = input_positive("Enter monthly salary: ");

    user_exists = 1;
    double total_salary = user.allowance + user.bonus + user.monthly_salary;
    printf("User created: %s | Total Salary = %.2f\n", user.name, total_salary);
}

void add_salary() {
    if (!user_exists) { printf("No user exists.\n"); return; }
    printf("Add to Salary Part:\n1. Allowance\n2. Bonus\n3. Monthly Salary\n");
    int choice = input_int_choice("Choice: ", 1, 3);
    double amt = input_positive("Enter amount to add: ");
    if (choice == 1) user.allowance += amt;
    else if (choice == 2) user.bonus += amt;
    else user.monthly_salary += amt;
    printf("Salary added successfully.\n");
}

void update_salary() {
    if (!user_exists) { printf("No user exists.\n"); return; }
    printf("Update Salary Part (overwrite):\n1. Allowance\n2. Bonus\n3. Monthly Salary\n");
    int choice = input_int_choice("Choice: ", 1, 3);
    double new_val = input_positive("Enter new value: ");
    if (choice == 1) user.allowance = new_val;
    else if (choice == 2) user.bonus = new_val;
    else user.monthly_salary = new_val;
    printf("Salary updated successfully.\n");
}

void delete_salary() {
    if (!user_exists) { printf("No user exists.\n"); return; }
    printf("Delete Salary Part:\n1. Allowance\n2. Bonus\n3. Monthly Salary\n");
    int choice = input_int_choice("Choice: ", 1, 3);
    if (choice == 1) user.allowance = 0;
    else if (choice == 2) user.bonus = 0;
    else user.monthly_salary = 0;
    printf("Salary part deleted successfully.\n");
}

// -----------------------------
// Expense Functions
// -----------------------------
void add_expense() {
    if (!user_exists) { printf("No user exists.\n"); return; }
    printf("Choose Expense Category:\n1.Food 2.Travel 3.Sports 4.Family 5.Social Life 6.Govt Expenses 7.Kids 8.Extras 9.Others\n");
    int choice = input_int_choice("Choice: ", 1, 9);
    double amt = input_positive("Enter amount: ");
    double *target = category_ref(choice);
    *target += amt;   // accumulate
    printf("Expense added: %s + %.2f | Current Total = %.2f\n", category_name(choice), amt, *target);
}

void update_expense_category() {
    if (!user_exists) { printf("No user exists.\n"); return; }
    printf("Update Expense Category Total (overwrite):\n1.Food 2.Travel 3.Sports 4.Family 5.Social Life 6.Govt Expenses 7.Kids 8.Extras 9.Others\n");
    int choice = input_int_choice("Choice: ", 1, 9);
    double new_val = input_positive("Enter new total value: ");
    double *target = category_ref(choice);
    *target = new_val;
    printf("%s total updated to %.2f\n", category_name(choice), new_val);
}

void delete_expense_amount() {
    if (!user_exists) { printf("No user exists.\n"); return; }
    printf("Delete Expense Amount:\n1.Food 2.Travel 3.Sports 4.Family 5.Social Life 6.Govt Expenses 7.Kids 8.Extras 9.Others\n");
    int choice = input_int_choice("Choice: ", 1, 9);
    double amt = input_positive("Enter amount to remove: ");
    double *target = category_ref(choice);
    if (amt > *target) {
        printf("Error: Cannot remove more than current %s expense (%.2f).\n", category_name(choice), *target);
    } else {
        *target -= amt;
        printf("%s expense reduced by %.2f. Remaining %s expense: %.2f\n",
               category_name(choice), amt, category_name(choice), *target);
    }
}

void delete_expense_category() {
    if (!user_exists) { printf("No user exists.\n"); return; }
    printf("Delete Entire Expense Category:\n1.Food 2.Travel 3.Sports 4.Family 5.Social Life 6.Govt Expenses 7.Kids 8.Extras 9.Others\n");
    int choice = input_int_choice("Choice: ", 1, 9);
    double *target = category_ref(choice);
    *target = 0;
    printf("%s expenses cleared.\n", category_name(choice));
}

// -----------------------------
// Reports
// -----------------------------
void list_current() {
    if (!user_exists) { printf("No user exists.\n"); return; }
    double total_salary = user.allowance + user.bonus + user.monthly_salary;
    double total_expenses = expenses.food + expenses.travel + expenses.sports +
                            expenses.family + expenses.social + expenses.govt +
                            expenses.kids + expenses.extras + expenses.others;

    printf("\n--- Current Salary ---\n");
    printf("Allowance: %.2f\nBonus: %.2f\nMonthly Salary: %.2f\nTotal Salary: %.2f\n",
           user.allowance, user.bonus, user.monthly_salary, total_salary);

    printf("\n--- Current Expenses ---\n");
    printf("Food: %.2f\nTravel: %.2f\nSports: %.2f\nFamily: %.2f\nSocial Life: %.2f\nGovt: %.2f\nKids: %.2f\nExtras: %.2f\nOthers: %.2f\n",
           expenses.food, expenses.travel, expenses.sports, expenses.family, expenses.social,
           expenses.govt, expenses.kids, expenses.extras, expenses.others);
    printf("Total Expenses: %.2f\n", total_expenses);
}

void view_report() {
    if (!user_exists) { printf("No user exists.\n"); return; }
    double total_salary = user.allowance + user.bonus + user.monthly_salary;
    double total_expenses = expenses.food + expenses.travel + expenses.sports +
                            expenses.family + expenses.social + expenses.govt +
                            expenses.kids + expenses.extras + expenses.others;
    double remaining = total_salary - total_expenses;
    double saved_pct = (total_salary > 0) ? (remaining / total_salary * 100.0) : 0.0;
    double waste_pct = (total_salary > 0) ? (expenses.extras / total_salary * 100.0) : 0.0;
    double necessary_pct = (total_salary > 0) ? ((expenses.family + expenses.kids + expenses.govt) / total_salary * 100.0) : 0.0;

    printf("\n--- Expense Breakdown ---\n");
    printf("Food: %.2f | Travel: %.2f | Sports: %.2f | Family: %.2f | Social Life: %.2f | Govt: %.2f | Kids: %.2f | Extras: %.2f | Others: %.2f\n",
           expenses.food, expenses.travel, expenses.sports, expenses.family, expenses.social,
           expenses.govt, expenses.kids, expenses.extras, expenses.others);

    printf("\nTotal Expenses: %.2f | Remaining: %.2f\n", total_expenses, remaining);
    printf("%% Saved: %.2f | %% Wastes (Extras): %.2f | %% Necessary (Family+Kids+Govt): %.2f\n",
           saved_pct, waste_pct, necessary_pct);

    printf("\n--- Suggestions ---\n");
    if (saved_pct > 30.0) {
        printf("Save 40%%, Emergency 10%%, Essentials 30%%, Leisure 20%%\n");
    } else if (saved_pct >= 10.0) {
        printf("Save 50%%, Emergency 20%%, Essentials 30%%\n");
    } else {
        printf("Strict budgeting, save at least 20%%, essentials only.\n");
    }
}

void end_of_month_reset() {
    if (!user_exists) { printf("No user exists.\n"); return; }
    printf("\nEnd of Month Summary for %s:\n", user.name);
    view_report();

    // Clear salary and expenses
    user.allowance = 0.0;
    user.bonus = 0.0;
    user.monthly_salary = 0.0;
    memset(&expenses, 0, sizeof(expenses));

    printf("\nResetting all salary parts and expenses to zero...\n");
    printf("System ready for new month.\n");
}

// -----------------------------
// Menu
// -----------------------------
void show_menu() {
    if (!user_exists) {
        printf("\nMoney Management System (Single User)\n");
        printf("1. Create User\n");
        printf("0. Exit\n");
    } else {
        printf("\nHello %s\n", user.name);
        printf("2. Add to Salary Part\n");
        printf("3. Update Salary Part (overwrite)\n");
        printf("4. Delete Salary Part\n");
        printf("5. Add Expense\n");
        printf("6. Update Expense Category (overwrite)\n");
        printf("7. Delete Expense Amount (Partial)\n");
        printf("8. Delete Entire Expense Category\n");
        printf("9. View Report & Suggestions\n");
        printf("10. List Current Salary & Expenses\n");
        printf("11. End of Month Reset (Clear Salary & Expenses)\n");
        printf("0. Exit\n");
    }
}

// -----------------------------
// Main
// -----------------------------
int main() {
    int choice;
    while (1) {
        show_menu();
        if (!user_exists) {
            choice = input_int_choice("Choice: ", 0, 1);
            if (choice == 1) add_user();
            else if (choice == 0) { printf("Goodbye.\n"); break; }
        } else {
            choice = input_int_choice("Choice: ", 0, 11);
            switch (choice) {
                case 2: add_salary(); break;
                case 3: update_salary(); break;
                case 4: delete_salary(); break;
                case 5: add_expense(); break;
                case 6: update_expense_category(); break;
                case 7: delete_expense_amount(); break;
                case 8: delete_expense_category(); break;
                case 9: view_report(); break;
                case 10: list_current(); break;
                case 11: end_of_month_reset(); break;
                case 0: printf("Goodbye.\n"); return 0;
                default: printf("Invalid choice.\n"); break;
            }
        }
    }
    return 0;
}

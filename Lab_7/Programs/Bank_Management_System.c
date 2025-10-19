#include <stdio.h>
#include <string.h>

int main() {
    int choice = 0;
    int n = 0, i, j;
    int accNo[50];
    char name[50][50];
    float balance[50];
    int running = 1;

    printf("==== Simple Bank Management System ====\n");

    while (running) {
        printf("\nMenu:\n");
        printf("1. Create Accounts\n");
        printf("2. Display All Accounts\n");
        printf("3. Deposit Money\n");
        printf("4. Withdraw Money\n");
        printf("5. Check Balance\n");
        printf("6. Transfer Money\n");
        printf("7. Find Account by Name\n");
        printf("8. Remove Account\n");
        printf("9. Interest Calculation\n");
        printf("10. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter number of accounts to create: ");
            scanf("%d", &n);

            for (i = 0; i < n; i++) {
                printf("\nEnter details for account %d:\n", i + 1);
                printf("Account Number: ");
                scanf("%d", &accNo[i]);
                printf("Name: ");
                scanf("%s", name[i]);
                printf("Initial Balance: ");
                scanf("%f", &balance[i]);
                if (balance[i] < 0)
                    balance[i] = 0;
            }
            printf("\nAccounts created successfully!\n");
        }

        else if (choice == 2) {
            if (n == 0)
                printf("\nNo accounts available!\n");
            else {
                printf("\n%-10s %-15s %-10s\n", "AccNo", "Name", "Balance");
                for (i = 0; i < n; i++)
                    printf("%-10d %-15s %-10.2f\n", accNo[i], name[i], balance[i]);
            }
        }

        else if (choice == 3) {
            if (n == 0)
                printf("\nNo accounts exist!\n");
            else {
                int acc, found = 0;
                float amt;
                printf("Enter account number to deposit: ");
                scanf("%d", &acc);
                for (i = 0; i < n; i++) {
                    if (accNo[i] == acc) {
                        printf("Enter amount to deposit: ");
                        scanf("%f", &amt);
                        if (amt > 0) {
                            balance[i] += amt;
                            printf("Deposited successfully! New balance: %.2f\n", balance[i]);
                        } else {
                            printf("Invalid amount!\n");
                        }
                        found = 1;
                        break;
                    }
                }
                if (!found)
                    printf("Account not found!\n");
            }
        }

        else if (choice == 4) {
            if (n == 0)
                printf("No accounts exist!\n");
            else {
                int acc, found = 0;
                float amt;
                printf("Enter account number to withdraw: ");
                scanf("%d", &acc);
                for (i = 0; i < n; i++) {
                    if (accNo[i] == acc) {
                        printf("Enter amount to withdraw: ");
                        scanf("%f", &amt);
                        if (amt <= 0)
                            printf("Invalid amount!\n");
                        else if (amt > balance[i])
                            printf("Insufficient balance!\n");
                        else {
                            balance[i] -= amt;
                            printf("Withdrawal successful! Remaining balance: %.2f\n", balance[i]);
                        }
                        found = 1;
                        break;
                    }
                }
                if (!found)
                    printf("Account not found!\n");
            }
        }

        else if (choice == 5) {
            if (n == 0)
                printf("No accounts available!\n");
            else {
                int acc, found = 0;
                printf("Enter account number to check balance: ");
                scanf("%d", &acc);
                i = 0;
                while (i < n) {
                    if (accNo[i] == acc) {
                        printf("Account Holder: %s | Balance: %.2f\n", name[i], balance[i]);
                        found = 1;
                        break;
                    }
                    i++;
                }
                if (!found)
                    printf("Account not found!\n");
            }
        }

        else if (choice == 6) {
            if (n < 2)
                printf("Not enough accounts for transfer!\n");
            else {
                int from, to, found1 = -1, found2 = -1;
                float amt;
                printf("Enter sender account number: ");
                scanf("%d", &from);
                printf("Enter receiver account number: ");
                scanf("%d", &to);

                if (from == to)
                    printf("Cannot transfer to same account!\n");
                else {
                    for (i = 0; i < n; i++) {
                        if (accNo[i] == from)
                            found1 = i;
                        if (accNo[i] == to)
                            found2 = i;
                    }

                    if (found1 == -1 || found2 == -1)
                        printf("Invalid account number(s)!\n");
                    else {
                        printf("Enter amount to transfer: ");
                        scanf("%f", &amt);
                        if (amt <= 0)
                            printf("Invalid amount!\n");
                        else if (amt > balance[found1])
                            printf("Insufficient funds!\n");
                        else {
                            balance[found1] -= amt;
                            balance[found2] += amt;
                            printf("Transfer successful!\n");
                            printf("Sender Balance: %.2f | Receiver Balance: %.2f\n", balance[found1], balance[found2]);
                        }
                    }
                }
            }
        }

        else if (choice == 7) {
            if (n == 0)
                printf("No data to search!\n");
            else {
                char searchName[50];
                int found = 0;
                printf("Enter name to search: ");
                scanf("%s", searchName);
                for (i = 0; i < n; i++) {
                    if (strcmp(name[i], searchName) == 0) {
                        printf("Account found! No: %d | Balance: %.2f\n", accNo[i], balance[i]);
                        found = 1;
                    }
                }
                if (!found)
                    printf("No account found with name %s!\n", searchName);
            }
        }

        else if (choice == 8) {
            if (n == 0)
                printf("No accounts to remove!\n");
            else {
                int acc, found = -1;
                printf("Enter account number to remove: ");
                scanf("%d", &acc);
                for (i = 0; i < n; i++) {
                    if (accNo[i] == acc)
                        found = i;
                }
                if (found == -1)
                    printf("Account not found!\n");
                else {
                    for (j = found; j < n - 1; j++) {
                        accNo[j] = accNo[j + 1];
                        strcpy(name[j], name[j + 1]);
                        balance[j] = balance[j + 1];
                    }
                    n--;
                    printf("Account removed successfully!\n");
                }
            }
        }

        else if (choice == 9) {
            if (n == 0)
                printf("No accounts available!\n");
            else {
                float rate;
                int years;
                printf("Enter interest rate (%%): ");
                scanf("%f", &rate);
                printf("Enter number of years: ");
                scanf("%d", &years);

                printf("\nInterest Calculation Report:\n");
                for (i = 0; i < n; i++) {
                    float interest = (balance[i] * rate * years) / 100;
                    printf("AccNo: %d | Name: %s | Interest: %.2f | New Balance: %.2f\n",
                           accNo[i], name[i], interest, balance[i] + interest);
                }
            }
        }

        else if (choice == 10) {
            printf("\nExiting system... Goodbye!\n");
            running = 0;
        }

        else {
            printf("Invalid choice! Try again.\n");
        }

        if (running) {
            char cont;
            printf("\nDo you want to continue? (y/n): ");
            scanf(" %c", &cont);
            if (cont == 'n' || cont == 'N')
                running = 0;
        }
    }

    printf("\nProgram Terminated.\n");
    
    return 0;
}

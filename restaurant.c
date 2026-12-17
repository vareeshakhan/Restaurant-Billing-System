
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_MENU 20

// STRUCTURES

struct Food
{
    int id;
    char name[30];
    float price;
};

struct OrderItem
{
    int foodIndex;
    int quantity;
    float itemTotal;
};

// FUNCTION PROTOTYPES

void displayMenu(struct Food menu[], int menuCount);
void addFoodItem(struct Food menu[], int *menuCount);
void updateFoodPrice(struct Food menu[], int menuCount);
void removeFoodItem(struct Food menu[], int *menuCount);
void manageMenu(struct Food menu[], int *menuCount);

int takeOrder(struct Food menu[], int menuCount,
              struct OrderItem order[]);

float calculateSubtotal(struct OrderItem order[], int count);
float calculateDiscount(float subtotal);
float calculateTax(float subtotal, float discount);

void printReceipt(struct Food menu[], struct OrderItem order[],
                  int count, float subtotal, float discount,
                  float tax, float finalBill);

int processPayment(float finalBill, int *paymentChoice,
                   float *cashPaid, float *change);

void saveBill(struct Food menu[], struct OrderItem order[],
              int count, float subtotal, float discount,
              float tax, float finalBill, int paymentChoice,
              float cashPaid, float change);

void displaySalesReport(void);

// MAIN FUNCTION

int main()
{
    struct Food menu[MAX_MENU] =
    {
        {1, "Burger", 450},
        {2, "Pizza", 850},
        {3, "Fries", 350},
        {4, "Biryani", 400},
        {5, "Sandwich", 250}
    };

    int menuCount = 5;
    int mainChoice;

    do
    {
        printf("\n====================================\n");
        printf("     RESTAURANT MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Display Food Menu\n");
        printf("2. Place Customer Order\n");
        printf("3. Manage Food Menu\n");
        printf("4. View Sales Report\n");
        printf("5. Exit\n");

        printf("------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &mainChoice) != 1)
        {
            printf("\nInvalid input! Program ended.\n");
            return 0;
        }

        switch (mainChoice)
        {
            case 1:
                displayMenu(menu, menuCount);
                break;

            case 2:
            {
                struct OrderItem order[MAX_ITEMS];

                int count;
                int paymentChoice = 0;
                int paymentSuccess;

                float subtotal;
                float discount;
                float tax;
                float finalBill;
                float cashPaid = 0;
                float change = 0;

                count = takeOrder(menu, menuCount, order);

                if (count == 0)
                {
                    printf("\nNo items ordered.\n");
                    break;
                }

                subtotal = calculateSubtotal(order, count);
                discount = calculateDiscount(subtotal);
                tax = calculateTax(subtotal, discount);

                finalBill = subtotal - discount + tax;

                printReceipt(menu, order, count, subtotal,
                             discount, tax, finalBill);

                paymentSuccess = processPayment(
                    finalBill,
                    &paymentChoice,
                    &cashPaid,
                    &change
                );

                if (paymentSuccess == 1)
                {
                    saveBill(menu, order, count, subtotal,
                             discount, tax, finalBill,
                             paymentChoice, cashPaid, change);
                }

                break;
            }

            case 3:
                manageMenu(menu, &menuCount);
                break;

            case 4:
                displaySalesReport();
                break;

            case 5:
                printf("\nThank you for using our system!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (mainChoice != 5);

    return 0;
}

// FUNCTION 1: DISPLAY FOOD MENU

void displayMenu(struct Food menu[], int menuCount)
{
    printf("\n========== FOOD MENU ==========\n");

    if (menuCount == 0)
    {
        printf("No food items available.\n");
        return;
    }

    printf("\nID\tFood Item\tPrice (Rs.)\n");
    printf("------------------------------------\n");

    for (int i = 0; i < menuCount; i++)
    {
        printf("%d\t%-15s Rs. %.2f\n",
               menu[i].id,
               menu[i].name,
               menu[i].price);
    }
}

// FUNCTION 2: ADD FOOD ITEM

void addFoodItem(struct Food menu[], int *menuCount)
{
    if (*menuCount >= MAX_MENU)
    {
        printf("\nMenu is full!\n");
        return;
    }

    int newID = 1;

    for (int i = 0; i < *menuCount; i++)
    {
        if (menu[i].id >= newID)
        {
            newID = menu[i].id + 1;
        }
    }

    menu[*menuCount].id = newID;

    printf("\nEnter new food name (one word): ");
    scanf("%29s", menu[*menuCount].name);

    printf("Enter food price: Rs. ");

    if (scanf("%f", &menu[*menuCount].price) != 1 ||
        menu[*menuCount].price <= 0)
    {
        printf("\nInvalid price!\n");
        return;
    }

    (*menuCount)++;

    printf("\nFood item added successfully!\n");
}

// FUNCTION 3: UPDATE FOOD PRICE

void updateFoodPrice(struct Food menu[], int menuCount)
{
    int id;
    int found = 0;
    float newPrice;

    displayMenu(menu, menuCount);

    printf("\nEnter food ID to update: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        return;
    }

    for (int i = 0; i < menuCount; i++)
    {
        if (menu[i].id == id)
        {
            printf("Enter new price: Rs. ");

            if (scanf("%f", &newPrice) != 1 ||
                newPrice <= 0)
            {
                printf("Invalid price!\n");
                return;
            }

            menu[i].price = newPrice;

            printf("\nPrice updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nFood ID not found!\n");
    }
}

// FUNCTION 4: REMOVE FOOD ITEM

void removeFoodItem(struct Food menu[], int *menuCount)
{
    int id;
    int found = 0;

    displayMenu(menu, *menuCount);

    printf("\nEnter food ID to remove: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");
        return;
    }

    for (int i = 0; i < *menuCount; i++)
    {
        if (menu[i].id == id)
        {
            for (int j = i; j < *menuCount - 1; j++)
            {
                menu[j] = menu[j + 1];
            }

            (*menuCount)--;

            printf("\nFood item removed successfully!\n");
            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nFood ID not found!\n");
    }
}

// FUNCTION 5: MENU MANAGEMENT

void manageMenu(struct Food menu[], int *menuCount)
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf("           MENU MANAGEMENT\n");
        printf("====================================\n");

        printf("1. Display Food Items\n");
        printf("2. Add Food Item\n");
        printf("3. Update Food Price\n");
        printf("4. Remove Food Item\n");
        printf("5. Back to Main Menu\n");

        printf("------------------------------------\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            return;
        }

        switch (choice)
        {
            case 1:
                displayMenu(menu, *menuCount);
                break;

            case 2:
                addFoodItem(menu, menuCount);
                break;

            case 3:
                updateFoodPrice(menu, *menuCount);
                break;

            case 4:
                removeFoodItem(menu, menuCount);
                break;

            case 5:
                printf("\nReturning to main menu...\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 5);
}

// FUNCTION 6: TAKE CUSTOMER ORDER

int takeOrder(struct Food menu[], int menuCount,
              struct OrderItem order[])
{
    int choice, quantity;
    int count = 0;
    char more;

    if (menuCount == 0)
    {
        printf("\nNo food items available!\n");
        return 0;
    }

    do
    {
        displayMenu(menu, menuCount);

        printf("\nEnter food ID: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            return count;
        }

        printf("Enter quantity: ");

        if (scanf("%d", &quantity) != 1)
        {
            printf("Invalid input!\n");
            return count;
        }

        int found = -1;

        for (int i = 0; i < menuCount; i++)
        {
            if (menu[i].id == choice)
            {
                found = i;
                break;
            }
        }

        if (found != -1 && quantity > 0)
        {
            if (count < MAX_ITEMS)
            {
                order[count].foodIndex = found;
                order[count].quantity = quantity;

                order[count].itemTotal =
                    menu[found].price * quantity;

                count++;

                printf("\nItem added successfully!\n");
            }
            else
            {
                printf("\nOrder limit reached!\n");
                break;
            }
        }
        else
        {
            printf("\nInvalid food ID or quantity!\n");
        }

        printf("\nAdd another item? (y/n): ");
        scanf(" %c", &more);

    } while ((more == 'y' || more == 'Y')
             && count < MAX_ITEMS);

    return count;
}

// FUNCTION 7: CALCULATE SUBTOTAL

float calculateSubtotal(struct OrderItem order[], int count)
{
    float subtotal = 0;

    for (int i = 0; i < count; i++)
    {
        subtotal += order[i].itemTotal;
    }

    return subtotal;
}

// FUNCTION 8: CALCULATE DISCOUNT

float calculateDiscount(float subtotal)
{
    if (subtotal >= 3000)
    {
        return subtotal * 0.10;
    }

    return 0;
}

// FUNCTION 9: CALCULATE TAX

float calculateTax(float subtotal, float discount)
{
    return (subtotal - discount) * 0.05;
}

// FUNCTION 10: PRINT RECEIPT

void printReceipt(struct Food menu[], struct OrderItem order[],
                  int count, float subtotal, float discount,
                  float tax, float finalBill)
{
    printf("\n====================================\n");
    printf("          CUSTOMER RECEIPT\n");
    printf("====================================\n");

    printf("%-15s %5s %10s\n",
           "Food", "Qty", "Amount");

    printf("------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        int index = order[i].foodIndex;

        printf("%-15s %5d %10.2f\n",
               menu[index].name,
               order[i].quantity,
               order[i].itemTotal);
    }

    printf("------------------------------------\n");
    printf("Subtotal:       Rs. %.2f\n", subtotal);
    printf("Discount:       Rs. %.2f\n", discount);
    printf("Tax (5%%):       Rs. %.2f\n", tax);

    printf("------------------------------------\n");
    printf("Final Amount:   Rs. %.2f\n", finalBill);
    printf("====================================\n");
}

// FUNCTION 11: PROCESS PAYMENT

int processPayment(float finalBill, int *paymentChoice,
                   float *cashPaid, float *change)
{
    printf("\n========== PAYMENT OPTIONS ==========\n");
    printf("1. Cash Payment\n");
    printf("2. Card Payment\n");

    printf("\nSelect payment method: ");

    if (scanf("%d", paymentChoice) != 1)
    {
        printf("\nInvalid payment input!\n");
        return 0;
    }

    if (*paymentChoice == 1)
    {
        do
        {
            printf("Enter cash received: Rs. ");

            if (scanf("%f", cashPaid) != 1)
            {
                printf("\nInvalid cash input!\n");
                return 0;
            }

            if (*cashPaid < finalBill)
            {
                printf("Insufficient cash! Try again.\n");
            }

        } while (*cashPaid < finalBill);

        *change = *cashPaid - finalBill;

        printf("\nPayment successful!\n");
        printf("Cash received: Rs. %.2f\n", *cashPaid);
        printf("Change: Rs. %.2f\n", *change);

        return 1;
    }
    else if (*paymentChoice == 2)
    {
        printf("\nCard payment successful!\n");
        return 1;
    }

    printf("\nInvalid payment option!\n");
    return 0;
}

// FUNCTION 12: SAVE BILL AND SALES DATA

void saveBill(struct Food menu[], struct OrderItem order[],
              int count, float subtotal, float discount,
              float tax, float finalBill, int paymentChoice,
              float cashPaid, float change)
{
    FILE *file;

    file = fopen("bills.txt", "a");

    if (file == NULL)
    {
        printf("\nError opening bills.txt!\n");
        return;
    }

    fprintf(file, "\n====================================\n");
    fprintf(file, "          CUSTOMER RECEIPT\n");
    fprintf(file, "====================================\n");

    for (int i = 0; i < count; i++)
    {
        int index = order[i].foodIndex;

        fprintf(file, "%-15s %5d %10.2f\n",
                menu[index].name,
                order[i].quantity,
                order[i].itemTotal);
    }

    fprintf(file, "------------------------------------\n");
    fprintf(file, "Subtotal: Rs. %.2f\n", subtotal);
    fprintf(file, "Discount: Rs. %.2f\n", discount);
    fprintf(file, "Tax: Rs. %.2f\n", tax);
    fprintf(file, "Final Amount: Rs. %.2f\n", finalBill);

    if (paymentChoice == 1)
    {
        fprintf(file, "Payment: Cash\n");
        fprintf(file, "Cash Received: Rs. %.2f\n", cashPaid);
        fprintf(file, "Change: Rs. %.2f\n", change);
    }
    else
    {
        fprintf(file, "Payment: Card\n");
    }

    fprintf(file, "====================================\n\n");

    fclose(file);

    printf("\nBill saved successfully in bills.txt!\n");

    // SAVE SALES INFORMATION

    FILE *sales = fopen("sales.txt", "a");

    if (sales == NULL)
    {
        printf("\nError opening sales.txt!\n");
    }
    else
    {
        fprintf(sales, "ORDER %.2f %d\n",
                finalBill, count);

        for (int i = 0; i < count; i++)
        {
            int index = order[i].foodIndex;

            fprintf(sales, "ITEM %s %d\n",
                    menu[index].name,
                    order[i].quantity);
        }

        fclose(sales);

        printf("Sales information saved successfully!\n");
    }
}

// FUNCTION 13: DISPLAY SALES REPORT

void displaySalesReport(void)
{
    FILE *sales;

    char record[30];
    char itemName[30];

    float revenue = 0;
    float amount;

    int totalOrders = 0;
    int totalUnits = 0;
    int itemCount;
    int quantity;

    char popularItems[100][30];
    int itemSales[100] = {0};
    int uniqueItems = 0;

    sales = fopen("sales.txt", "r");

    if (sales == NULL)
    {
        printf("\nNo sales records found yet!\n");
        return;
    }

    while (fscanf(sales, "%29s", record) == 1)
    {
        if (strcmp(record, "ORDER") == 0)
        {
            if (fscanf(sales, "%f %d",
                       &amount, &itemCount) == 2)
            {
                revenue += amount;
                totalOrders++;
            }
        }
        else if (strcmp(record, "ITEM") == 0)
        {
            if (fscanf(sales, "%29s %d",
                       itemName, &quantity) == 2)
            {
                totalUnits += quantity;

                int found = 0;

                for (int i = 0; i < uniqueItems; i++)
                {
                    if (strcmp(popularItems[i], itemName) == 0)
                    {
                        itemSales[i] += quantity;
                        found = 1;
                        break;
                    }
                }

                if (found == 0 && uniqueItems < 100)
                {
                    strcpy(popularItems[uniqueItems], itemName);
                    itemSales[uniqueItems] = quantity;
                    uniqueItems++;
                }
            }
        }
    }

    fclose(sales);

    printf("\n====================================\n");
    printf("             SALES REPORT\n");
    printf("====================================\n");

    printf("Completed Orders: %d\n", totalOrders);
    printf("Total Revenue: Rs. %.2f\n", revenue);
    printf("Total Food Units Sold: %d\n", totalUnits);

    if (uniqueItems > 0)
    {
        int highest = 0;

        for (int i = 1; i < uniqueItems; i++)
        {
            if (itemSales[i] > itemSales[highest])
            {
                highest = i;
            }
        }

        printf("Most Popular Item: %s\n",
               popularItems[highest]);

        printf("Units Sold: %d\n",
               itemSales[highest]);
    }
    else
    {
        printf("Most Popular Item: None\n");
    }

    printf("====================================\n");
}

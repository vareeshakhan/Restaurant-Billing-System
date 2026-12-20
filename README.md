# Restaurant Billing and Order Management System

A menu-driven Restaurant Billing and Order Management System developed in C for the Programming Fundamentals Lab (CSP-121) at the Institute of Business Management (IoBM), Fall 2026.

The system allows users to display food items, place customer orders, calculate bills, process payments, manage menu items, and view sales reports. It uses structures and file handling to organize data and save billing and sales records.

## Features

- **Display Food Menu:** View available food items, their IDs, and prices.
- **Customer Ordering:** Select food items and enter quantities to place an order.
- **Automatic Bill Calculation:** Calculate subtotal, discount, tax, and final bill.
- **Discount System:** Apply a 10% discount when the subtotal reaches Rs. 3,000 or more.
- **Tax Calculation:** Calculate 5% tax after applying the discount.
- **Payment Processing:** Select a payment option and calculate change for cash payments.
- **Menu Management:** Add new food items, update prices, and remove items.
- **Sales Report:** View completed orders, total revenue, units sold, and the most popular item.
- **File Handling:** Save bill and sales information in text files.

## C Concepts Used

The project demonstrates the following C programming concepts:

- Variables and data types
- Structures (`struct`)
- Arrays
- Functions
- Pointers
- Loops
- Conditional statements (`if-else`)
- `switch` statements
- String handling
- File handling

## Files Used

| File | Purpose |
|---|---|
| `restaurant.c` | Main C source code |
| `bills.txt` | Stores bill and order records |
| `sales.txt` | Stores sales information |
| `restaurant.exe` | Compiled program on Windows |

The text files are created automatically when the program saves the relevant records.

## How to Compile and Run

### Requirements
- Windows computer
- Visual Studio Code or another C IDE
- GCC compiler

### Using the VS Code Terminal

**Step 1:** Open the project folder in VS Code.

**Step 2:** Open the terminal.

**Step 3:** Compile the program:

```bash
gcc restaurant.c -o restaurant
```

**Step 4:** Run the program:

```powershell
.\restaurant.exe
```

## Main Menu

The program provides the following options:

1. Display Food Menu
2. Place Customer Order
3. Manage Food Menu
4. View Sales Report
5. Exit

## Billing Calculation

The program calculates the final bill using the following steps:

1. Calculate the subtotal based on selected food items and quantities.
2. Apply a 10% discount if the subtotal is Rs. 3,000 or more.
3. Calculate 5% tax on the amount after discount.
4. Add the tax to the discounted amount to obtain the final bill.

## Important Notes

- Menu changes are temporary and reset when the program restarts.
- Card payment is a demonstration option and does not process an actual bank transaction.
- Food item names are subject to the input restrictions implemented in the program.

## Project Team

| Member | Student ID |
|---|---|
| Vareesha Khan | 20261-40810 |
| Khadijah Shuja | 20261-41758 |
| Mariyam Noor | 20261-41643 |

## Conclusion

This project demonstrates the practical application of fundamental C programming concepts by developing a simple restaurant billing and order management system. It provides experience in using structures, functions, arrays, pointers, and file handling to solve a real-world problem.

**Course:** Programming Fundamentals Lab (CSP-121)  
**University:** Institute of Business Management (IoBM)  
**Semester:** Fall 2026

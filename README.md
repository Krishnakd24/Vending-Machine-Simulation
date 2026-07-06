# Vending Machine Simulation

A console-based vending machine program written in C++ using object-oriented programming and file handling. The application lets a buyer browse products, add items to a cart, and check out with cash while an owner can add stock and view total profit.

## Features

Buyer flow:

- View products that still have stock
- Add products to a cart
- Review the cart before paying
- Checkout with cash and receive change
- Automatically update inventory after purchase
- Log each transaction to `profit.txt`

Owner flow:

- Password-protected access using `vending123`
- Add a new product to inventory
- Update stock for an existing product
- View total profit from `profit.txt`

## Project Files

- `vending.cpp` - main menu and program entry point
- `buyer.h` - buyer actions, product selection, and checkout
- `owner.h` - owner actions, stock updates, and profit summary
- `model.h` - `Product`, `Item`, and `Cart` classes
- `input.txt` - product inventory data
- `profit.txt` - purchase history and sales log

## How It Works

1. The program starts in `vending.cpp` and shows the main menu.
2. Choosing Buyer loads the latest products from `input.txt`.
3. The cart stores selected products in memory during the session.
4. Checkout deducts purchased quantities from `input.txt` and appends the cart summary to `profit.txt`.
5. Choosing Admin prompts for the owner password before allowing inventory changes or profit checks.

## Inventory Format

The inventory file uses comma-separated values in this order:

```text
id,name,price,stock
```

Example:

```text
1,Lays,20,0
2,Kurkure,20,1
3,Nestle-Coffee,60,3
```

Notes:

- Product names should not contain commas.
- The buyer menu only shows products with stock greater than 0.
- Checkout refuses to proceed if the cart cannot be paid for in full.

## Sample Output

Main menu:

```text
=========================
    VENDING MACHINE
=========================
1. Buyer
2. Admin
3. Exit
```

Buyer menu:

```text
--- Buyer Menu ---
(1) Add Item
(2) View Cart
(3) Checkout
(4) Back
```

Owner menu:

```text
--- Owner Menu ---
(1) Add Items
(2) See Profit
(3) Done
```

## Build and Run

Compile with g++:

```bash
g++ vending.cpp -o vending
```

Run on Windows:

```bash
vending.exe
```

Run on Linux or macOS:

```bash
./vending
```

## Implementation Notes

- `model.h` keeps the cart and product data in STL containers.
- `buyer.h` reloads inventory from disk before adding items.
- `owner.h` rewrites `input.txt` when stock changes or a checkout completes.
- `profit.txt` stores cart summaries, and `See Profit` totals values from lines containing `Total Price = Rs. `.

## Learning Focus

- Classes and friend classes
- Encapsulation
- STL containers such as `vector` and `unordered_map`
- File-based persistence
- Menu-driven console applications



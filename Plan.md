# Book Store Management System

## Project Idea

Each book title has its own stock of copies, stored in a **Stack**. The last copy added is the first one sold (LIFO), like books placed on top of one another on a shelf. All book titles are stored in a **Linked List** that acts as the catalog, and customers waiting to buy books stand in a **Queue** at the checkout.

```text
Inventory (Linked List)
 ├── BookNode: "Harry Potter" → Stack[copy5, copy4, copy3, copy2, copy1]
 ├── BookNode: "1984"         → Stack[copy2, copy1]
 └── BookNode: "Dune"         → Stack[copy1]

CheckoutQueue: [Customer1, Customer2, Customer3, ...]
```

## Work Distribution

### Person 1 — Linked List: Catalog / Inventory
**Classes:** `BookNode` and `Inventory`

| Function | Purpose |
|---|---|
| `addBookTitle(title, price)` | Adds a new book title to the catalog by creating a node. |
| `findBook(title)` | Searches for a title and returns its node. |
| `removeBookTitle(title)` | Removes a title from the catalog. |
| `displayInventory()` | Displays every title and its available copy count. |
| `isBookAvailable(title)` | Returns `true` if the title has at least one copy available; otherwise returns `false`. |

### Person 2 — Stack: Stock for Each Book
**Class:** `CopyStack` (a stack implemented using a linked list; each `BookNode` contains one)

| Function | Purpose |
|---|---|
| `pushCopy()` | Adds a copy to the stock (restocking). |
| `popCopy()` | Sells and removes the most recently added copy. |
| `peek()` | Checks the top copy without removing it. |
| `isEmpty()` | Checks whether there are no copies in stock. |
| `getCount()` | Returns the number of remaining copies. |

### Person 3 — Queue: Customer Checkout Line
**Classes:** `Customer` and `CheckoutQueue` (a queue implemented using a linked list)

| Function | Purpose |
|---|---|
| `enqueueCustomer(name, wantedBook)` | Adds a customer and their requested book to the end of the queue. |
| `dequeueCustomer()` | Removes and returns the customer at the front of the queue for service. |
| `isEmpty()` | Checks whether the queue is empty. |
| `displayQueue()` | Displays all waiting customers in order. |
| `queueLength()` | Returns the number of customers waiting. |

### Person 4 — Integration, Main, and Transaction Log
**Classes:** `StoreSystem` (integrates the other components) and, optionally, `TransactionLog`

| Function | Purpose |
|---|---|
| `processNextCustomer()` | Dequeues the next customer, searches the inventory, sells a copy and records the sale if one is available, or reports that the book is out of stock. |
| `addNewStock(title, qty)` | Calls `pushCopy()` the requested number of times to add stock. |
| `showMenu()` / `run()` | Displays and runs the main menu using a `switch` statement. |
| `printReceipt()` / `displaySalesSummary()` | Prints a receipt or summarizes the sales, including the number of books sold and customer names. |

## Complete Transaction Scenario

1. A customer joins the checkout line with the requested book (`enqueueCustomer`).
2. The cashier serves the next customer (`dequeueCustomer`).
3. The system searches the catalog for the requested title (`findBook`).
4. If the title exists and copies are available (`isBookAvailable`), the system sells one copy (`popCopy`) and records the sale and price.
5. If the title is missing or out of stock, the system informs the customer that the book is unavailable.

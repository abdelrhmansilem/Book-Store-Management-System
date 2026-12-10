# Simple Bookstore Management System — Project Plan

## 1. Project Overview

This project is a small C++ demonstration of three data structures working together in a bookstore:

- **Linked List:** Stores book titles, prices, and stock.
- **Stack:** Stores the available copies of each book.
- **Queue:** Stores customers waiting to be served.

The program runs a short, predefined example. It does not need an interactive menu or user input.

## 2. Project Requirements

- Put all C++ code in **one file: `Guide.cpp`**. Do not create additional `.cpp` or `.h` files.
- Keep this plan in `Plan.md`. It is documentation, not a C++ source file.
- Implement the Linked List, Stack, and Queue manually using nodes and pointers. Do not use `std::list`, `std::stack`, or `std::queue`.
- Use `std::string` for book titles and customer names.
- A new book starts with no copies. Add copies separately.
- Match book titles exactly, including capitalization.
- Check that a Stack or Queue is not empty before removing an item.
- Keep the code and demonstration small and easy to understand.

## 3. Simple Program Flow

The program's `main()` function will:

1. Create the bookstore system.
2. Add a few books and copies.
3. Add a few customers to the Queue.
4. Display the inventory and waiting customers.
5. Serve the customers in FIFO order. Sell one copy if the requested book exists and is in stock; otherwise print a short message.
6. Display the inventory again and show the number of books sold and total revenue.

No interactive menu, database, GUI, login system, transaction history, or receipts are needed.

## 4. Work Distribution — Five People

Everyone works on a separate section of the same `Guide.cpp` file. Agree on the shared names and function signatures before combining the sections. Arrange the code in dependency order: `Customer`, `CopyStack`, `BookNode`, `Inventory`, `CheckoutQueue`, bookstore system, then `main()`.

### Person 1 — CopyStack (Stack)

Implement the Stack for the available copies of one book.

Required operations:

- `pushCopy()` — Adds one copy.
- `popCopy()` — Removes one copy and returns `false` if the Stack is empty.
- `isEmpty()` — Checks whether the Stack has no copies.
- `getCount()` — Returns the number of copies.
- A constructor and destructor to initialize the Stack and release its nodes.

The Stack follows LIFO (Last In, First Out). Copies do not need individual numbers or other details; each node can simply represent one copy.

### Person 2 — Customer and CheckoutQueue (Queue)

Define the `Customer` data type with a name and the title they want. Implement the Queue of waiting customers.

Required operations:

- `enqueueCustomer(name, wantedBook)` — Adds a customer to the back of the Queue.
- `dequeueCustomer(result)` — Removes the first customer and copies their data into `result`; returns `false` if the Queue is empty.
- `isEmpty()` — Checks whether the Queue is empty.
- `displayQueue()` — Displays waiting customers in order.
- A constructor and destructor to initialize the Queue and release its nodes.

The Queue follows FIFO (First In, First Out). Do not search for books or sell copies in this class.

### Person 3 — Book Inventory (Linked List)

Implement the Linked List of books. Each `BookNode` stores a title, price, a `CopyStack` for its stock, and a pointer to the next book.

Required operations:

- `addBookTitle(title, price)` — Adds a book with no copies.
- `findBook(title)` — Finds a book by its exact title or returns `nullptr`.
- `displayInventory()` — Displays each book's title, price, and available copy count.
- A constructor and destructor to initialize and release the list nodes.

Do not add book-removal or other optional features.

### Person 4 — Checkout and Sales

Connect the Queue and Inventory to serve customers.

Required operations:

- `addNewStock(title, quantity)` — Adds copies to an existing book.
- `processNextCustomer()` — Serves the next customer, checks the requested title and stock, and sells one copy when possible.
- Keep only two sales totals: books sold and total revenue.

If the requested book is missing or out of stock, print a short message and do not change the sales totals. Do not add receipts or a transaction history.

### Person 5 — `main()` and Integration

Write the small predefined demonstration in `main()` and help combine the sections in `Guide.cpp`.

- Add a few books, copies, and customers.
- Display the inventory and Queue, process customers, then display the remaining stock and sales totals.
- Include at least one successful sale and one unsuccessful request, such as a missing book or an out-of-stock book.
- Check that the class names and function signatures match across the sections.

## 5. Shared Interfaces

Use these names throughout the project:

- `Customer`: customer name and requested book title.
- `CopyStack`: `pushCopy`, `popCopy`, `isEmpty`, `getCount`.
- `BookNode`: title, price, stock, and next pointer.
- `Inventory`: `addBookTitle`, `findBook`, `displayInventory`.
- `CheckoutQueue`: `enqueueCustomer`, `dequeueCustomer`, `isEmpty`, `displayQueue`.
- Bookstore system: `addNewStock`, `processNextCustomer`, and displays the sales totals.

## 6. Basic Checks

Before presenting the project, check that:

- A new book has zero copies until stock is added.
- Removing from an empty Stack or Queue does not crash the program.
- Customers are served in the order they joined the Queue.
- A successful sale removes one copy and updates both sales totals correctly.
- A missing or out-of-stock book does not change stock or sales totals.
- Inventory and Queue displays handle empty structures clearly.

## 7. File and Run Note

`Plan.md` is a Markdown document and must not be passed to the C++ compiler or linker. The program's C++ source is `Guide.cpp`; the run configuration should use that source file only. The reported linker error indicates that `Plan.md` was passed to the linker as if it were a C++ input file. Editing this plan does not change the run configuration.

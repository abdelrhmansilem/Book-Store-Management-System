# Book Store Management System — Data Structures Project Plan

## 1. Project Idea

The program models a small bookstore using three core data structures:

- **Linked List:** stores the catalog of book titles. Each catalog node owns the title, its price, and that title's stock stack.
- **Stack:** stores the copies available for one title. Restocking pushes copies onto the stack; selling removes the most recently added copy (LIFO).
- **Queue:** stores customers waiting at checkout. Customers are served in the order they joined (FIFO).

```text
Inventory (Linked List)
 ├── BookNode: "Harry Potter", price → CopyStack[copy5, copy4, copy3, copy2, copy1]
 ├── BookNode: "1984", price         → CopyStack[copy2, copy1]
 └── BookNode: "Dune", price          → CopyStack[copy1]

CheckoutQueue (Queue): [Customer1, Customer2, Customer3, ...]
```

### Project boundaries

- Implement the catalog, stock, and checkout queue with manually managed linked nodes. Do not replace these core structures with `std::list`, `std::stack`, or `std::queue`; implementing the structures is the point of the project.
- Use `std::string` for names and titles. Use `double` for prices and `int` for counts.
- Validate empty structures and invalid input before accessing or removing nodes.
- Exact title matching is case-sensitive unless the team agrees to implement case-insensitive matching.
- A newly added title starts with zero copies. Stock is added separately through the stack.

## 2. Shared Data and Interface Agreements

Agree on these names and return-value conventions before implementation so the files can be integrated without mismatched interfaces:

- `BookNode` is the catalog node. It contains a `CopyStack` for its own title.
- The stack uses its own internal `CopyNode`; it does not use `BookNode` as a copy node.
- `Customer` contains a customer's name and the title they want.
- `CheckoutQueue` uses its own internal queue node and stores `Customer` values.
- For operations that may fail, return `bool`. For example, `dequeueCustomer(Customer& result)` returns `false` if the queue is empty.
- `findBook` returns a `BookNode*`, or `nullptr` when the title is not in the catalog.
- Each structure is responsible for releasing the nodes it allocated. Include destructors and prevent accidental shallow copying of owning linked structures, or explicitly implement safe copy operations.

## 3. Work Distribution

### Person 1 — Linked List: Catalog / Inventory

**Classes:** `BookNode` and `Inventory`  
**Owns:** `LinkedList.cpp` (and its declarations/header, if the team uses a header file)

#### `BookNode` data fields

| Attribute | Type | Purpose |
|---|---|---|
| `title` | `std::string` | Name of the book title represented by this catalog node. |
| `price` | `double` | Sale price for one copy of this title. |
| `stock` | `CopyStack` | The stack containing this title's available copies. |
| `next` | `BookNode*` | Pointer to the next title in the catalog; `nullptr` means this is the last node. |

The inventory head pointer is the start of the catalog. Keep the stack's implementation owned by Person 2; Person 1 only calls its public methods.

#### `Inventory` data fields

| Attribute | Type | Purpose |
|---|---|---|
| `head` | `BookNode*` | First node in the catalog, or `nullptr` when there are no titles. |

#### Functions and responsibilities

| Function | Suggested signature | Detailed behavior |
|---|---|---|
| Constructor | `Inventory()` | Initializes `head` to `nullptr`. |
| Destructor | `~Inventory()` | Deletes every catalog node. Each node's `CopyStack` must also release its own copy nodes. |
| `addBookTitle` | `bool addBookTitle(const std::string& title, double price)` | Rejects an empty title, a non-positive price, or a duplicate title. Otherwise creates a node with an empty stock stack and inserts it into the list. Returns whether it succeeded. It must not add copies. |
| `findBook` | `BookNode* findBook(const std::string& title)` | Traverses from `head`, compares titles, and returns the matching node or `nullptr`. |
| `removeBookTitle` | `bool removeBookTitle(const std::string& title)` | Finds and unlinks the matching node, correctly handling removal at the head, middle, or end. To avoid losing inventory, refuse removal while its stack is non-empty. Returns whether it removed the title. |
| `displayInventory` | `void displayInventory() const` | Prints each title, price, and available-copy count using the stock stack's `getCount()`. Prints a clear message if the catalog is empty. |
| `isBookAvailable` | `bool isBookAvailable(const std::string& title) const` | Returns `true` only when the title exists and its stack contains at least one copy. A missing title returns `false`. |

**Person 1 should deliver:** catalog insertion, search, safe removal, display, availability checks, and cleanup. Do not implement checkout processing or the queue.

### Person 2 — Stack: Stock for Each Book

**Class:** `CopyStack`  
**Owns:** `Stack.cpp` (and its declarations/header, if used)

#### Internal `CopyNode` data fields

| Attribute | Type | Purpose |
|---|---|---|
| `copyNumber` | `int` | Optional identifier for demonstrating which copy is on top. It is not a separate book title. |
| `next` | `CopyNode*` | Pointer to the copy below this one in the stack. |

#### `CopyStack` data fields

| Attribute | Type | Purpose |
|---|---|---|
| `topNode` | `CopyNode*` | Top of the stack; `nullptr` means no copies are available. |
| `count` | `int` | Number of copies currently in the stack. |
| `nextCopyNumber` | `int` | Optional counter used to assign demonstration identifiers as copies are pushed. |

#### Functions and responsibilities

| Function | Suggested signature | Detailed behavior |
|---|---|---|
| Constructor | `CopyStack()` | Initializes `topNode` to `nullptr`, `count` to `0`, and the optional copy identifier counter. |
| Destructor | `~CopyStack()` | Deletes every `CopyNode` still in the stack. |
| `pushCopy` | `void pushCopy()` | Allocates one copy node, links it at `topNode`, and increments `count`. This represents restocking one copy. |
| `popCopy` | `bool popCopy()` | Returns `false` without changing anything if empty. Otherwise removes and deletes the top node, decrements `count`, and returns `true`. This represents selling one copy. |
| `peek` | `bool peek(int& copyNumber) const` | Returns `false` if empty. Otherwise writes the top copy's identifier to `copyNumber` (if identifiers are used) without removing the copy, then returns `true`. |
| `isEmpty` | `bool isEmpty() const` | Returns whether `topNode` is `nullptr` (or equivalently whether `count` is zero). |
| `getCount` | `int getCount() const` | Returns the number of remaining copies. |

Keep `count` accurate after every successful push and pop. Do not let `popCopy` access a null pointer. Person 2 does not search titles or manage customers.

### Person 3 — Queue: Customer Checkout Line

**Types:** `Customer` and `CheckoutQueue`  
**Owns:** `Queue.cpp` (and its declarations/header, if used)

#### `Customer` data fields

| Attribute | Type | Purpose |
|---|---|---|
| `name` | `std::string` | Customer's name. |
| `wantedBook` | `std::string` | Title requested by the customer. |

A simple `struct Customer` is appropriate because these fields are the data passed between the queue and the store system.

#### Internal `QueueNode` data fields

| Attribute | Type | Purpose |
|---|---|---|
| `customer` | `Customer` | Customer stored in this queue node. |
| `next` | `QueueNode*` | Pointer to the next customer in line. |

#### `CheckoutQueue` data fields

| Attribute | Type | Purpose |
|---|---|---|
| `frontNode` | `QueueNode*` | First customer to be served. |
| `rearNode` | `QueueNode*` | Last customer in line, where new customers are added. |
| `count` | `int` | Number of customers currently waiting. |

#### Functions and responsibilities

| Function | Suggested signature | Detailed behavior |
|---|---|---|
| Constructor | `CheckoutQueue()` | Initializes `frontNode` and `rearNode` to `nullptr`, and `count` to `0`. |
| Destructor | `~CheckoutQueue()` | Deletes every queue node still waiting. |
| `enqueueCustomer` | `bool enqueueCustomer(const std::string& name, const std::string& wantedBook)` | Rejects blank names or titles. Creates a `Customer` and adds it at the rear. If the queue was empty, both front and rear point to the new node. Increments `count`. |
| `dequeueCustomer` | `bool dequeueCustomer(Customer& result)` | Returns `false` if empty. Otherwise copies the front customer's data into `result`, removes the front node, decrements `count`, and sets `rearNode` to `nullptr` if the queue becomes empty. |
| `isEmpty` | `bool isEmpty() const` | Returns whether the queue has no nodes. |
| `displayQueue` | `void displayQueue() const` | Prints waiting customers from front to rear, including their requested titles. Prints a clear message if the queue is empty. |
| `queueLength` | `int queueLength() const` | Returns the number of customers waiting. |

Maintain FIFO order: add only at the rear and serve only from the front. Person 3 does not look up inventory or sell books.

### Person 4 — Integration, Main, and Transaction Log

**Classes:** `StoreSystem` and optional `TransactionLog`  
**Owns:** `Main.cpp` and integration logic

#### `StoreSystem` data fields

| Attribute | Type | Purpose |
|---|---|---|
| `inventory` | `Inventory` | The store's catalog and each title's stock. |
| `checkoutQueue` | `CheckoutQueue` | Customers waiting to be served. |
| `totalBooksSold` | `int` | Number of successful sales during this program run. |
| `totalRevenue` | `double` | Total price of successful sales. |
| `transactionLog` | `TransactionLog` or a simple collection | Optional record of checkout results. |

`StoreSystem` coordinates the other classes by calling their public functions. It should not manipulate `BookNode`, `CopyNode`, or `QueueNode` pointers directly.

#### Optional `Transaction` fields

| Attribute | Type | Purpose |
|---|---|---|
| `customerName` | `std::string` | Customer involved in the checkout. |
| `bookTitle` | `std::string` | Requested and sold title. |
| `price` | `double` | Price charged for a successful sale; use `0.0` for a failed request if failed attempts are logged. |
| `sold` | `bool` | Indicates whether a copy was successfully sold. |

The team may implement the optional log with a small `std::vector<Transaction>`; this does not replace the required linked-list, stack, or queue implementations.

#### Functions and responsibilities

| Function | Suggested signature | Detailed behavior |
|---|---|---|
| Constructor | `StoreSystem()` | Initializes sale counters and revenue. The inventory and queue initialize themselves. |
| `processNextCustomer` | `void processNextCustomer()` | Dequeues one customer. If the queue is empty, reports that there is nobody to serve. Otherwise searches the catalog. If the title exists and has stock, removes one copy, uses the title's price, updates sales and revenue, and reports the sale. If the title is missing or out of stock, reports that clearly and does not change stock, sales, or revenue. Records the result if logging is enabled. |
| `addNewStock` | `bool addNewStock(const std::string& title, int qty)` | Rejects a non-positive quantity or an unknown title. Finds the book and calls its `stock.pushCopy()` exactly `qty` times. Returns whether it succeeded. |
| `showMenu` | `void showMenu() const` | Displays the available menu options and what each option does. |
| `run` | `void run()` | Owns the main program flow and uses a `switch` statement to dispatch menu choices. Keep input handling and menu choices in this class/Main rather than in the data-structure classes. |
| `printReceipt` | `void printReceipt(const Customer& customer, const BookNode& book) const` | Prints the customer, title, and price after a successful sale. Do not call it for an unsuccessful sale. |
| `displaySalesSummary` | `void displaySalesSummary() const` | Displays total successful books sold and total revenue. If a transaction log is present, may also list successful customers and failed requests separately. |

**Person 4 should deliver:** the main menu, connection between the three structures, checkout behavior, stock-restocking operation, receipts, and sales totals. Do not rewrite the internal linked-list, stack, or queue algorithms owned by the other team members.

## 4. Integration Rules

1. Person 1 exposes `findBook` and gives Person 4 access to the matching node's title, price, and stock operations. Person 4 must not traverse or change the inventory links itself.
2. Person 2 supplies `pushCopy`, `popCopy`, `isEmpty`, and `getCount`. Inventory display and checkout use these public operations.
3. Person 3 supplies `enqueueCustomer` and `dequeueCustomer`; only `StoreSystem` decides what to do with a dequeued customer's request.
4. A sale is successful only if the title exists and `popCopy()` succeeds. Update `totalBooksSold` and `totalRevenue` only after that success.
5. If a title is missing or out of stock, the customer still leaves the queue after being served, but stock and sales totals remain unchanged.
6. Decide as a team whether menu input is validated and whether the optional transaction log records failed requests. Keep the decision consistent in all files.

## 5. Complete Checkout Scenario

1. A customer joins the line through `enqueueCustomer(name, wantedBook)`.
2. `processNextCustomer()` calls `dequeueCustomer` to serve the person at the front.
3. The system calls `findBook(wantedBook)` in the inventory.
4. If the title exists and `isBookAvailable` is true, the system calls `popCopy`, charges the stored price, updates the sales totals, and prints a receipt.
5. If the title does not exist or has no copies, the system reports that the book is unavailable. No sale is recorded and no stock is removed.
6. The next customer remains at the front until the next call to `processNextCustomer()`.

## 6. Suggested Team Checks

Test each member's structure independently before integration:

- **Inventory:** empty catalog, adding/searching titles, duplicate title, removal at head/middle/end, and refusing removal while stock remains.
- **CopyStack:** empty peek/pop, several pushes, LIFO pop order, and correct count after every operation.
- **CheckoutQueue:** empty dequeue, enqueue order, dequeue FIFO order, one-element transition back to empty, and correct queue length.
- **StoreSystem:** successful sale, missing title, out-of-stock title, invalid restock quantity, unknown title during restock, and sales/revenue totals that change only after successful sales.

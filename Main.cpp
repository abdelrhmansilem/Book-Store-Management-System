#include <string>

using namespace std;

// Person 2: Customer information stored in the checkout queue.
struct Customer {
    string name;
    string wantedBook;
};

// Person 1: Stack of available copies for one book title.
class CopyStack {
private:
    struct CopyNode {
        CopyNode* next;
    };

    CopyNode* topNode;
    int count;

public:
    // Person 1: Initializes an empty stack.
    CopyStack();

    // Person 1: Releases all stack nodes.
    ~CopyStack();

    // Person 1: Adds one copy to the stack.
    void pushCopy();

    // Person 1: Removes one copy; returns false if the stack is empty.
    bool popCopy();

    // Person 1: Checks whether the stack is empty.
    bool isEmpty() const;

    // Person 1: Returns the number of available copies.
    int getCount() const;
};

// Person 3: One book entry in the linked-list inventory.
struct BookNode {
    string title;
    double price;
    CopyStack stock;
    BookNode* next;

    // Person 3: Initializes a book entry with no copies and no next entry.
    BookNode(const string& bookTitle, double bookPrice);
};

// Person 3: Linked list of bookstore titles.
class Inventory {
private:
    BookNode* head;

public:
    // Person 3: Initializes an empty inventory.
    Inventory();

    // Person 3: Releases all book entries.
    ~Inventory();

    // Person 3: Adds a book title with no copies.
    bool addBookTitle(const string& title, double price);

    // Person 3: Finds a title or returns nullptr if it is not in the inventory.
    BookNode* findBook(const string& title);

    // Person 3: Read-only version of findBook.
    const BookNode* findBook(const string& title) const;

    // Person 3: Displays each title, price, and available copy count.
    void displayInventory() const;
};

// Person 2: First-in, first-out queue of waiting customers.
class CheckoutQueue {
private:
    struct QueueNode {
        Customer customer;
        QueueNode* next;
    };

    QueueNode* frontNode;
    QueueNode* rearNode;

public:
    // Person 2: Initializes an empty customer queue.
    CheckoutQueue();

    // Person 2: Releases all remaining queue nodes.
    ~CheckoutQueue();

    // Person 2: Adds a customer to the back of the queue.
    bool enqueueCustomer(const string& name, const string& wantedBook);

    // Person 2: Removes the first customer; returns false if the queue is empty.
    bool dequeueCustomer(Customer& result);

    // Person 2: Checks whether the queue is empty.
    bool isEmpty() const;

    // Person 2: Displays waiting customers in FIFO order.
    void displayQueue() const;
};

// Person 4: Connects the inventory and customer queue to process sales.
class StoreSystem {
private:
    Inventory inventory;
    CheckoutQueue checkoutQueue;
    int totalBooksSold;
    double totalRevenue;

public:
    // Person 4: Initializes the store and sales totals.
    StoreSystem();

    // Person 4: Adds a book title to the inventory.
    bool addBookTitle(const string& title, double price);

    // Person 4: Adds copies to an existing title.
    bool addNewStock(const string& title, int quantity);

    // Person 4: Adds a customer to the checkout queue.
    bool enqueueCustomer(const string& name, const string& wantedBook);

    // Person 4: Serves the next customer and updates sales totals if a copy is sold.
    void processNextCustomer();

    // Person 4: Displays the inventory and waiting customers.
    void displayStoreStatus() const;

    // Person 4: Displays the number of books sold and total revenue.
    void displaySalesSummary() const;
};

// Person 5: Creates the store and runs the predefined demonstration.
int main();

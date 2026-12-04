#include <iomanip>  // Standard C++ library: formats prices as currency.
#include <iostream> // Standard C++ library: prints the program output.
#include <string>   // Standard C++ library: stores book titles and customer names.
#include <vector>   // Standard C++ library: stores the transaction history.

using namespace std;

struct Customer {
    string name;
    string wantedBook;
};

struct Transaction {
    string customerName;
    string bookTitle;
    double price;
    bool sold;
};

// Person 2: Stack of available copies for one book title.
class CopyStack {
private:
    struct CopyNode {
        int copyNumber;
        CopyNode* next;

        // Person 2: Creates one stack node for a book copy.
        CopyNode(int number, CopyNode* nextNode)
            : copyNumber(number), next(nextNode) {}
    };

    CopyNode* topNode;
    int count;
    int nextCopyNumber;

public:
    // Person 2: Starts with no copies; the first copy number is 1.
    CopyStack() : topNode(nullptr), count(0), nextCopyNumber(1) {}

    // Person 2: Frees every stack node when the book is removed.
    ~CopyStack() {
        while (topNode != nullptr) {
            CopyNode* removedNode = topNode;
            topNode = topNode->next;
            delete removedNode;
        }
    }

    CopyStack(const CopyStack&) = delete;
    CopyStack& operator=(const CopyStack&) = delete;

    // Person 2: Adds a new copy to the top of the stack.
    void pushCopy() {
        topNode = new CopyNode(nextCopyNumber, topNode);
        ++nextCopyNumber;
        ++count;
    }

    // Person 2: Removes the newest copy; returns false if stock is empty.
    bool popCopy() {
        if (topNode == nullptr) {
            return false;
        }

        CopyNode* removedNode = topNode;
        topNode = topNode->next;
        delete removedNode;
        --count;
        return true;
    }

    // Person 2: Reads the newest copy number without removing the copy.
    bool peek(int& copyNumber) const {
        if (topNode == nullptr) {
            return false;
        }
        copyNumber = topNode->copyNumber;
        return true;
    }

    // Person 2: Returns true when there are no copies in stock.
    bool isEmpty() const {
        return topNode == nullptr;
    }

    // Person 2: Returns the number of available copies.
    int getCount() const {
        return count;
    }
};

// Person 1: One catalog entry containing a title, price, stock, and next link.
struct BookNode {
    string title;
    double price;
    CopyStack stock;
    BookNode* next;

    // Person 1: Creates a book entry with no stock or next catalog entry.
    BookNode(const string& bookTitle, double bookPrice)
        : title(bookTitle), price(bookPrice), stock(), next(nullptr) {}
};

// Person 1: Linked list catalog of all book titles.
class Inventory {
private:
    BookNode* head;

    // Person 1: Returns true when the title contains only whitespace.
    bool isBlank(const string& text) const {
        for (char character : text) {
            if (character != ' ' && character != '\t' && character != '\n' &&
                character != '\r' && character != '\f' && character != '\v') {
                return false;
            }
        }
        return true;
    }

public:
    // Person 1: Starts with an empty catalog.
    Inventory() : head(nullptr) {}

    // Person 1: Deletes all catalog entries and their stock stacks.
    ~Inventory() {
        while (head != nullptr) {
            BookNode* removedNode = head;
            head = head->next;
            delete removedNode;
        }
    }

    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;

    // Person 1: Adds a title if it is nonblank, has a positive price, and is unique.
    bool addBookTitle(const string& title, double price) {
        if (isBlank(title) || price <= 0.0 || findBook(title) != nullptr) {
            return false;
        }

        BookNode* newNode = new BookNode(title, price);
        newNode->next = head;
        head = newNode;
        return true;
    }

    // Person 1: Finds a title and returns its node, or nullptr if not found.
    BookNode* findBook(const string& title) {
        BookNode* current = head;
        while (current != nullptr) {
            if (current->title == title) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    // Person 1: Const version of findBook for read-only searches.
    const BookNode* findBook(const string& title) const {
        const BookNode* current = head;
        while (current != nullptr) {
            if (current->title == title) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    // Person 1: Removes a title only when it exists and has no copies in stock.
    bool removeBookTitle(const string& title) {
        BookNode* previous = nullptr;
        BookNode* current = head;

        while (current != nullptr && current->title != title) {
            previous = current;
            current = current->next;
        }

        if (current == nullptr || !current->stock.isEmpty()) {
            return false;
        }

        if (previous == nullptr) {
            head = current->next;
        } else {
            previous->next = current->next;
        }
        delete current;
        return true;
    }

    // Person 1: Prints every title, its price, and its available copy count.
    void displayInventory() const {
        if (head == nullptr) {
            cout << "The inventory is empty.\n";
            return;
        }

        cout << "\nInventory:\n";
        const BookNode* current = head;
        while (current != nullptr) {
            cout << "- " << current->title << " | $"
                      << fixed << setprecision(2) << current->price
                      << " | Copies: " << current->stock.getCount() << '\n';
            current = current->next;
        }
    }

    // Person 1: Returns true if the title exists and has at least one copy.
    bool isBookAvailable(const string& title) const {
        const BookNode* book = findBook(title);
        return book != nullptr && !book->stock.isEmpty();
    }
};

// Person 3: First-in, first-out queue of customers waiting to check out.
class CheckoutQueue {
private:
    struct QueueNode {
        Customer customer;
        QueueNode* next;

        // Person 3: Creates a queue node containing one customer.
        explicit QueueNode(const Customer& customerData)
            : customer(customerData), next(nullptr) {}
    };

    QueueNode* frontNode;
    QueueNode* rearNode;
    int count;

    // Person 3: Returns true when a text field contains only whitespace.
    bool isBlank(const string& text) const {
        for (char character : text) {
            if (character != ' ' && character != '\t' && character != '\n' &&
                character != '\r' && character != '\f' && character != '\v') {
                return false;
            }
        }
        return true;
    }

public:
    // Person 3: Starts with an empty customer queue.
    CheckoutQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    // Person 3: Frees all customers still waiting when the queue is destroyed.
    ~CheckoutQueue() {
        while (frontNode != nullptr) {
            QueueNode* removedNode = frontNode;
            frontNode = frontNode->next;
            delete removedNode;
        }
        rearNode = nullptr;
        count = 0;
    }

    CheckoutQueue(const CheckoutQueue&) = delete;
    CheckoutQueue& operator=(const CheckoutQueue&) = delete;

    // Person 3: Adds a customer at the rear; rejects blank name or book title.
    bool enqueueCustomer(const string& name, const string& wantedBook) {
        if (isBlank(name) || isBlank(wantedBook)) {
            return false;
        }

        QueueNode* newNode = new QueueNode({name, wantedBook});
        if (rearNode == nullptr) {
            frontNode = newNode;
            rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        ++count;
        return true;
    }

    // Person 3: Removes the first customer and copies their data into result.
    bool dequeueCustomer(Customer& result) {
        if (frontNode == nullptr) {
            return false;
        }

        QueueNode* removedNode = frontNode;
        result = removedNode->customer;
        frontNode = frontNode->next;
        delete removedNode;
        --count;

        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        return true;
    }

    // Person 3: Returns true when nobody is waiting.
    bool isEmpty() const {
        return frontNode == nullptr;
    }

    // Person 3: Prints waiting customers from the front to the rear.
    void displayQueue() const {
        if (isEmpty()) {
            cout << "The checkout queue is empty.\n";
            return;
        }

        cout << "\nCheckout queue:\n";
        const QueueNode* current = frontNode;
        int position = 1;
        while (current != nullptr) {
            cout << position << ". " << current->customer.name
                      << " wants \"" << current->customer.wantedBook << "\"\n";
            current = current->next;
            ++position;
        }
    }

    // Person 3: Returns the number of customers waiting.
    int queueLength() const {
        return count;
    }
};

// Person 4: Connects the inventory, customer queue, and sales records.
class StoreSystem {
private:
    Inventory inventory;
    CheckoutQueue checkoutQueue;
    int totalBooksSold;
    double totalRevenue;
    vector<Transaction> transactionLog;

public:
    // Person 4: Initializes the sales totals to zero.
    StoreSystem() : totalBooksSold(0), totalRevenue(0.0) {}

    StoreSystem(const StoreSystem&) = delete;
    StoreSystem& operator=(const StoreSystem&) = delete;

    // Person 4: Adds a new book title using the Inventory class.
    bool addBookTitle(const string& title, double price) {
        return inventory.addBookTitle(title, price);
    }

    // Person 4: Adds qty copies to a title; rejects unknown titles or bad quantities.
    bool addNewStock(const string& title, int qty) {
        if (qty <= 0) {
            return false;
        }

        BookNode* book = inventory.findBook(title);
        if (book == nullptr) {
            return false;
        }

        for (int i = 0; i < qty; ++i) {
            book->stock.pushCopy();
        }
        return true;
    }

    // Person 4: Adds a valid customer request to the checkout queue.
    bool enqueueCustomer(const string& name, const string& wantedBook) {
        return checkoutQueue.enqueueCustomer(name, wantedBook);
    }

    // Person 4: Serves the next customer, sells a copy if available, and records the result.
    void processNextCustomer() {
        Customer customer;
        if (!checkoutQueue.dequeueCustomer(customer)) {
            cout << "There is nobody waiting at checkout.\n";
            return;
        }

        BookNode* book = inventory.findBook(customer.wantedBook);
        if (book == nullptr) {
            cout << "Sorry, \"" << customer.wantedBook
                      << "\" is not in the catalog.\n";
            transactionLog.push_back({customer.name, customer.wantedBook, 0.0, false});
            return;
        }

        if (!book->stock.popCopy()) {
            cout << "Sorry, \"" << customer.wantedBook
                      << "\" is out of stock.\n";
            transactionLog.push_back({customer.name, customer.wantedBook, 0.0, false});
            return;
        }

        ++totalBooksSold;
        totalRevenue += book->price;
        printReceipt(customer, *book);
        transactionLog.push_back({customer.name, customer.wantedBook, book->price, true});
    }

    // Person 4: Prints the available operations for the demonstration.
    void showMenu() const {
        cout << "\nBook Store Management System\n"
                  << "1. Add a book title and set its price\n"
                  << "2. Restock a book title\n"
                  << "3. Add a customer to the checkout queue\n"
                  << "4. Serve the next customer\n"
                  << "5. Display inventory and checkout queue\n"
                  << "6. Display sales summary\n";
    }

    // Person 4: Runs a default example without asking for keyboard input.
    void run() {
        showMenu();
        cout << "\nRunning the default demonstration...\n";

        addBookTitle("Harry Potter", 15.99);
        addBookTitle("1984", 9.50);
        addNewStock("Harry Potter", 2);
        addNewStock("1984", 1);

        enqueueCustomer("Alice", "Harry Potter");
        enqueueCustomer("Bob", "1984");
        enqueueCustomer("Charlie", "Dune");

        displayInventory();
        displayQueue();
        processNextCustomer();
        processNextCustomer();
        processNextCustomer();
        displayInventory();
        displaySalesSummary();
    }

    // Person 4: Prints a receipt for a successful sale.
    void printReceipt(const Customer& customer, const BookNode& book) const {
        cout << "\nReceipt\n"
                  << "Customer: " << customer.name << '\n'
                  << "Book: " << book.title << '\n'
                  << "Price: $" << fixed << setprecision(2)
                  << book.price << '\n';
    }

    // Person 4: Prints sales totals and the outcome of every processed request.
    void displaySalesSummary() const {
        cout << "\nSales summary\n"
                  << "Books sold: " << totalBooksSold << '\n'
                  << "Total revenue: $" << fixed << setprecision(2)
                  << totalRevenue << '\n'
                  << "Transaction log:\n";

        if (transactionLog.empty()) {
            cout << "No transactions have been processed.\n";
            return;
        }

        for (const Transaction& transaction : transactionLog) {
            cout << "- " << transaction.customerName << " | "
                      << transaction.bookTitle << " | ";
            if (transaction.sold) {
                cout << "Sold for $" << fixed << setprecision(2)
                          << transaction.price;
            } else {
                cout << "Not sold";
            }
            cout << '\n';
        }
    }

    // Person 4: Displays the catalog using the Inventory class.
    void displayInventory() const {
        inventory.displayInventory();
    }

    // Person 4: Displays waiting customers using the CheckoutQueue class.
    void displayQueue() const {
        checkoutQueue.displayQueue();
    }
};

// Person 4: Creates the store system and starts its default demonstration.
int main() {
    StoreSystem store;
    store.run();
    return 0;
}

#include <iostream>
#include <string>

using namespace std;

struct Customer {
    string name;
    string wantedBook;
};

struct CopyNode {
    CopyNode* next;
};

class CopyStack {
private:
    CopyNode* top;
    int count;

public:
    CopyStack() { top = nullptr; count = 0; }

    ~CopyStack() {
        while (!isEmpty()) {
            popCopy();
        }
    }

    bool isEmpty() { return top == nullptr; }

    void pushCopy() {
        CopyNode* newNode = new CopyNode();
        newNode->next = top;
        top = newNode;
        count++;
    }

    bool popCopy() {
        if (isEmpty()) {
            return false;
        }
        CopyNode* temp = top;
        top = top->next;
        delete temp;
        count--;
        return true;
    }

    int getCount() { return count; }
};

struct BookNode {
    string title;
    double price;
    CopyStack stock;
    BookNode* next;

    BookNode(string bookTitle, double bookPrice) {
        title = bookTitle;
        price = bookPrice;
        next = nullptr;
    }
};

class Inventory {
private:
    BookNode* head;

public:
    Inventory() { head = nullptr; }

    ~Inventory() {
        while (head != nullptr) {
            BookNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool addBookTitle(string title, double price) {
        if (findBook(title) != nullptr) {
            return false;
        }
        BookNode* newNode = new BookNode(title, price);
        newNode->next = head;
        head = newNode;
        return true;
    }

    BookNode* findBook(string title) {
        BookNode* current = head;
        while (current != nullptr) {
            if (current->title == title) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    void displayInventory() {
        if (head == nullptr) {
            cout << "The inventory is empty.\n";
            return;
        }
        cout << "\n--- Inventory ---\n";
        BookNode* current = head;
        while (current != nullptr) {
            cout << current->title << " | price: " << current->price
                 << " | copies: " << current->stock.getCount() << "\n";
            current = current->next;
        }
    }
};

struct QueueNode {
    Customer customer;
    QueueNode* next;
};

class CheckoutQueue {
private:
    QueueNode* front;
    QueueNode* rear;

public:
    CheckoutQueue() { front = nullptr; rear = nullptr; }

    ~CheckoutQueue() {
        while (front != nullptr) {
            QueueNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
    }

    bool isEmpty() { return front == nullptr; }

    bool enqueueCustomer(string name, string wantedBook) {
        QueueNode* newNode = new QueueNode();
        newNode->customer.name = name;
        newNode->customer.wantedBook = wantedBook;
        newNode->next = nullptr;

        if (isEmpty()) {
            front = newNode;
            rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        return true;
    }

    bool dequeueCustomer(Customer& result) {
        if (isEmpty()) {
            return false;
        }
        QueueNode* temp = front;
        result = temp->customer;
        front = front->next;
        delete temp;

        if (front == nullptr) {
            rear = nullptr;
        }
        return true;
    }

    void displayQueue() {
        if (isEmpty()) {
            cout << "\nThe checkout queue is empty.\n";
            return;
        }
        cout << "\n--- Checkout queue ---\n";
        QueueNode* current = front;
        int position = 1;
        while (current != nullptr) {
            cout << position << ". " << current->customer.name
                 << " wants \"" << current->customer.wantedBook << "\"\n";
            current = current->next;
            position++;
        }
    }
};

class StoreSystem {
private:
    Inventory inventory;
    CheckoutQueue checkout;
    int booksSold;
    double totalRevenue;

public:
    StoreSystem() { booksSold = 0; totalRevenue = 0; }

    bool addBookTitle(string title, double price) {
        return inventory.addBookTitle(title, price);
    }

    bool addNewStock(string title, int quantity) {
        if (quantity <= 0) {
            return false;
        }
        BookNode* book = inventory.findBook(title);
        if (book == nullptr) {
            return false;
        }
        for (int i = 0; i < quantity; i++) {
            book->stock.pushCopy();
        }
        return true;
    }

    bool enqueueCustomer(string name, string wantedBook) {
        return checkout.enqueueCustomer(name, wantedBook);
    }

    void processNextCustomer() {
        Customer customer;
        if (!checkout.dequeueCustomer(customer)) {
            cout << "Nobody is waiting in the queue.\n";
            return;
        }

        BookNode* book = inventory.findBook(customer.wantedBook);
        if (book == nullptr) {
            cout << customer.name << " wants \"" << customer.wantedBook
                 << "\" - not available in the store.\n";
            return;
        }

        if (!book->stock.popCopy()) {
            cout << customer.name << " wants \"" << customer.wantedBook
                 << "\" - out of stock.\n";
            return;
        }

        booksSold++;
        totalRevenue = totalRevenue + book->price;
        cout << customer.name << " bought \"" << book->title << "\"\n";
    }

    void displayStoreStatus() {
        inventory.displayInventory();
        checkout.displayQueue();
    }

    void displaySalesSummary() {
        cout << "\n--- Sales summary ---\n";
        cout << "Books sold: " << booksSold << "\n";
        cout << "Total revenue: " << totalRevenue << "\n";
    }
};

int main() {
    StoreSystem store;

    cout << "=== Adding books ===\n";
    store.addBookTitle("Harry Potter", 250);
    store.addBookTitle("1984", 120);
    store.addBookTitle("Clean Code", 300);
    store.addNewStock("Harry Potter", 2);
    store.addNewStock("1984", 1);
    cout << "3 books added.\n";

    cout << "\n=== Special cases ===\n";
    if (!store.addBookTitle("1984", 120)) {
        cout << "Duplicate title rejected: 1984\n";
    }
    if (!store.addNewStock("Harry Potter", 0)) {
        cout << "Zero copies rejected.\n";
    }

    cout << "\n=== Customers join the queue ===\n";
    store.enqueueCustomer("Ali", "Harry Potter");
    store.enqueueCustomer("Mona", "1984");
    store.enqueueCustomer("Omar", "Dune");
    store.enqueueCustomer("Sara", "1984");
    store.enqueueCustomer("Hana", "Clean Code");

    store.displayStoreStatus();

    cout << "\n=== Serving customers ===\n";

    for (int i = 0; i < 6; i++) {
        store.processNextCustomer();
    }

    store.displayStoreStatus();
    store.displaySalesSummary();

    return 0;
}

#include <iostream>
#include <string>
#include <vector>
#include <limits> // Required for numeric_limits

using namespace std;

// --- 1. Base Class (Inheritance & Encapsulation) ---
class Product {
protected:
    // Encapsulation: Attributes are protected for access by derived classes
    string name;
    string category; // e.g., "Cake" or "Chocolate"
    int stock;
    // New Attribute for Base Class
    double price;

public:
    // Constructor 1 (Basic)
    Product(const string& n = "Unknown", const string& cat = "General", int s = 0, double p = 0.0)
        : name(n), category(cat), stock(s), price(p) {}

    // Destructor (Good practice, even if empty)
    virtual ~Product() {}

    // Setter Method (Encapsulation)
    void setStock(int s) {
        if (s >= 0) {
            stock = s;
        } else {
            cout << "Stock cannot be negative." << endl;
        }
    }

    // Getter Method (Encapsulation)
    string getName() const {
        return name;
    }

    string getCategory() const {
        return category;
    }

    int getStock() const {
        return stock;
    }

    double getPrice() const {
        return price;
    }

    // New Method for Base Class (Basic Polymorphism: Overridden in derived classes)
    virtual void displayDetails() const {
        cout << "  Name: " << name << endl;
        cout << "  Category: " << category << endl;
        cout << "  Stock: " << stock << " units" << endl;
        cout << "  Price: RM" << price << endl;
    }

    // Pure virtual function makes Product an Abstract Class (Not strictly required by prompt but good for polymorphism)
    // virtual void processSale(int quantity) = 0; 
};

// --- 2. Derived Class (Inheritance) ---
class Cake : public Product {
private:
    // New Attribute for Cake
    string flavor;

public:
    // Constructor (Calls base class constructor)
    Cake(const string& n, int s, double p, const string& f)
        : Product(n, "Cake", s, p), flavor(f) {}

    // New Method for Cake
    void describeFlavor() const {
        cout << "  Flavor Profile: A sweet and rich " << flavor << " cake." << endl;
    }

    // Getter Method (C)
    string getFlavor() const {
        return flavor;
    }

    // Setter Method (C)
    void setFlavor(const string& f) {
        flavor = f;
    }

    // Basic Polymorphism: Override displayDetails
    void displayDetails() const override {
        cout << "\n--- Cake Product Details ---" << endl;
        Product::displayDetails(); // Call base class method
        describeFlavor(); // Call derived class method
        cout << "----------------------------" << endl;
    }
};

// --- 3. Derived Class (Inheritance) ---
class Chocolate : public Product {
private:
    // New Attribute for Chocolate
    string brand;

public:
    // Constructor (Calls base class constructor)
    Chocolate(const string& n, int s, double p, const string& b)
        : Product(n, "Chocolate", s, p), brand(b) {}

    // New Method for Chocolate
    void checkBrandQuality() const {
        cout << "  Brand Quality: The " << brand << " brand is known for its excellent taste." << endl;
    }

    // Getter Method (C)
    string getBrand() const {
        return brand;
    }

    // Setter Method (C)
    void setBrand(const string& b) {
        brand = b;
    }

    // Basic Polymorphism: Override displayDetails
    void displayDetails() const override {
        cout << "\n--- Chocolate Product Details ---" << endl;
        Product::displayDetails(); // Call base class method
        checkBrandQuality(); // Call derived class method
        cout << "---------------------------------" << endl;
    }
};

// --- 4. Bill Payment Class (for array usage) ---
class BillRecord {
private:
    // Encapsulation
    int billID;
    string itemName;
    int quantitySold;
    double totalAmount;

public:
    // Constructor (B)
    BillRecord(int id = 0, const string& item = "N/A", int qty = 0, double total = 0.0)
        : billID(id), itemName(item), quantitySold(qty), totalAmount(total) {}

    // New Method: Generate Bill Summary (B)
    void printBillSummary() const {
        cout << "  Bill ID: " << billID << " | Item: " << itemName 
             << " | Qty: " << quantitySold << " | Total: RM" << totalAmount << endl;
    }

    // Getter Method (C)
    double getTotalAmount() const {
        return totalAmount;
    }

    // Setter Method (C)
    void setBillID(int id) {
        billID = id;
    }
};


// Global Array for Inventory and Bills
const int MAX_SIZE = 10;
// Array to hold pointers to Product objects (Polymorphism applied here)
Product* inventory[MAX_SIZE] = {nullptr};
int currentItemCount = 0;

// Array to hold BillRecord objects
BillRecord bills[MAX_SIZE];
int currentBillCount = 0;

// Function Prototypes
void showMenu();
void displayAllItems();
void addDetails();
void deleteItem();
void viewSelectedItem();
void clearInputBuffer();


// --- Menu Display Function (Provided in prompt) ---
void showMenu() {
	cout << "\n================================================================" << endl;
	cout << "            Welcome To The Cake & Choc House!          " << endl;
	cout << "================================================================" << endl;
	cout << "1. Menu on Cake & Choc House " << endl; // Display all items
	cout << "2. Add details of item (Cake / Chocolate)" << endl; 
	cout << "3. Delete item details " << endl; 
    cout << "4. (New) List Bill Payment Records " << endl; // Added a function for bill array
	cout << "5. View selected item " << endl; 
	cout << "6. Exit" << endl;
	cout << "----------------------------------------------------------------" << endl;
	cout << "\nEnter your choice: ";
}

// Helper function to clear the input buffer after bad input
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// --- Function 1: Display All Items ---
void displayAllItems() {
    cout << "\n--- Current Inventory List ---" << endl;
    if (currentItemCount == 0) {
        cout << "Inventory is empty." << endl;
        return;
    }

    for (int i = 0; i < currentItemCount; ++i) {
        cout << i + 1 << ". ";
        // Basic Polymorphism: The displayDetails() called here
        // will automatically call the correct one (Cake or Chocolate)
        inventory[i]->displayDetails(); 
    }
    cout << "------------------------------" << endl;
}


// --- Function 2: Add Details of Item ---
void addDetails() {
    if (currentItemCount >= MAX_SIZE) {
        cout << "\n**ERROR**: Inventory is full. Cannot add more items." << endl;
        return;
    }

    int choice, stock;
    double price;
    string name;

    cout << "\n--- Add New Item ---" << endl;
    cout << "1. Add Cake" << endl;
    cout << "2. Add Chocolate" << endl;
    cout << "Enter category choice (1 or 2): ";
    
    if (!(cin >> choice)) {
        cout << "**Invalid input. Please enter a number.**" << endl;
        clearInputBuffer();
        return;
    }
    clearInputBuffer(); // Clear newline after reading choice

    cout << "Enter Item Name: ";
    getline(cin, name);
    cout << "Enter Stock Quantity: ";
    if (!(cin >> stock)) {
        cout << "**Invalid input. Please enter a number for stock.**" << endl;
        clearInputBuffer();
        return;
    }
    cout << "Enter Item Price (RM): ";
    if (!(cin >> price)) {
        cout << "**Invalid input. Please enter a number for price.**" << endl;
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (choice == 1) {
        string flavor;
        cout << "Enter Cake Flavor (e.g., Strawberry, Cheese): ";
        getline(cin, flavor);
        // Create new Cake object and store its pointer in the array
        inventory[currentItemCount] = new Cake(name, stock, price, flavor);

    } else if (choice == 2) {
        string brand;
        cout << "Enter Chocolate Brand (e.g., Cadbury, Ferrero): ";
        getline(cin, brand);
        // Create new Chocolate object and store its pointer in the array
        inventory[currentItemCount] = new Chocolate(name, stock, price, brand);

    } else {
        cout << "**Invalid category choice. Item not added.**" << endl;
        return;
    }
    
    currentItemCount++;
    cout << "\n*** SUCCESS: Item '" << name << "' added to inventory. ***" << endl;
}


// --- Function 3: Delete Item Details ---
void deleteItem() {
    if (currentItemCount == 0) {
        cout << "\nInventory is empty. Nothing to delete." << endl;
        return;
    }

    int indexToDelete;
    cout << "\n--- Delete Item ---" << endl;
    displayAllItems(); // Show current list with index

    cout << "Enter the item number to delete (1 to " << currentItemCount << "): ";
    if (!(cin >> indexToDelete)) {
        cout << "**Invalid input. Please enter a number.**" << endl;
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    // Convert 1-based index to 0-based array index
    int arrayIndex = indexToDelete - 1;

    if (arrayIndex >= 0 && arrayIndex < currentItemCount) {
        string deletedName = inventory[arrayIndex]->getName();
        
        // 1. **Crucial**: Free the memory allocated with 'new'
        delete inventory[arrayIndex]; 

        // 2. Shift all subsequent elements up by one position (deletion logic)
        for (int i = arrayIndex; i < currentItemCount - 1; ++i) {
            inventory[i] = inventory[i + 1];
        }
        
        // 3. Set the last element pointer to null and decrease count
        inventory[currentItemCount - 1] = nullptr;
        currentItemCount--;
        
        cout << "\n*** SUCCESS: Item '" << deletedName << "' deleted. ***" << endl;
    } else {
        cout << "\n**ERROR**: Invalid item number entered." << endl;
    }
}

// --- Function 4: List Bill Payment Records ---
void listBillRecords() {
    cout << "\n--- Bill Payment Records (Max " << MAX_SIZE << ") ---" << endl;
    if (currentBillCount == 0) {
        cout << "No bill records found." << endl;
        return;
    }

    double grandTotal = 0.0;
    for (int i = 0; i < currentBillCount; ++i) {
        cout << i + 1 << ". ";
        bills[i].printBillSummary();
        grandTotal += bills[i].getTotalAmount();
    }
    cout << "-----------------------------------" << endl;
    cout << "Total Revenue from Bills: RM" << grandTotal << endl;
}


// --- Function 5: View Selected Item ---
void viewSelectedItem() {
    if (currentItemCount == 0) {
        cout << "\nInventory is empty. Nothing to view." << endl;
        return;
    }

    int indexToView;
    cout << "\n--- View Selected Item ---" << endl;
    displayAllItems(); // Show current list with index

    cout << "Enter the item number to view (1 to " << currentItemCount << "): ";
    if (!(cin >> indexToView)) {
        cout << "**Invalid input. Please enter a number.**" << endl;
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    
    // Convert 1-based index to 0-based array index
    int arrayIndex = indexToView - 1;

    if (arrayIndex >= 0 && arrayIndex < currentItemCount) {
        // Polymorphism in action again: calls the correct displayDetails()
        inventory[arrayIndex]->displayDetails(); 

        // --- Example of using a Setter/Getter and Bill Array (Added for completeness) ---
        cout << "\n--- Processing a Sample Sale for this Item ---" << endl;
        int qtySold = 1; 
        double itemPrice = inventory[arrayIndex]->getPrice();

        if (inventory[arrayIndex]->getStock() >= qtySold) {
            
            // Example of using Setter (for stock update)
            inventory[arrayIndex]->setStock(inventory[arrayIndex]->getStock() - qtySold);
            cout << "Stock updated. New stock: " << inventory[arrayIndex]->getStock() << endl;

            // Add a record to the Bill Array (D)
            if (currentBillCount < MAX_SIZE) {
                double total = itemPrice * qtySold;
                // Using a Setter from BillRecord
                bills[currentBillCount].setBillID(currentBillCount + 1001); 

                // Direct array assignment
                bills[currentBillCount] = BillRecord(currentBillCount + 1001, 
                                                    inventory[arrayIndex]->getName(), 
                                                    qtySold, 
                                                    total);
                currentBillCount++;
                cout << "Sale of " << qtySold << " unit(s) recorded successfully." << endl;
            } else {
                cout << "**Warning**: Bill payment array is full. Sale recorded, but bill not saved." << endl;
            }
        } else {
            cout << "**Sale Failed**: Insufficient stock." << endl;
        }


    } else {
        cout << "\n**ERROR**: Invalid item number entered." << endl;
    }
}


// --- Main Function (System Loop) ---
int main() {
    int choice = 0;

    // --- Add initial sample data (Good practice for testing) ---
    inventory[currentItemCount++] = new Cake("Strawberry Cake", 5, 25.50, "Strawberry Cream");
    inventory[currentItemCount++] = new Chocolate("Ferrero Rocher", 12, 18.00, "Ferrero");
    inventory[currentItemCount++] = new Cake("Tutty Fruity Cake", 8, 32.90, "Fruity Vanilla");

    do {
        showMenu();

        if (!(cin >> choice)) {
            cout << "\n**Invalid input! Please enter a number.**" << endl;
            clearInputBuffer();
            choice = 0; // Reset choice to loop again
            continue;
        }

        switch (choice) {
            case 1:
                displayAllItems();
                break;
            case 2:
                addDetails();
                break;
            case 3:
                deleteItem();
                break;
            case 4:
                listBillRecords();
                break;
            case 5:
                viewSelectedItem();
                break;
            case 6:
                cout << "\nExiting Cake & Choc House Inventory System. Goodbye!" << endl;
                break;
            default:
                cout << "\n**Invalid choice. Please select from the menu (1-6).**" << endl;
        }
    } while (choice != 6);

    // --- Memory Cleanup ---
    // IMPORTANT: Delete the objects created with 'new' to prevent memory leaks
    for (int i = 0; i < currentItemCount; ++i) {
        delete inventory[i];
        inventory[i] = nullptr; 
    }

    return 0;
}

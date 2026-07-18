#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define BLUE    "\033[96m"
#define CYAN    "\033[36m"

using namespace std;

// Menu.
void printMenu(int x)
{
    cout << BLUE << "\n========== Inventory Management System ==========\n" << RESET;
    cout << "1. Add Product\n";
    cout << "2. Display All Products\n";
    cout << "3. Search Product\n";
    cout << "4. Update Product\n";
    cout << "5. Delete Product\n";
    cout << "6. Save Data to File\n";
    cout << "7. Load Data from File\n";
    cout << "8. Increase Inventory Capacity (Current capacity : " << x << ")\n";
    cout << "9. Sales/Billing Checkout\n";
    cout << "10. Exit\n";
    cout << BLUE << "===================================================\n" << RESET;
}

// Show update options.
void updateMenu()
{
    cout << BLUE << "\nUpdate Options:\n" << RESET;
    cout << "1. Update ID\n";
    cout << "2. Update Name\n";
    cout << "3. Update Category\n";
    cout << "4. Update Quantity\n";
    cout << "5. Update Price\n";
}

// Pause display for better use.
void pauseSystem()
{
    cout << "\nPress Enter to go back to the menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

bool isNumber(string &s)
{
    for (char c : s)
    {
        if (!isdigit(c))
            return false;
    }
    return !s.empty();
}

void emptyState()
{
    cout << BLUE << "\n=== Inventory List ===\n" << RESET;
    cout << left << setw(8) << "ID"
         << setw(20) << "Name"
         << setw(15) << "Category"
         << setw(12) << "Quantity"
         << setw(15) << "Price"
         << "\n";
    cout << BLUE << string(70, '-') << "\n" << RESET;
    cout << string(15, ' ');
    cout << CYAN << "[Warning] Your Inventory is empty!\n" << RESET;
    cout << BLUE << string(70, '-') << "\n" << RESET;
}

class inventory_management;
// Pure Virtual class.
class Inventory
{
public:
    virtual void add_product(int &x, int y) = 0;
    virtual void update_product(inventory_management manager[], int currentProduct) = 0;
    virtual void checkoutProduct(inventory_management manager[], int currentProduct) = 0;
    virtual ~Inventory() {}
};

// Inherited class.
class Item : public Inventory
{
protected:
    int *id, *quantity;
    string *productName, *category;
    double *price;

public:
    // Create a new item with default values.
    Item()
    {
        id = new int(0);
        quantity = new int(0);
        price = new double(0.0);
        productName = new string;
        category = new string;
    }

    // Copy constructor
    Item(const Item &other)
    {
        id = new int(*other.id);
        quantity = new int(*other.quantity);
        price = new double(*other.price);
        productName = new string(*other.productName);
        category = new string(*other.category);
    }

    // Overloaded Assignment Operator
    Item &operator=(const Item &other)
    {
        *id = *other.id;
        *quantity = *other.quantity;
        *price = *other.price;
        *productName = *other.productName;
        *category = *other.category;
        return *this;
    }

    void inputPrice()
    {
        try
        {
            cin >> *price;

            if (*price == 0.0)
                throw string("Are you sure the product price is 0 tk? y or n : ");

            if (*price < 0.0)
                throw *price;

            cout << GREEN << "  [SUCCESS] Price Accepted.\n" << RESET;
        }

        catch (string &st)
        {
            cout << RED << "  [ERROR] " << st << RESET;
            char x;
            cin >> x;
            if (x == 'n')
            {
                cout << "Please re-enter the price : ";
                inputPrice();
            }
            else
                cout << GREEN << "  [SUCCESS] Price Accepted.\n" << RESET;
        }

        catch (double p)
        {
            cout << RED << "  [ERROR] Price cannot be negative. Please re-enter the price: " << RESET;
            inputPrice();
        }
    }

    // Set product values.
    void setId(int i) { *id = i; }
    void setName(string n) { *productName = n; }
    void setCategory(string c) { *category = c; }
    void setQuantity(int q) { *quantity = q; }
    void setPrice(double p) { *price = p; }

    // Get product values.
    int getId() { return *id; }
    string getName() { return *productName; }
    string getCategory() { return *category; }
    int getQuantity() { return *quantity; }
    double getPrice() { return *price; }

    ~Item()
    {
        delete id;
        delete quantity;
        delete price;
        delete productName;
        delete category;
    }
};

// All functionality for inventory management.
class inventory_management : public Item
{
public:
    void add_product(int &x, int y);
    void update_product(inventory_management manager[], int currentProduct);
    void checkoutProduct(inventory_management manager[], int currentProduct);
    void loadData(inventory_management manager[], int &currentProduct, int maxCapacity);

    friend void search_product(inventory_management manager[], int currentProduct);
    friend void delete_product(inventory_management manager[], int &currentProduct);
    friend void displayAll(inventory_management manager[], int currentProduct);
    friend bool checkId(inventory_management manager[], int currentProduct, int id);
    friend void saveData(inventory_management manager[], int currentProduct);

    ~inventory_management() {}
};

int findProduct(inventory_management manager[], int currentProduct, int id)
{
    for (int i = 0; i < currentProduct; i++)
    {
        if (manager[i].getId() == id)
            return i;
    }
    return -1;
}

int findProduct(inventory_management manager[], int currentProduct, const string &name)
{
    for (int i = 0; i < currentProduct; i++)
    {
        if (manager[i].getName() == name)
            return i;
    }
    return -1;
}

int main()
{
    bool isAdmin = false;
    int roleChoice;

    cout << BLUE << "================ USER LOGIN ================\n" << RESET;
    cout << "1. Admin\n";
    cout << "2. Staff\n";
    cout << "Select your role: ";
    cin >> roleChoice;

    if (roleChoice == 1)
    {
        string password;
        cout << "Enter Admin Password: ";
        cin >> password;

        if (password == "admin123")
        {
            isAdmin = true;
            cout << GREEN << "\n  [SUCCESS] Welcome, Admin!\n" << RESET;
        }
        else
        {
            cout << RED << "\n  [ERROR] Wrong password! Logging in as Staff.\n" << RESET;
        }
    }
    else
    {
        cout << "\nWelcome, Staff Member!\n";
    }

    cout << "\nWelcome to the Inventory Management System!\n";
    int maxnumber = 50;

    inventory_management *manager = new inventory_management[maxnumber];
    int currentProduct = 0, check = 1;

    manager->loadData(manager, currentProduct, maxnumber);

    while (check)
    {
        printMenu(maxnumber);
        int choice;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            if (!isAdmin)
            {
                cout << RED << "\n  [ERROR] Access Denied! Only Admins can add products.\n" << RESET;
                pauseSystem();
                break;
            }
            if (currentProduct == maxnumber)
            {
                cout << RED << "\n  [ERROR] Cannot add new product, Inventory is full!\n" << RESET;
                break;
            }
            int tempId;
            cout << "\nEnter Product ID: ";
            cin >> tempId;
            if (checkId(manager, currentProduct, tempId))
            {
                cout << RED << "\n  [ERROR] Product with ID " << tempId << " already exists.\n" << RESET;
            }
            else
            {
                manager[currentProduct].setId(tempId);
                manager[currentProduct].add_product(currentProduct, maxnumber);
                currentProduct++;
            }
            pauseSystem();
            break;
        case 2:
            if (currentProduct == 0)
            {
                emptyState();
                pauseSystem();
                continue;
            }
            displayAll(manager, currentProduct);
            pauseSystem();
            break;
        case 3:
            search_product(manager, currentProduct);
            pauseSystem();
            break;
        case 4:
            if (!isAdmin)
            {
                cout << RED << "\n  [ERROR] Access Denied! Only Admins can update products.\n" << RESET;
                pauseSystem();
                break;
            }
            manager->update_product(manager, currentProduct);
            pauseSystem();
            break;

        case 5:
            if (!isAdmin)
            {
                cout << RED << "\n  [ERROR] Access Denied! Only Admins can delete products.\n" << RESET;
                pauseSystem();
                break;
            }
            delete_product(manager, currentProduct);
            pauseSystem();
            break;

        case 6:
            if (!isAdmin)
            {
                cout << RED << "\n  [ERROR] Access Denied! Only Admins can save files.\n" << RESET;
                pauseSystem();
                break;
            }
            saveData(manager, currentProduct);
            pauseSystem();
            break;
        case 7:
            manager->loadData(manager, currentProduct, maxnumber);
            pauseSystem();
            break;
        case 8:
            if (!isAdmin)
            {
                cout << RED << "\n  [ERROR] Access Denied! Only Admins can change capacity.\n" << RESET;
                pauseSystem();
                break;
            }
            int newMax;
            cout << "\nCurrent maximum capacity is: " << maxnumber << "\n";
            cout << "Enter the new maximum capacity: ";
            cin >> newMax;

            if (newMax <= maxnumber)
            {
                cout << RED << "\n  [ERROR] New capacity must be greater than the current capacity (" << maxnumber << ").\n" << RESET;
            }
            else
            {
                inventory_management *tempManager = new inventory_management[newMax];

                for (int i = 0; i < currentProduct; i++)
                {
                    tempManager[i] = manager[i];
                }

                delete[] manager;

                manager = tempManager;
                maxnumber = newMax;

                cout << GREEN << "\n  [SUCCESS] Inventory capacity successfully increased to " << maxnumber << "!\n" << RESET;
            }
            pauseSystem();
            break;

        case 9:
            manager->checkoutProduct(manager, currentProduct);
            pauseSystem();
            break;

        case 10:
            cout << CYAN << "\n  [REMINDER] Don't forget to save your data (option 6) before you go — unsaved changes will be lost!\n" << RESET;
            cout << "Do you want to save your data now? (y/n): ";
            char saveChoice;
            cin >> saveChoice;
            if (saveChoice == 'y' || saveChoice == 'Y')
            {
                saveData(manager, currentProduct);
            }
            cout << BLUE << "\nExiting Inventory Management System. Goodbye!\n" << RESET;
            check = false;
            break;

        default:
            cout << RED << "\n  [ERROR] Invalid choice. Please select 1-10.\n" << RESET;
        }
    }
    delete[] manager;
    return 0;
}

// Add a new product to the inventory.
void inventory_management::add_product(int &x, int y)
{
    cout << "Enter Product name: ";
    getline(cin >> ws, *productName);
    cout << "Enter Category: ";
    getline(cin >> ws, *category);
    cout << "Enter Quantity: ";
    cin >> *quantity;
    cout << "Enter Unit Price: ";
    inputPrice();

    cout << GREEN << "\n  [SUCCESS] Product added.\n" << RESET;
    if (x == y - 1)
    {
        cout << CYAN << "  [WARNING] Your Inventory is full.\n" << RESET;
    }
}

// Search for a product by name or ID.
void search_product(inventory_management manager[], int currentProduct)
{
    string search;
    cout << "\nEnter the name or ID of the product: ";
    getline(cin >> ws, search);

    int i = isNumber(search) ? findProduct(manager, currentProduct, stoi(search))
                             : findProduct(manager, currentProduct, search);

    if (i != -1)
    {
        cout << BLUE << "\n==============================\n";
        cout << " Product Found\n";
        cout << "------------------------------\n" << RESET;
        cout << " ID       : " << manager[i].getId() << "\n";
        cout << " Name     : " << manager[i].getName() << "\n";
        cout << " Category : " << manager[i].getCategory() << "\n";
        cout << " Quantity : " << manager[i].getQuantity() << "\n";
        cout << " Price    : " << fixed << setprecision(2) << manager[i].getPrice() << "\n";
        cout << BLUE << "==============================\n" << RESET;
        return;
    }

    
    cout << RED << "\n  [ERROR] Product not found.\n" << RESET;
}

// Update an existing product.
void inventory_management::update_product(inventory_management manager[], int currentProduct)
{
    int id;
    cout << "\nEnter the ID of the product you want to update: ";
    cin >> id;

    int index = -1;
    try
    {
        for (int i = 0; i < currentProduct; i++)
        {
            if (manager[i].getId() == id)
            {
                index = i;
                break;
            }
        }
        if (index == -1)
        {
            throw string("  [ERROR] No product found with ID: ");
        }
    }
    catch (string &st)
    {
        cout << RED << "\n"
             << st << id << "\n" << RESET;
        return;
    }

    cout << BLUE << "\n==============================\n";
    cout << " Current Product details\n";
    cout << "------------------------------\n" << RESET;
    cout << " ID       : " << manager[index].getId() << "\n";
    cout << " Name     : " << manager[index].getName() << "\n";
    cout << " Category : " << manager[index].getCategory() << "\n";
    cout << " Quantity : " << manager[index].getQuantity() << "\n";
    cout << " Price    : " << fixed << setprecision(2) << manager[index].getPrice() << "\n";
    cout << BLUE << "==============================\n" << RESET;

    cout << "\nWhat do you want to update?\n";
    updateMenu();
    int choice;
    cout << "Enter choice: ";
    cin >> choice;
    int check = 1;
    string updated;

    switch (choice)
    {
    case 1:
    {
        int a;
        cout << "Enter new ID: ";
        cin >> a;
        if (checkId(manager, currentProduct, a))
        {
            cout << RED << "\n  [ERROR] Product with ID " << a << " already exists.\n" << RESET;
            break;
        }
        manager[index].setId(a);
        updated = "ID";
        break;
    }
    case 2:
    {
        string b;
        cout << "Enter new name: ";
        getline(cin >> ws, b);
        manager[index].setName(b);
        updated = "Name";
        break;
    }
    case 3:
    {
        string c;
        cout << "Enter new category: ";
        getline(cin >> ws, c);
        manager[index].setCategory(c);
        updated = "Category";
        break;
    }
    case 4:
    {
        int d;
        cout << "Enter new quantity: ";
        cin >> d;
        manager[index].setQuantity(d);
        updated = "Quantity";
        break;
    }
    case 5:
        cout << "Enter new price: ";
        manager[index].inputPrice();
        updated = "Price";
        break;
    default:
        cout << RED << "\n  [ERROR] Invalid choice.\n" << RESET;
        check = 0;
    }

    if (check)
    {
        cout << GREEN << "  [SUCCESS] Product " << updated << " updated.\n" << RESET;
    }
}

// Delete a product by ID.
void delete_product(inventory_management manager[], int &currentProduct)
{
    int id;
    cout << "\nEnter the ID of the product you want to delete: ";
    cin >> id;

    int index = -1;
    try
    {
        for (int i = 0; i < currentProduct; i++)
        {
            if (manager[i].getId() == id)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
        {
            throw string("  [ERROR] No product found with ID: ");
        }
    }

    catch (string &st)
    {
        cout << RED << "\n"
             << st << id << "\n" << RESET;
        return;
    }

    for (int i = index; i < currentProduct - 1; i++)
    {
        manager[i] = manager[i + 1];
    }

    currentProduct--;
    cout << GREEN << "\n  [SUCCESS] Product with ID " << id << " deleted successfully.\n" << RESET;

    if (currentProduct == 0)
        cout << CYAN << "   [WARNING] Inventory is now empty.\n" << RESET;
}

// Display all products in the inventory.
void displayAll(inventory_management manager[], int currentProduct)
{
    cout << BLUE << "\n=== Inventory List ===\n" << RESET;
    cout << left << setw(8) << "ID"
         << setw(20) << "Name"
         << setw(15) << "Category"
         << setw(12) << "Quantity"
         << setw(15) << "Price"
         << "\n";
    cout << BLUE << string(70, '-') << "\n" << RESET;

    for (int i = 0; i < currentProduct; i++)
    {
        cout << left << setw(8) << manager[i].getId()
             << setw(20) << manager[i].getName()
             << setw(15) << manager[i].getCategory()
             << setw(12) << manager[i].getQuantity()
             << setw(15) << fixed << setprecision(2) << manager[i].getPrice()
             << "\n";
        if (manager[i].getQuantity() == 0)
        {
            cout << RED << "   -> [OUT OF STOCK] This product is empty! Please reorder immediately.\n" << RESET;
        }
        else if (manager[i].getQuantity() <= 3)
        {
            cout << CYAN << "   -> [CRITICAL] Only " << manager[i].getQuantity() << " left! Reorder soon to avoid running out.\n" << RESET;
        }
    }
}

// Check whether a product ID already exists.
bool checkId(inventory_management manager[], int currentProduct, int id)
{
    for (int i = 0; i < currentProduct; i++)
    {
        if (manager[i].getId() == id)
            return true;
    }
    return false;
}

// Save inventory data to a file.
void saveData(inventory_management manager[], int currentProduct)
{
    ofstream file("Inventory.txt");
    if (!file)
    {
        cout << RED << "\n  [ERROR] Cannot open Inventory.txt for writing.\n" << RESET;
        return;
    }

    file << currentProduct << "\n";

    for (int x = 0; x < currentProduct; x++)
    {
        file << manager[x].getId() << "\n"
             << manager[x].getName() << "\n"
             << manager[x].getCategory() << "\n"
             << manager[x].getQuantity() << "\n"
             << manager[x].getPrice() << "\n";
    }

    file.close();
    cout << GREEN << "\n  [SUCCESS] All products saved to \"Inventory.txt\" successfully!\n" << RESET;
}

// Load and display saved inventory data.
void inventory_management::loadData(inventory_management manager[], int &currentProduct, int maxCapacity)
{
    ifstream file("Inventory.txt");
    if (!file)
    {
        currentProduct = 0;
        cout << CYAN << "\n  [INFO] No previous inventory file found. Starting with a fresh, empty inventory.\n" << RESET;
        return;
    }

    int count = 0;
    if (!(file >> count))
    {
        cout << RED << "\n  [ERROR] We couldn't read your saved inventory file — it may be empty or corrupted.\n" << RESET;
        file.close();
        currentProduct = 0;
        return;
    }

    if (count > maxCapacity)
    {
        cout << RED << "\n  [ERROR] Your saved file has " << count << " products, but your inventory can only hold "
             << maxCapacity << " right now.\n" << RESET;
        cout << CYAN << "  [TIP] Increase your inventory capacity (option 8) to at least " << count
             << ", then try loading again.\n" << RESET;
        file.close();
        return;
    }

    currentProduct = 0;
    for (int i = 0; i < count; i++)
    {
        int tempId, tempQty;
        string tempName, tempCat;
        double tempPrice;

        if (file >> tempId)
        {
            file.ignore();

            if (getline(file, tempName) && getline(file, tempCat) && (file >> tempQty >> tempPrice))
            {
                manager[i].setId(tempId);
                manager[i].setName(tempName);
                manager[i].setCategory(tempCat);
                manager[i].setQuantity(tempQty);
                manager[i].setPrice(tempPrice);
                currentProduct++;
            }
            else
            {
                cout << RED << "\n  [ERROR] Your saved file looks damaged around product #" << (i + 1)
                     << ", so we stopped loading there to be safe.\n" << RESET;
                cout << CYAN << "  [INFO] Successfully restored the " << currentProduct
                     << " product(s) that loaded correctly before the error.\n" << RESET;
                break;
            }
        }
    }

    file.close();
    if (currentProduct > 0 && currentProduct == count)
    {
        cout << GREEN << "\n  [SUCCESS] Total " << currentProduct
             << " product(s) from your last session were restored.\n" << RESET;
    }
    else if (currentProduct == 0 && count > 0)
    {
        cout << CYAN << "\n  [WARNING] Your saved file exists but no products could be loaded from it.\n" << RESET;
    }
}

// Sales and Billing Checkout
void inventory_management::checkoutProduct(inventory_management manager[], int currentProduct)
{
    if (currentProduct == 0)
    {
        cout << RED << "\n  [ERROR] Inventory is empty. No items available for purchase.\n" << RESET;
        return;
    }

    int id;
    cout << BLUE << "\n================ BILLING & CHECKOUT ================\n" << RESET;
    cout << "Enter Product ID to purchase: ";
    cin >> id;

    int index = findProduct(manager, currentProduct, id);

    if (index == -1)
    {
        cout << RED << "\n  [ERROR] Product with ID " << id << " not found.\n" << RESET;
        return;
    }

    string name = manager[index].getName();
    int availableQty = manager[index].getQuantity();
    double price = manager[index].getPrice();

    cout << BLUE << "\n--- Selected Product details ---\n" << RESET;
    cout << " Name            : " << name << "\n";
    cout << " Price per Unit  : " << fixed << setprecision(2) << price << " tk\n";
    cout << " Available Stock : " << availableQty << " units\n";
    cout << BLUE << "---------------------------------\n" << RESET;

    if (availableQty == 0)
    {
        cout << RED << "\n  [ERROR] This product is out of stock!\n" << RESET;
        return;
    }

    int buyQty;
    cout << "Enter Quantity to purchase: ";
    cin >> buyQty;

    if (buyQty <= 0)
    {
        cout << RED << "\n  [ERROR] Invalid purchase quantity.\n" << RESET;
        return;
    }

    if (buyQty > availableQty)
    {
        cout << RED << "\n  [ERROR] Not enough stock! Only " << availableQty << " units available.\n" << RESET;
        return;
    }

    double totalBill = buyQty * price;

    manager[index].setQuantity(availableQty - buyQty);

    cout << BLUE << "\n============================================\n";
    cout << "               SALES RECEIPT                \n";
    cout << "============================================\n" << RESET;
    cout << " Product Name    : " << name << "\n";
    cout << " Unit Price      : " << fixed << setprecision(2) << price << " tk\n";
    cout << " Quantity Bought : " << buyQty << "\n";
    cout << BLUE << "--------------------------------------------\n" << RESET;
    cout << " Total Bill      : " << fixed << setprecision(2) << totalBill << " tk\n";
    cout << BLUE << "============================================\n" << RESET;
    cout << GREEN << "  [SUCCESS] Transaction complete!\n" << RESET;
}

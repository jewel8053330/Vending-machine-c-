#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <map>

using namespace std;

// Class to represent an Item in the Vending Machine
class Item {
public:
    string name;
    double price;
    int stock;
    string category;

    // Constructor to initialize item name, price, stock, and category
    Item(string n, double p, int s, string cat) : name(n), price(p), stock(s), category(cat) {}
};

// Class to represent the Vending Machine
class VendingMachine {
private:
    vector<Item> items; // List of all items in the machine

public:
    // Constructor to initialize the items in the machine
    VendingMachine() {
        // Soft drinks
        items.push_back(Item("Coke", 1.50, 10, "Soft Drinks"));
        items.push_back(Item("Pepsi", 1.40, 8, "Soft Drinks"));
        items.push_back(Item("Tango", 1.30, 7, "Soft Drinks"));

        // Hot drinks
        items.push_back(Item("Tea", 1.00, 5, "Hot Drinks"));
        items.push_back(Item("Coffee", 2.00, 6, "Hot Drinks"));
        items.push_back(Item("Hot Chocolate", 1.80, 4, "Hot Drinks"));

        // Snacks
        items.push_back(Item("Kit Kat", 1.20, 15, "Snacks"));
        items.push_back(Item("Mars Bar", 1.10, 12, "Snacks"));
        items.push_back(Item("Munchies", 1.50, 10, "Snacks"));
    }

    // Display the main menu (category selection)
    void showMainMenu() {
        cout << "Welcome to the Vending Machine!" << endl;
        cout << "Please select a category:" << endl;
        cout << "1. Soft Drinks" << endl;
        cout << "2. Hot Drinks" << endl;
        cout << "3. Snacks" << endl;
        cout << "4. Exit" << endl;
    }

    // Show items based on selected category
    void showCategoryMenu(string category) {
        cout << "\n-- " << category << " --" << endl;
        int itemNumber = 1;
        for (const auto& item : items) {
            if (item.category == category) {
                cout << itemNumber++ << ". " << item.name << " - £" << fixed << setprecision(2) << item.price 
                     << " (Stock: " << item.stock << ")" << endl;
            }
        }
    }

    // Handle category selection and item selection
    void selectCategory() {
        int choice;
        string category;
        
        showMainMenu();
        cout << "Enter your choice (1-4): ";
        cin >> choice;

        // Check if the user wants to exit
        if (choice == 4) {
            cout << "Thank you for using the vending machine!" << endl;
            exit(0);
        }

        // Set the category based on the user's choice
        switch(choice) {
            case 1:
                category = "Soft Drinks";
                break;
            case 2:
                category = "Hot Drinks";
                break;
            case 3:
                category = "Snacks";
                break;
            default:
                cout << "Invalid selection, returning to main menu." << endl;
                return;
        }

        // Show the category menu
        showCategoryMenu(category);

        // Allow user to select an item within the category
        selectItem(category);
    }

    // Handle item selection and money input
    void selectItem(string category) {
        int choice;
        double moneyInserted;

        cout << "\nEnter the number of the item you want to buy (0 to return to main menu): ";
        cin >> choice;

        // If user enters 0, return to the main menu
        if (choice == 0) {
            return;
        }

        // Validate the choice and ensure it belongs to the correct category
        int itemIndex = 1;
        Item* selectedItem = nullptr;
        for (auto& item : items) {
            if (item.category == category && itemIndex++ == choice) {
                selectedItem = &item;
                break;
            }
        }

        if (selectedItem == nullptr) {
            cout << "Invalid selection. Returning to category menu." << endl;
            return;
        }

        // Check stock availability
        if (selectedItem->stock == 0) {
            cout << "Sorry, this item is out of stock." << endl;
            return;
        }

        cout << "You selected: " << selectedItem->name << " costing £" << fixed << setprecision(2) << selectedItem->price << endl;
        cout << "Please enter the amount of money you are inserting: £";
        cin >> moneyInserted;

        // Check if enough money is inserted
        if (moneyInserted < selectedItem->price) {
            cout << "Insufficient funds. Please try again." << endl;
            return;
        }

        double change = moneyInserted - selectedItem->price;
        selectedItem->stock--;  // Reduce stock by 1
        cout << "Item dispensed: " << selectedItem->name << endl;
        cout << "Your change: £" << fixed << setprecision(2) << change << endl;

        // Suggest complementary items (for example, coffee and biscuits)
        suggestItems(*selectedItem);
    }

    // Suggest complementary items based on the selected item
    void suggestItems(const Item& selectedItem) {
        if (selectedItem.name == "Coffee") {
            cout << "\nSuggested item: Biscuits!" << endl;
        }
    }
};

int main() {
    VendingMachine vm;

    // Main loop
    while (true) {
        vm.selectCategory(); // Start by selecting category
    }

    return 0;
}

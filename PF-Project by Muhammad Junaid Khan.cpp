#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
using namespace std;

// I am using arrays and simple file handling in this project.
// This project is an Inventory Management System with:
// - Stock Management
// - point of Sale
// - Warehouse View
// - Search products
// -invoce History

// Constants for array sizes
const int MAX_PRODUCTS  = 100;
const int MAX_INVOICES  = 100;

// Arrays to store product data
string productNames[MAX_PRODUCTS];
int    productIDs[MAX_PRODUCTS];
float  productPrices[MAX_PRODUCTS];
int    productQuantities[MAX_PRODUCTS];
int    productCount = 0;    

// Arrays to store invoice data
int    invoiceIDs[MAX_INVOICES];      
string invoiceProducts[MAX_INVOICES];
int    invoiceQuantities[MAX_INVOICES];
float  invoiceTotals[MAX_INVOICES];
int    invoiceCount = 0;      

// Function declarations
void showMainMenu();
void stockManagementMenu();
void addProduct();
void viewProducts();
void updateStock();
void deleteProduct();
void searchProducts();
void warehouseView();
void pointOfSale();
void invoiceHistory();

// File handling functions
void loadProductsFromFile();
void saveProductsToFile();
void loadInvoicesFromFile();
void saveInvoicesToFile();

// Clear screen function
void clearScreen();

// Main function
int main() {
    int choice;

    // Load data from files 
    loadProductsFromFile();
    loadInvoicesFromFile();
    
    do {
        clearScreen();
        showMainMenu();
        cout << "Enter your choice (1-6): ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                stockManagementMenu();
                break;
            case 2:
                pointOfSale();
                break;
            case 3:
                warehouseView();
                break;
            case 4:
                searchProducts();
                break;
            case 5:
                invoiceHistory();
                break;
            case 6:
                cout << endl << "Thank you for using the Inventory Management System. Goodbye!" << endl;
                break;
            default:
                cout << endl << "Invalid choice! Please select a number from 1 to 6." << endl;
        }
        
        if (choice != 6) {
            cout << endl << "Press Enter to continue...";
            cin.ignore();
            cin.get();
        }
        
    } while(choice != 6);

    // Save data before exiting
    saveProductsToFile();
    saveInvoicesToFile();
    
    return 0;
}
void showMainMenu() {
    cout << endl;
    cout << "=========================================" << endl;
    cout << "         INVENTORY MANAGEMENT SYSTEM     " << endl;
    cout << "=========================================" << endl;
    cout << "1. Stock Management" << endl;
    cout << "2. Point of Sale" << endl;
    cout << "3. Warehouse View" << endl;
    cout << "4. Search Products" << endl;
    cout << "5. Invoice History" << endl;
    cout << "6. Exit" << endl;
    cout << "=========================================" << endl;
}

// Stock Management Menu
void stockManagementMenu() {
    int choice;
    
    do {
        clearScreen();
        cout << endl << "--- STOCK MANAGEMENT ---" << endl;
        cout << "1. Add New Product" << endl;
        cout << "2. View All Products" << endl;
        cout << "3. Update Stock" << endl;
        cout << "4. Delete Product" << endl;
        cout << "5. Back to Main Menu" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                addProduct();
                break;
            case 2:
                viewProducts();
                break;
            case 3:
                updateStock();
                break;
            case 4:
                deleteProduct();
                break;
            case 5:
                cout << endl << "Returning to main menu..." << endl;
                break;
            default:
                cout << endl << "Invalid choice! Please try again." << endl;
        }
        
        if (choice != 5) {
            cout << endl << "Press Enter to continue...";
            cin.ignore();
            cin.get();
        }
        
    } while(choice != 5);
}

// Add a new product
void addProduct() {
    if(productCount >= MAX_PRODUCTS) {
        cout << endl << "Inventory is full! Cannot add more products." << endl;
        return;
    }
    cout << endl << "--- ADD NEW PRODUCT ---" << endl;
    int newID;
    bool idExists;
    do {
        cout << "Enter Product ID (integer): ";
        cin >> newID;

        idExists = false;
        for (int i = 0; i < productCount; i++) {
            if (productIDs[i] == newID) {
                idExists = true;
                cout << "This Product ID already exists. Please enter a different ID." << endl;
                break;
            }
        }
    } while (idExists);

    productIDs[productCount] = newID;
    
    cout << "Enter Product Name: ";
    cin.ignore();  
    getline(cin, productNames[productCount]);
    
    cout << "Enter Price: ";
    cin >> productPrices[productCount];
    
    cout << "Enter Quantity: ";
    cin >> productQuantities[productCount];
    
    productCount++;
    
    cout << endl << "Product added successfully!" << endl;
    saveProductsToFile();
}

// View all products
void viewProducts() {
    if(productCount == 0) {
        cout << endl << "No products in inventory!" << endl;
        return;
    }
    
    cout << endl << "--- ALL PRODUCTS ---" << endl;
    cout << "ID\tName\t\tPrice\tQuantity" << endl;
    cout << "----------------------------------------" << endl;
    
    for(int i = 0; i < productCount; i++) {
        cout << productIDs[i] << "\t";
        cout << productNames[i] << "\t\t";
        cout << productPrices[i] << "\t";
        cout << productQuantities[i] << endl;
    }
}

// Update stock quantity
void updateStock() {
    if(productCount == 0) {
        cout << endl << "No products in inventory!" << endl;
        return;
    }
    
    int id, choice;
    bool found = false;
    
    cout << endl << "--- UPDATE STOCK ---" << endl;
    cout << "Enter Product ID: ";
    cin >> id;
    
    for(int i = 0; i < productCount; i++) {
        if(productIDs[i] == id) {
            found = true;
            
            cout << endl << "Product: " << productNames[i] << endl;
            cout << "Current Quantity: " << productQuantities[i] << endl;
            cout << endl << "1. Add Stock" << endl;
            cout << "2. Reduce Stock" << endl;
            cout << "Enter choice: ";
            cin >> choice;
            
            if(choice == 1) {
                int addQty;
                cout << "Enter quantity to add: ";
                cin >> addQty;
                if (addQty <= 0) {
                    cout << endl << "Quantity must be positive." << endl;
                } else {
                    productQuantities[i] += addQty;
                    cout << endl << "Stock updated! New quantity: " << productQuantities[i] << endl;
                    saveProductsToFile();
                }
            }
            else if(choice == 2) {
                int reduceQty;
                cout << "Enter quantity to reduce: ";
                cin >> reduceQty;
                
                if(reduceQty <= 0) {
                    cout << endl << "Quantity must be positive." << endl;
                }
                else if(reduceQty > productQuantities[i]) {
                    cout << endl << "Error: Cannot reduce more than available stock!" << endl;
                }
                else {
                    productQuantities[i] -= reduceQty;
                    cout << endl << "Stock updated! New quantity: " << productQuantities[i] << endl;
                    saveProductsToFile();
                }
            }
            else {
                cout << endl << "Invalid choice!" << endl;
            }
            break;
        }
    }
    
    if(!found) {
        cout << endl << "Product ID not found!" << endl;
    }
}

// Delete a product
void deleteProduct() {
    if(productCount == 0) {
        cout << endl << "No products in inventory!" << endl;
        return;
    }
    
    int id;
    bool found = false;
    
    cout << endl << "--- DELETE PRODUCT ---" << endl;
    cout << "Enter Product ID to delete: ";
    cin >> id;
    
    for(int i = 0; i < productCount; i++) {
        if(productIDs[i] == id) {
            found = true;
            
            cout << endl << "Product: " << productNames[i] << endl;
            cout << "Are you sure you want to delete this product? (1 = Yes, 0 = No): ";
            int confirm;
            cin >> confirm;
            
            if(confirm == 1) {
                // shift all elements left
                for(int j = i; j < productCount - 1; j++) {
                    productIDs[j]        = productIDs[j + 1];
                    productNames[j]      = productNames[j + 1];
                    productPrices[j]     = productPrices[j + 1];
                    productQuantities[j] = productQuantities[j + 1];
                }
                productCount--;
                cout << endl << "Product deleted successfully!" << endl;
                saveProductsToFile();
            }
            else {
                cout << endl << "Deletion cancelled." << endl;
            }
            break;
        }
    }
    
    if(!found) {
        cout << endl << "Product ID not found!" << endl;
    }
}

// Search for products
void searchProducts() {
    if(productCount == 0) {
        cout << endl << "No products in inventory!" << endl;
        return;
    }
    
    int choice;
    cout << endl << "--- SEARCH PRODUCTS ---" << endl;
    cout << "1. Search by ID" << endl;
    cout << "2. Search by Name" << endl;
    cout << "Enter choice: ";
    cin >> choice;
    
    if(choice == 1) {
        int id;
        bool found = false;
        
        cout << "Enter Product ID: ";
        cin >> id;
        
        for(int i = 0; i < productCount; i++) {
            if(productIDs[i] == id) {
                found = true;
                cout << endl << "--- PRODUCT FOUND ---" << endl;
                cout << "ID: " << productIDs[i] << endl;
                cout << "Name: " << productNames[i] << endl;
                cout << "Price: " << productPrices[i] << endl;
                cout << "Quantity: " << productQuantities[i] << endl;
                break;
            }
        }
        
        if(!found) {
            cout << endl << "Product not found!" << endl;
        }
    }
    else if(choice == 2) {
        string name;
        bool found = false;
        
        cout << "Enter part or full Product Name: ";
        cin.ignore();
        getline(cin, name);
        
        cout << endl << "--- SEARCH RESULTS ---" << endl;
        
        for(int i = 0; i < productCount; i++) {
            if(productNames[i].find(name) != string::npos) {
                found = true;
                cout << "ID: " << productIDs[i];
                cout << " | Name: " << productNames[i];
                cout << " | Price: " << productPrices[i];
                cout << " | Qty: " << productQuantities[i] << endl;
            }
        }
        
        if(!found) {
            cout << endl << "No products matched your search." << endl;
        }
    }
    else {
        cout << endl << "Invalid choice!" << endl;
    }
}

// Warehouse overview
void warehouseView() {
    if(productCount == 0) {
        cout << endl << "No products in inventory!" << endl;
        return;
    }
    
    float totalValue = 0;
    int lowStockCount = 0;
    
    cout << endl << "=========================================" << endl;
    cout << "            WAREHOUSE INVENTORY          " << endl;
    cout << "=========================================" << endl;
    cout << "ID\tName\t\tPrice\tQty\tValue" << endl;
    cout << "----------------------------------------" << endl;
    
    for(int i = 0; i < productCount; i++) {
        float value = productPrices[i] * productQuantities[i];
        totalValue += value;
        
        cout << productIDs[i] << "\t";
        cout << productNames[i] << "\t\t";
        cout << productPrices[i] << "\t";
        cout << productQuantities[i] << "\t";
        cout << value << endl;
        
        if(productQuantities[i] < 5) {
            lowStockCount++;
        }
    }
    
    cout << "=========================================" << endl;
    cout << "Total Products: "         << productCount  << endl;
    cout << "Total Inventory Value: " << totalValue   << endl;
    cout << "Low Stock Items (<5): "  << lowStockCount << endl;
    cout << "=========================================" << endl;
}
// Point of Sale
void pointOfSale() {
    if(productCount == 0) {
        cout << endl << "No products available to sell!" << endl;
        return;
    }
    int id, qty;
    bool found = false;

    cout << endl << "=========================================" << endl;
    cout << "               POINT OF SALE             " << endl;
    cout << "=========================================" << endl;
    
    cout << "Enter Product ID to sell: ";
    cin >> id;
    
    for(int i = 0; i < productCount; i++) {
        if(productIDs[i] == id) {
            found = true;
            
            cout << endl << "Product: " << productNames[i] << endl;
            cout << "Price per unit: " << productPrices[i] << endl;
            cout << "Available Quantity: " << productQuantities[i] << endl;
            
            cout << endl << "Enter quantity to sell: ";
            cin >> qty;
            
            if(qty > productQuantities[i]) {
                cout << endl << "Error: Not enough stock available!" << endl;
                cout << "Available: " << productQuantities[i] << endl;
                return;
            }
            
            if(qty <= 0) {
                cout << endl << "Error: Quantity must be positive!" << endl;
                return;
            }
            
            float total = productPrices[i] * qty;
            
            cout << endl << "=========================================" << endl;
            cout << "                  INVOICE                " << endl;
            cout << "=========================================" << endl;
            cout << "Product ID:      " << productIDs[i]    << endl;
            cout << "Product Name:    " << productNames[i]  << endl;
            cout << "Price per unit:  " << productPrices[i] << endl;
            cout << "Quantity:        " << qty              << endl;
            cout << "----------------------------------------" << endl;
            cout << "TOTAL AMOUNT:    " << total            << endl;
            cout << "=========================================" << endl;
            
            cout << endl << "Confirm sale? (1 = Yes, 0 = No): ";
            int confirm;
            cin >> confirm;
            
            if(confirm == 1) {
                productQuantities[i] -= qty;
                    if (invoiceCount < MAX_INVOICES) {
                    invoiceIDs[invoiceCount]        = id;
                    invoiceProducts[invoiceCount]   = productNames[i];
                    invoiceQuantities[invoiceCount] = qty;
                    invoiceTotals[invoiceCount]     = total;
                    invoiceCount++;
                    saveProductsToFile();
                    saveInvoicesToFile();
                } else {
                    cout << endl << "Invoices are full. Sale completed but not saved in history." << endl;
                    saveProductsToFile();
                }
                cout << endl << "*** SALE COMPLETED SUCCESSFULLY! ***" << endl;
                cout << "Remaining stock: " << productQuantities[i] << endl;
            }
            else {
                cout << endl << "Sale cancelled." << endl;
            }
            break;
        }
    }
    if(!found) {
        cout << endl << "Product ID not found!" << endl;
    }
}

// View invoice history
void invoiceHistory() {
    if(invoiceCount == 0) {
        cout << endl << "No invoices found!" << endl;
        return;
    }
    cout << endl << "=========================================" << endl;
    cout << "              INVOICE HISTORY            " << endl;
    cout << "=========================================" << endl;
    cout << "No.\tProduct\t\tQty\tTotal" << endl;
    cout << "----------------------------------------" << endl;
    
    for(int i = 0; i < invoiceCount; i++) {
        cout << (i+1) << "\t";
        cout << invoiceProducts[i] << "\t\t";
        cout << invoiceQuantities[i] << "\t";
        cout << invoiceTotals[i] << endl;
    }
    
    cout << "=========================================" << endl;
    cout << "Total Sales (invoices): " << invoiceCount << endl;
    
    float totalRevenue = 0;
    for(int i = 0; i < invoiceCount; i++) {
        totalRevenue += invoiceTotals[i];
    }
    cout << "Total Revenue: " << totalRevenue << endl;
    cout << "=========================================" << endl;
}

// Save products to file
void saveProductsToFile() {
    ofstream out("products.txt");
    if (!out) {
        return;
    }
    out << productCount << endl;
    for (int i = 0; i < productCount; i++) {
        out << productIDs[i]        << endl;
        out << productNames[i]      << endl;
        out << productPrices[i]     << endl;
        out << productQuantities[i] << endl;
    }
    out.close();
}
// Load products from file
void loadProductsFromFile() {
    ifstream in("products.txt");
    if (!in) {
        return;
    }

    in >> productCount;
    in.ignore();
    
    for(int i = 0; i < productCount; i++) {
        in >> productIDs[i];
        in.ignore(); 
        getline(in, productNames[i]); 
        in >> productPrices[i];
        in >> productQuantities[i];
        in.ignore();
    }
    in.close();
}
// Save invoices to file
void saveInvoicesToFile() {
    ofstream out("invoices.txt");
    if (!out) {
        return;
    }

    out << invoiceCount << endl;
    for (int i = 0; i < invoiceCount; i++) {
        out << invoiceIDs[i]         << endl;
        out << invoiceProducts[i]    << endl;
        out << invoiceQuantities[i]  << endl;
        out << invoiceTotals[i]      << endl;
    }
    out.close();
}
// Load invoices from file
void loadInvoicesFromFile() {
    ifstream in("invoices.txt");
    if (!in) {
        return;
    }
    
    in >> invoiceCount;
    in.ignore();
    
    for(int i = 0; i < invoiceCount; i++) {
        in >> invoiceIDs[i];
        in.ignore();
        getline(in, invoiceProducts[i]);
        in >> invoiceQuantities[i];
        in >> invoiceTotals[i];
        in.ignore(); 
    }
    in.close();
}
// function to clear console screen
void clearScreen() {
    system("cls");
}
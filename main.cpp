#include <iostream>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <string>
#include <algorithm>
#include <chrono>
#include <random>
#include <iomanip>
#include <cmath>
#include <cstdio>

using namespace std;
using namespace chrono;

// ---------- PRODUCT STRUCTURE ----------

struct Product {
    string id;
    string name;
    string category;
    double price = 0;
    int quantity = -1;
    string rating;

};

vector<Product> inventory;
unordered_map<string, int> productMap;

// ---------- CSV FILE HANDLING ----------

bool readCSV(ifstream& file, vector<string>& fields) {
    fields.clear();
    string field;
    bool quoted = false;
    char c;

    while (file.get(c)) {
        if (c == '"') {
            if (quoted && file.peek() == '"') {
                file.get(c);
                field += '"';
            } else {
                quoted = !quoted;
            }
        } else if (c == ',' && !quoted) {
            fields.push_back(field);
            field.clear();
        } else if (c == '\n' && !quoted) {
            fields.push_back(field);
            return true;
        } else if (c != '\r') {
            field += c;
        }
    }

    if (!field.empty() || !fields.empty()) {
        fields.push_back(field);
        return true;
    }
    return false;
}

void loadProducts(string filename) {
    cout<<"Loading products. Please wait..."<<endl;
    ifstream file(filename);
    if (!file) {
        cout << "Could not open dataset.\n";
        return;
    }

    vector<string> row;
    if (!readCSV(file, row)) return;

    unordered_map<string, int> columns;
    for (int i = 0; i < row.size(); i++)
        columns[row[i]] = i;

    if (!columns.count("id") || !columns.count("name") ||
        !columns.count("price") || !columns.count("category")) {
        cout << "Incorrect CSV columns.\n";
        return;
    }

    int id = columns["id"], name = columns["name"];
    int price = columns["price"], category = columns["category"];

    inventory.clear();
    productMap.clear();
    inventory.reserve(1500000);
    productMap.reserve(1500000);

    while (readCSV(file, row)) {
        if (row.size() <= max({id, name, price, category}))
            continue;

        try {
            Product p;
            p.id = row[id];
            p.name = row[name];
            p.category = row[category];
            p.price = stod(row[price]);
            p.quantity = stoi(row[columns["quantity"]]);

            if (columns.count("rating") && columns["rating"] < row.size())
    p.rating = row[columns["rating"]];

            if (p.id.empty() || p.name.empty() ||
                productMap.count(p.id) ||
                !isfinite(p.price) || p.price < 0)
                continue;

            productMap[p.id] = inventory.size();
            inventory.push_back(p);
        } catch (...) {
            continue;
        }
    }
    cout << inventory.size() << " products loaded successfully.\n";
}

// ---------- DISPLAY PRODUCTS ----------

void displayProduct(const Product& p) {
    cout << "\nID: " << p.id
         << "\nName: " << p.name
         << "\nCategory: " << p.category
         << "\nPrice: $" << p.price
         << "\nQuantity: "
         << (p.quantity == -1 ? "Unknown" : to_string(p.quantity))
         << "\n------------------------\n";
}

void displayProducts(const vector<Product>& products) {
    for (int i = 0; i < products.size() && i < 10; i++)
        displayProduct(products[i]);
}

// ---------- INVENTORY MANAGEMENT ----------

string escapeCSV(const string& value) {
    string result = "\"";

    for (char c : value) {
        if (c == '"')
            result += '"';

        result += c;
    }

    return result + "\"";
}

bool saveProducts() {
    ofstream file("products_temp.csv");

    if (!file)
        return false;

    file << "id,name,category,price,quantity,rating\n";
    file << setprecision(17);

    for (const Product& p : inventory) {
        file << escapeCSV(p.id) << ","
             << escapeCSV(p.name) << ","
             << escapeCSV(p.category) << ","
             << p.price << ","
             << p.quantity << ","
             << escapeCSV(p.rating) << "\n";
    }

    file.close();

    if (!file)
        return false;

    if (rename("products_temp.csv", "products.csv") != 0)
        return false;

    return true;
}

void addProduct() {
    Product p;
    cout << "Enter ID: ";
    cin >> p.id;

    if (productMap.count(p.id)) {
        cout << "Product already exists.\n";
        return;
    }

    cout << "Enter name: ";
    getline(cin >> ws, p.name);
    cout << "Enter category: ";
    getline(cin >> ws, p.category);
    cout << "Enter price: ";
    cin >> p.price;
    cout << "Enter quantity: ";
    cin >> p.quantity;

    if (!cin || !isfinite(p.price) || p.price < 0 || p.quantity < 0)
        return;

    productMap[p.id] = inventory.size();
    inventory.push_back(p);
    if (saveProducts())
    cout << "Product added and saved.\n";
else
    cout << "Product added in memory, but saving failed.\n";
}


void updateProduct() {
    string id;
    int choice;

    cout << "Enter product ID: ";
    cin >> id;

    if (!productMap.count(id)) {
        cout << "Product not found.\n";
        return;
    }

    int index = productMap[id];

    cout << "\nCurrent product details:\n";
    displayProduct(inventory[index]);

    cout << "\nWhat do you want to update?\n";
    cout << "1. Price\n";
    cout << "2. Quantity\n";
    cout << "Choose: ";
    cin >> choice;

    if (choice == 1) {
        double price;
        cout << "Enter new price: ";
        cin >> price;

        if (!cin || !isfinite(price) || price < 0) {
            cout << "Invalid price.\n";
            return;
        }

        inventory[index].price = price;
    }
    else if (choice == 2) {
        int quantity;
        cout << "Enter new quantity: ";
        cin >> quantity;

        if (!cin || quantity < 0) {
            cout << "Invalid quantity.\n";
            return;
        }

        inventory[index].quantity = quantity;
    }
    else {
        cout << "Invalid option.\n";
        return;
    }

    cif (saveProducts())
    cout << "\nProduct updated and saved successfully.\n";
else
    cout << "\nProduct updated in memory, but saving failed.\n";
    cout << "Please check the updated details:\n";
    displayProduct(inventory[index]);
}

void deleteProduct() {
    string id;
    cout << "Enter product ID: ";
    cin >> id;

    if (!productMap.count(id)) {
        cout << "Product not found.\n";
        return;
    }

    int index = productMap[id];
    inventory[index] = inventory.back();
    productMap[inventory[index].id] = index;
    inventory.pop_back();
    productMap.erase(id);
    if (saveProducts())
    cout << "Product deleted and saved.\n";
else
    cout << "Product deleted in memory, but saving failed.\n";
}

// ---------- SEARCHING ALGORITHMS ----------

// Linear Search: O(n)
int linearSearch(const vector<Product>& products, const string& id) {
    for (int i = 0; i < products.size(); i++) {
        if (products[i].id == id)
            return i;
    }
    return -1;
}

// Binary Search: O(log n)
int binarySearch(const vector<Product>& products, const string& id) {
    int left = 0, right = (int)products.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (products[mid].id == id)
            return mid;
        else if (products[mid].id < id)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

// Hash Search: Average O(1)
int hashSearch(const unordered_map<string, int>& table, const string& id) {
    auto it = table.find(id);
    return it == table.end() ? -1 : it->second;
}

bool compareID(const Product& a, const Product& b) {
    return a.id < b.id;
}

bool comparePrice(const Product& a, const Product& b) {
    return a.price < b.price;
}

// ---------- SORTING ALGORITHMS ----------
bool sortByName = false;

bool compareProducts(const Product& a, const Product& b) {
    if (sortByName)
        return a.name < b.name;

    return a.price < b.price;
}


// Insertion Sort - O(n^2)
void insertionSort(vector<Product>& products) {
    for (int i = 1; i < products.size(); i++) {
        Product key = products[i];
        int j = i - 1;

        while (j >= 0 && compareProducts(key, products[j])) {
            products[j + 1] = products[j];
            j--;
        }

        products[j + 1] = key;
    }
}

// Merge Sort - O(n log n)
void mergeSort(vector<Product>& products, int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;

    mergeSort(products, left, mid);
    mergeSort(products, mid + 1, right);

    vector<Product> temp;
    int i = left, j = mid + 1;

    while (i <= mid && j <= right) {
        if (!compareProducts(products[j], products[i]))
            temp.push_back(products[i++]);
        else
            temp.push_back(products[j++]);
    }

    while (i <= mid)
        temp.push_back(products[i++]);

    while (j <= right)
        temp.push_back(products[j++]);

    for (int k = 0; k < temp.size(); k++)
        products[left + k] = temp[k];
}

// Quick Sort - Average O(n log n)
void quickSort(vector<Product>& products, int left, int right) {
    if (left >= right) return;

    Product pivot = products[left + (right - left) / 2];
    int i = left, j = right;

    while (i <= j) {
        while (compareProducts(products[i], pivot))
            i++;

        while (compareProducts(pivot, products[j]))
            j--;

        if (i <= j) {
            swap(products[i], products[j]);
            i++;
            j--;
        }
    }

    if (left < j)
        quickSort(products, left, j);

    if (i < right)
        quickSort(products, i, right);
}


// Heap Sort - O(n log n)
void heapify(vector<Product>& products, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && compareProducts(products[largest], products[left]))
        largest = left;

    if (right < n && compareProducts(products[largest], products[right]))
        largest = right;

    if (largest != i) {
        swap(products[i], products[largest]);
        heapify(products, n, largest);
    }
}

void heapSort(vector<Product>& products) {
    int n = products.size();

    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(products, n, i);

    for (int i = n - 1; i > 0; i--) {
        swap(products[0], products[i]);
        heapify(products, i, 0);
    }
}


// ---------- SEARCH AND SORT MENUS ----------


void searchProduct() {
    if (inventory.empty()) {
        cout << "Load products first.\n";
        return;
    }

    string id;
    cout << "Enter product ID: ";
    cin >> id;

    // Prepare data for binary search
    vector<Product> sorted = inventory;
    sort(sorted.begin(), sorted.end(), compareID);

    // Linear Search
    auto start = steady_clock::now();
    int linear = linearSearch(inventory, id);
    auto end = steady_clock::now();
    double linearTime = duration<double, micro>(end - start).count();

    // Binary Search
    start = steady_clock::now();
    int binary = binarySearch(sorted, id);
    end = steady_clock::now();
    double binaryTime = duration<double, micro>(end - start).count();

    // Hash Search
    start = steady_clock::now();
    int hash = hashSearch(productMap, id);
    end = steady_clock::now();
    double hashTime = duration<double, micro>(end - start).count();

    // Display product details
    if (hash != -1)
        displayProduct(inventory[hash]);
    else
        cout << "Product not found.\n";

    // Verify that all searches agree
    if ((linear != -1) != (binary != -1) ||
        (linear != -1) != (hash != -1))
        cout << "Search results do not match.\n";

    // Display execution times
    cout << fixed << setprecision(6);
    cout << "\n===== SEARCH PERFORMANCE =====\n";
    cout << "Linear (O(n)): " << linearTime << " microseconds\n";
    cout << "Binary (O(log n)): " << binaryTime << " microseconds\n";
    cout << "Hash (O(1) average): " << hashTime << " microseconds\n";
    cout << "==============================\n";
    cout << setprecision(2);
}


void sortProducts() {
    if (inventory.empty()) {
        cout << "Load products first.\n";
        return;
    }

    int choice, n;

    cout << "\nWhat do you want to sort?\n";
    cout << "1. Price\n";
    cout << "2. Product Name\n";
    cout << "Choose: ";
    cin >> choice;

    if (!cin || choice < 1 || choice > 2) {
        cout << "Invalid option.\n";
        return;
    }

    sortByName = (choice == 2);

    cout << "How many products do you want to sort? ";
    cin >> n;

    if (!cin || n <= 0 || n > inventory.size()) {
        cout << "Invalid number of products.\n";
        return;
    }

    vector<Product> data(inventory.begin(), inventory.begin() + n);

    string names[] = {
        "Insertion Sort O(n^2)",
        "Merge Sort O(n log n)",
        "Quick Sort O(n log n) average",
        "Heap Sort O(n log n)"
    };

    cout << "\n===== SORTING PERFORMANCE =====\n";
    cout << "Products: " << n << "\n";
    cout << fixed << setprecision(6);

    for (int method = 0; method < 4; method++) {
        if (method == 0 && n > 10000) {
            cout << "Insertion Sort: Skipped (over 10,000 products)\n";
            continue;
        }

        vector<Product> copy = data;

        auto start = steady_clock::now();

        if (method == 0)
            insertionSort(copy);
        else if (method == 1)
            mergeSort(copy, 0, n - 1);
        else if (method == 2)
            quickSort(copy, 0, n - 1);
        else
            heapSort(copy);

        auto end = steady_clock::now();

        double time = duration<double, micro>(end - start).count();

        cout << names[method] << ": "
             << time << " microseconds\n";

        if (!is_sorted(copy.begin(), copy.end(), compareProducts)) {
            cout << "Sorting verification failed.\n";
            return;
        }

        if (method == 3) {
            cout << setprecision(2);
            cout << "\nFirst 10 sorted products:\n";
            displayProducts(copy);
        }
    }

    sortByName = false;
    cout << setprecision(2);
}


// ---------- PERFORMANCE BENCHMARK ----------

volatile int searchResult = 0;

void benchmark() {
    if (inventory.empty()) {
        cout << "Load dataset first.\n";
        return;
    }

    ofstream results("benchmark_results.csv");
    if (!results) {
        cout << "Could not create results file.\n";
        return;
    }

    results << "Size,Algorithm,AverageMicroseconds\n";

    vector<int> sizes = {100, 1000, 5000, 10000,
        50000, 100000, 500000, 800000, 1000000};

    string names[] = {"Linear Search", "Binary Search", "Hash Search",
        "Insertion Sort", "Merge Sort", "Quick Sort"};

    vector<Product> sample = inventory;
    mt19937 rng(377);
    shuffle(sample.begin(), sample.end(), rng);

    for (int n : sizes) {
        if (n > sample.size()) continue;

        vector<Product> data(sample.begin(), sample.begin() + n);
        vector<Product> sorted = data;
        unordered_map<string, int> table;
        sort(sorted.begin(), sorted.end(), compareID);

        for (int i = 0; i < n; i++)
            table[data[i].id] = i;

        vector<string> queries;
        for (int i = 0; i < 100; i++)
            queries.push_back(data[rng() % n].id);

        for (int algorithm = 0; algorithm < 6; algorithm++) {
            if (algorithm == 3 && n > 10000) continue;

            double total = 0;

            for (int trial = 0; trial < 3; trial++) {
                vector<Product> copy;
                if (algorithm >= 3) copy = data;

                auto start = steady_clock::now();

                if (algorithm == 0) {
                    for (const string& id : queries)
                        searchResult = linearSearch(data, id);
                }
                else if (algorithm == 1) {
                    for (const string& id : queries)
                        searchResult = binarySearch(sorted, id);
                }
                else if (algorithm == 2) {
                    for (const string& id : queries)
                        searchResult = hashSearch(table, id);
                }
                else if (algorithm == 3) insertionSort(copy);
                else if (algorithm == 4) mergeSort(copy, 0, n - 1);
                else if (algorithm == 5) quickSort(copy, 0, n - 1);

                auto end = steady_clock::now();
                double time = duration<double, micro>(end - start).count();

                if (algorithm >= 3 &&
                    !is_sorted(copy.begin(), copy.end(), comparePrice)) {
                    cout << "Sorting verification failed.\n";
                    return;
                }

                total += algorithm < 3 ? time / queries.size() : time;
            }

            results << n << "," << names[algorithm]
                    << "," << total / 3 << "\n";
        }
        cout << "Completed benchmark: " << n << " products.\n";
    }

    cout << "Results saved to benchmark_results.csv\n";
}

// ---------- MAIN MENU ----------

int main() {
    int choice;
    cout << fixed << setprecision(2);

    do {
        cout << "\n===== ONLINE STORE INVENTORY =====\n"
             << "1. Load Amazon Dataset\n"
             << "2. Display Products\n"
             << "3. Add Product\n"
             << "4. Search Product\n"
             << "5. Update Product\n"
             << "6. Delete Product\n"
             << "7. Total Products\n"
             << "8. Sort Products\n"
             << "9. Run Benchmarks\n"
             << "0. Exit\n"
             << "Choose an option: ";

        if (!(cin >> choice)) break;

        switch (choice) {
            case 1: loadProducts("products.csv"); break;
            case 2: displayProducts(inventory); break;
            case 3: addProduct(); break;
            case 4: searchProduct(); break;
            case 5: updateProduct(); break;
            case 6: deleteProduct(); break;
            case 7: cout << "Total: " << inventory.size() << endl; break;
            case 8: sortProducts(); break;
            case 9: benchmark(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid option.\n";
        }
    } while (choice != 0 && cin);

    return 0;
}

# Online Store Inventory System

**Course:** CSCI 377 – Computer Algorithms

## Team Members

- [Ali Afzal]
- [Muhammad Durrani]

## Project Description

The Online Store Inventory System is a C++ program that manages a dataset of one million products. 
It allows users to add, search, update, delete, display, and sort products.

The main purpose of this project is to compare the efficiency and execution times of different searching 
and sorting algorithms.

## Features

- Load one million products from a CSV file.
- Display product information.
- Add and delete products.
- Update product prices and quantities.
- Automatically save inventory changes to the CSV file.
- Compare three searching algorithms.
- Compare four sorting algorithms.
- Sort products by price or product name.
- Measure execution times using the C++ chrono library.

## Searching Algorithms

| Algorithm | Time Complexity |
|---|---|
| Linear Search | O(n) |
| Binary Search | O(log n) |
| Hash Search | O(1) average |

## Sorting Algorithms

| Algorithm | Average Time Complexity |
|---|---|
| Insertion Sort | O(n²) |
| Merge Sort | O(n log n) |
| Quick Sort | O(n log n) |
| Heap Sort | O(n log n) |

Insertion Sort is limited to 10,000 products because of its slower performance on large datasets.

## Technologies Used

- C++17
- GitHub
- GitHub Codespaces
- CSV files
- C++ Standard Library
- Chrono Library
- HTML
- CSS
- JavaScript
- Python 3

## Project Files

| File | Description |
|---|---|
| main.cpp | Main program and algorithm implementations |
| products.csv | Generated dataset containing one million products |
| benchmark_results.csv | Previously collected algorithm performance results |
| README.md | Project documentation |

## How to Compile and Run

Open the repository using GitHub Codespaces.

Compile the program:

`g++ -std=c++17 -O2 main.cpp -o inventory`

Run the program:

`./inventory`

Select option 1 to load the product dataset.

## Program Menu

- 1. Load Product Dataset
- 2. Display Products
- 3. Add Product
- 4. Search Product
- 5. Update Product
- 6. Delete Product
- 7. Total Products
- 8. Sort Products
- 0. Exit


## Web-Based User Interface

The Online Store Inventory System also includes a web-based
dashboard that allows users to interact with the inventory
without using the command-line menu.

### Dashboard Features

- View total inventory count.
- Search products and compare searching algorithms.
- Sort products by price or name.
- Compare algorithm execution times visually.
- Add, update, and delete products.

### How to Launch the Website

1. Open this repository in GitHub Codespaces.
2. Open the terminal.
3. Run the following command:

   python3 web_dashboard/server.py

4. Open port 8000 in the browser.
5. Use the dashboard to interact with the inventory.

The interface uses HTML, CSS, JavaScript, and Python.
All searching and sorting algorithms are still executed
using the original C++ implementation.

The dashboard uses a separate demonstration CSV file
to protect the original product dataset.


## Sample Input and Output

### Example 1: Searching for a Product

Input:
- Select option 1 to load the dataset.
- Select option 4 to search for a product.
- Enter product ID: 100

Output:
```
ID: 100
Name: Product_100
Category: Sports
Price: $819.38
Quantity: 179

===== SEARCH PERFORMANCE =====
Linear (O(n)): 1.713 microseconds
Binary (O(log n)): 1.253 microseconds
Hash (O(1) average): 2.014 microseconds
```

### Example 2: Sorting Products

Input:
- Select option 8.
- Select option 1 to sort by price.
- Enter number of products: 1000

Output:
```
===== SORTING PERFORMANCE =====
Products: 1000

Insertion Sort: 10252.432 microseconds
Merge Sort: 1089.073 microseconds
Quick Sort: 222.616 microseconds
Heap Sort: 444.080 microseconds

First 10 sorted products:
```

Execution times may vary depending on the computing environment.


## Project Report

[ CSCI377_Project_Report_-2.pdf](https://github.com/user-attachments/files/36015502/CSCI377_Project_Report_-2.pdf)


## Conclusion

This project demonstrates how different algorithms perform when managing large datasets. Hash Search provides efficient product lookup, while Merge Sort, Quick Sort, and Heap Sort provide efficient sorting for large inventories.

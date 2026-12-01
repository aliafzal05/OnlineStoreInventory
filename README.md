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

## Sample Output

Searching for a product using three algorithms:

| Algorithm | Execution Time |
|---|---:|
| Linear Search | 2.095 microseconds |
| Binary Search | 2.314 microseconds |
| Hash Search | 1.533 microseconds |

Sorting 1,000 products by price:

| Algorithm | Execution Time |
|---|---:|
| Insertion Sort | 11377.970 microseconds |
| Merge Sort | 1070.437 microseconds |
| Quick Sort | 216.344 microseconds |
| Heap Sort | 449.999 microseconds |

These are sample measurements from individual test runs. Execution times may vary depending on the dataset and computing environment.

## Project Report

The final project report will be available in the docs folder.

## Conclusion

This project demonstrates how different algorithms perform when managing large datasets. Hash Search provides efficient product lookup, while Merge Sort, Quick Sort, and Heap Sort provide efficient sorting for large inventories.

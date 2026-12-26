# Import & Export Management System

A console-based Import &expor Management System developed using **C++** to manage products, track stock quantities, and handle import and export requests efficiently.

## Features

- **Add Products:** Add new products with unique IDs, names, and stock quantities.
- **Display Products:** View all available products and their details.
- **Search Products:** Find products using their IDs.
- **Update Products:** Modify product names and stock quantities.
- **Import & Export Requests:** Create stock import and export requests.
- **Request Processing:** Process requests using FIFO order and generate a summary showing successful and failed operations.
- **Sort Products:** Sort products by ID.
- **Low Stock Detection:** Display products with stock quantities of 50 or less.

## Data Structures & Concepts

- **Singly Linked List:** Store and manage product records dynamically.
- **Queue:** Handle import and export requests using FIFO.
- **Structures:** Organize product and request data.
- **Enumeration (enum):** Manage menu options.
- **Pointers & Dynamic Memory Allocation:** Manage linked list nodes.
- **Functions & Modular Programming:** Organize system operations into reusable functions.

## Technologies Used

- C++
- Object-Oriented Programming Concepts
- Standard Template Library (STL)

## Getting Started

1. Clone the repository:

   ```bash
   git clone https://github.com/ayakhder77/import-export-management-system
   ```

2. Open the project in your preferred C++ IDE.
3. Build and run the program.

## How It Works

The system allows users to manage inventory through an interactive console menu. Import and export operations are stored in a queue and processed sequentially, ensuring that stock quantities are updated while preventing exports that exceed available stock.

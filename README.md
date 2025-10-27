Smart Food Ordering & Delivery Simulation 🍔

This project is a comprehensive simulation of a food ordering and delivery system, implemented in two distinct versions to showcase different technological approaches to the same problem.

📂 Project Structure

This repository is divided into two main folders:

DS - PBL with Only C: A console-based backend simulation written purely in C.

DSA - PBL PROJECT with basic frontend: A full-stack web application with a Node.js backend and an HTML/CSS/JS frontend.

📘 Part 1: DS - PBL with Only C

This folder contains a complete, console-based implementation of the food delivery system's backend logic. It focuses on the practical application of core data structures and algorithms.

Features

Language: C

Order Management:

Queue: Manages normal orders (First-In, First-Out).

Priority Queue: Manages VIP orders, processing them first.

Stack: Implements a "cancel last order" functionality (Last-In, First-Out).

Delivery Optimization:

Graph & Dijkstra’s Algorithm: Models delivery locations as a graph and uses Dijkstra's algorithm to find the shortest (fastest) delivery path.

Data Export:

Saves final order details to a JSON file for persistence.

How to Run

# Navigate to the C project directory
cd "DS - PBL with Only C"

# Compile the C files (example)
gcc main.c queue.c stack.c priority_queue.c graph.c -o simulation

# Run the compiled executable
./simulation


🌐 Part 2: DSA - PBL PROJECT with basic frontend

This folder contains a full-stack web application version of the project, providing a user-friendly graphical interface to interact with the system.

Technologies Used

Backend: Node.js, Express.js

Handles API requests, manages order logic, and calculates delivery routes.

Frontend: HTML, CSS, JavaScript

Provides a basic user interface in the browser for placing orders and viewing delivery status.

How to Run

# Navigate to the web project directory
cd "DSA - PBL PROJECT with basic frontend"

# Install backend dependencies
npm install

# Start the Node.js server
npm start

# Open your browser and go to http://localhost:3000 (or the port specified in the app)

# 🔢 ADVANCED PRECISION CALCULATOR (APC)

## 📌 Project Overview

The **Advanced Precision Calculator (APC)** is a command-line calculator developed using the C programming language.

It performs arithmetic operations on very large integers that cannot be handled directly by normal integer data types.

This project uses **Doubly Linked Lists** to store individual digits of large numbers and performs arithmetic operations using linked-list manipulation.

## ✨ Features

- **Addition (+):** Adds two large integers.
- **Subtraction (-):** Subtracts two large integers.
- **Multiplication (x or *):** Multiplies two large integers.
- **Division (/):** Divides two large integers and calculates the integer quotient.
- **Negative Number Support:** Handles positive and negative operands.
- **Large Number Support:** Performs calculations on numbers beyond normal integer limits.
- **Input Validation:** Checks operands and arithmetic operators.
- **Dynamic Memory Allocation:** Allocates memory for linked-list nodes dynamically.

## 🛠️ Technologies Used

- Programming Language: C
- Doubly Linked Lists
- Structures
- Pointers
- Dynamic Memory Allocation
- Command-Line Arguments
- File Handling and Modular Programming

## 📂 Project Structure

```text
APC_Project_final/
│
├── main.c
├── apc.h
├── addtion.c
├── subtraction.c
├── multiplication.c
├── division.c
└── APC
```

## ⚙️ Compilation

Compile all source files using GCC:

```bash
gcc main.c addtion.c subtraction.c multiplication.c division.c -o APC.out
```

## ▶️ Execution

The program accepts two operands and an arithmetic operator through command-line arguments.

### 1. Addition

```bash
./APC.out 123456789123456 + 987654321987654
```

### 2. Subtraction

```bash
./APC.out 987654321987654 - 123456789123456
```

### 3. Multiplication

```bash
./APC.out 123456789 * 987654321
```

### 4. Division

```bash
./APC.out 100000000000 / 25
```

## 📋 Sample Output

```text
$ ./APC.out 123456789 + 987654321

1111111110
```

```text
$ ./APC.out 1000 - 500

500
```

```text
$ ./APC.out 1234 x 5

6170
```

```text
$ ./APC.out 1000 / 10

100
```

## 🔍 Working Principle

The project uses a **Doubly Linked List** to store each digit of a large integer.

Each node contains:

- `prev` – Pointer to the previous node.
- `data` – Stores an individual digit.
- `next` – Pointer to the next node.

### Arithmetic Operations

1. Convert the input numbers into doubly linked lists.
2. Validate the input numbers and operators.
3. Perform the selected arithmetic operation.
4. Store the result in another doubly linked list.
5. Display the calculated result.
6. Free dynamically allocated memory.

## 🎯 Learning Outcomes

- Understanding doubly linked lists.
- Implementing arithmetic operations on large integers.
- Working with dynamic memory allocation.
- Understanding pointers and structures.
- Handling command-line arguments.
- Implementing modular programming in C.
- Improving problem-solving and logical thinking.

## 👨‍💻 Author

**Boya Nagendra**

GitHub Profile:  
https://github.com/nagendraboya446-lang

## 🔗 GitHub Repository

**APC Project:**  
https://github.com/nagendraboya446-lang/APC_Project_final

---

⭐ If you find this project useful, feel free to explore the repository!
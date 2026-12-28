# Arbitrary Precision Calculator (APC)

## 📌 Overview

The **Arbitrary Precision Calculator (APC)** is a command-line application developed in C to perform arithmetic operations on large numbers that exceed the range of standard built-in data types.

It uses a **Doubly Linked List** to store and process individual digits, allowing arithmetic operations to be performed on large numbers.

## 🚀 Features

- Addition of large numbers
- Subtraction of large numbers
- Multiplication of large numbers
- Division of large numbers
- Supports large integer values
- Uses linked list operations for digit manipulation

## 🛠️ Technologies Used

- **Programming Language:** C
- **Data Structure:** Doubly Linked List
- **Concepts:** Pointers, Dynamic Memory Allocation, Functions, Structures

## 📂 Project Structure

```text
APC/
│
├── main.c
├── apc.h
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
├── compare.c
├── digit_to_list.c
└── print_list.c
```

*Note: Update the file names above to match the actual files in your repository.*

## ⚙️ Compilation

Compile the project using GCC:

```bash
gcc *.c -o apc
```

## ▶️ Execution

Run the executable:

```bash
./apc
```

The program accepts command-line arguments in this format:

```bash
./apc 123456789 + 987654321
```

## 💡 Sample Output

```text
Result: 1111111110
```

## 🎯 Learning Outcomes

- Improved understanding of linked lists.
- Practiced dynamic memory allocation.
- Learned to handle large integer arithmetic.
- Improved pointer manipulation and modular programming skills.

## 👩‍💻 Author
Tharani S

# Inverted Search Engine

## 📌 Project Overview

The **Inverted Search Engine** is a menu-driven application developed using C programming. It creates an inverted index for multiple text files and helps users search for words efficiently.

The project uses a **Hash Table and Singly Linked Lists** to store words, filenames, and word frequencies.

An inverted index maps each unique word to the files in which it appears and records how many times it occurs in each file.

## 🚀 Features

- **Create Database:** Reads multiple text files and creates an inverted index.
- **Display Database:** Displays all words, file counts, filenames, and word frequencies.
- **Search Database:** Searches for a particular word and displays the files containing it.
- **Update Database:** Restores a previously saved database from a `.txt` file.
- **Save Database:** Saves the indexed database into a text file.
- **File Validation:** Validates the database filename and file extension.

## 🛠️ Technologies Used

- **Programming Language:** C
- **Data Structures:** Hash Table, Singly Linked Lists
- **Concepts:**
  - Pointers
  - Dynamic Memory Allocation
  - Structures
  - File Handling
  - String Manipulation
  - Command-Line Arguments

## 🧠 Data Structures

### 1. Hash Table
A hash table containing 26 indexes is used to organize words based on their first alphabet.

### 2. Main Node
Stores:
- Unique word
- Number of files containing the word
- Pointer to the Sub Node
- Pointer to the next Main Node

### 3. Sub Node
Stores:
- Filename
- Number of occurrences of the word in that file
- Pointer to the next Sub Node

## 📂 Project Structure

```text
Inverted Search/
│
├── main.c
├── inverted_search.h
├── create_database.c
├── display_database.c
├── search_database.c
├── update_database.c
├── save_database.c
│
├── f1.txt
├── f2.txt
├── f3.txt
│
├── backup.txt
├── bachup.txt
├── save.txt
└── empty.txt
```

## ⚙️ Compilation

Compile all C source files using GCC:

```bash
gcc *.c -o inverted_search
```

## ▶️ Execution

Run the program by passing text files as command-line arguments:

```bash
./inverted_search f1.txt f2.txt f3.txt
```

## 📋 Menu Options

```text
------ INVERTED SEARCH ------

1. Create Database
2. Display Database
3. Search Database
4. Update Database
5. Save Database
6. Exit
```

## 🔍 Sample Search Output

```text
Enter your choice: 3

Enter the word to search: hello

Word hello is present in 2 files
In f1.txt 3 time(s)
In f2.txt 1 time(s)
```

## 💾 Database Storage Format

The database is saved in a structured text format.

Each record starts and ends with `#` and contains:
- Hash index
- Word
- File count
- Filename
- Word count

Example:

```text
#7;hello;2;f1.txt;3;f2.txt;1;#
```

## 🎯 Learning Outcomes

- Gained practical experience with Hash Tables and Linked Lists.
- Understood the working of an Inverted Index.
- Improved pointer manipulation skills.
- Practiced dynamic memory allocation.
- Learned file reading, writing, and database restoration.
- Developed problem-solving and debugging skills.

## 👩‍💻 Author
Tharani

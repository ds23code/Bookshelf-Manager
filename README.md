# Bookshelf Manager

## Description

**Bookshelf Manager** is a C-based console application that allows users to manage their book collections efficiently. It supports multiple shelves, organized book entries, reading progress tracking, and genre-specific management. This program is ideal for users who want a digital representation of their physical bookshelves with additional tracking features such as pages read, ratings, and genre organization.

With Bookshelf Manager, you can:

* Add, insert, delete, and print books on multiple shelves.
* Track reading progress by updating pages read.
* Calculate reading statistics including average rating, total pages read, total pages, and longest genre grouping.
* Manage multiple shelves in alphabetical order.
* Create genre-specific shelves and move books accordingly.
* Navigate through shelves using next and previous commands.
* Search for books (planned future extension).

---

## Features

* **Shelf Management**

  * Create multiple shelves.
  * Delete selected shelves.
  * Navigate through shelves (next/previous).
  * Alphabetically organize shelves.

* **Book Management**

  * Add new books with title, author, genre, rating, and page count.
  * Insert books at specific positions.
  * Delete books by title and author.
  * Print all books on a shelf with detailed information.

* **Reading Progress**

  * Track the number of pages read for each book.
  * Update pages read with validation.
  * View reading statistics: average rating, total pages read, total pages, and longest genre streak.

* **Genre Management**

  * Create genre-specific shelves.
  * Automatically move books of the same genre to the relevant shelf.

---

## Supported Genres

* CLASSICS
* FANTASY
* MYSTERY
* NON_FICTION
* SCI_FI

---

## Usage

Launch the program in the terminal. The program will run a command loop until terminated by `CTRL+D`.

Available commands:

| Command                                                        | Description                                              |
| -------------------------------------------------------------- | -------------------------------------------------------- |
| `?`                                                            | Show help                                                |
| `a [title] [author] [genre] [rating] [pages_count]`            | Add a book to the current shelf                          |
| `p`                                                            | Print all books on the current shelf                     |
| `c`                                                            | Count all books on the current shelf                     |
| `i [position] [title] [author] [genre] [rating] [pages_count]` | Insert a book at the specified position                  |
| `r [title] [author] [n]`                                       | Read `n` pages of a book                                 |
| `s`                                                            | Display reading statistics for the current shelf         |
| `A [name]`                                                     | Add a new empty shelf in alphabetical order              |
| `>`                                                            | Select the next shelf                                    |
| `<`                                                            | Select the previous shelf                                |
| `P`                                                            | Print all shelves and their summary                      |
| `d [title] [author]`                                           | Delete a book from the current shelf                     |
| `D`                                                            | Delete the current shelf                                 |
| `G [genre]`                                                    | Create a new shelf with all books of the specified genre |

---

## Installation

1. Make sure you have a C compiler installed (e.g., `gcc`).
2. Compile the source code:

```bash
gcc bookshelf_manager.c -o bookshelf_manager
```

3. Run the program:

```bash
./bookshelf_manager
```

---

## Example

```text
Enter command: a "The Hobbit" "J.R.R. Tolkien" fantasy 5 310
Book: 'The Hobbit' added!
Enter command: p
 ---------------------------------- 
| The Hobbit                     |
| J.R.R. Tolkien                 |
| FANTASY                        |
| Rating: 5/5     Pages:    0/ 310 |
 -----------------V----------------
Enter command: r "The Hobbit" "J.R.R. Tolkien" 50
Pages read for 'The Hobbit' has been increased by 50
```

---

## Future Enhancements

* Implement book search across all shelves.
* Save and load bookshelf data from a file.
* Add more genres and custom ratings.
* Enhance UI with colors or formatting.

---

## Author

Dhruv S.

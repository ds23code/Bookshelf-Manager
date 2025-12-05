
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

////////////////////////////////////////////////////////////////////////////////
///////////////////////////      CONSTANTS      ////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

// maximum title length
#define MAX_STR_LEN 32

// maximum rating is 5
#define MAX_RATING 5

// minimum rating is 1
#define MIN_RATING 1

// all genres
enum book_genre {CLASSICS, FANTASY, MYSTERY, NON_FICTION, SCI_FI, INVALID};

////////////////////////////////////////////////////////////////////////////////
/////////////////////////// USER DEFINED TYPES  ////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

// book shelf structure
struct shelf {
    // the name of the shelf
    char name[MAX_STR_LEN];

    // pointer to the list of books on the shelf
    struct book *books;
    
    // pointer to the next shelf
    struct shelf *next;
    
    // pointer to the previous shelf
    struct shelf *prev;
    
    // selected shelf
    int is_selected;
    
    // number of books on the shelf
    int shelf_counter;
};

// book structure
struct book {
    
    // title of the book
    char title[MAX_STR_LEN];
    
    // author of the book
    char author[MAX_STR_LEN];
    
    // genre of the book
    enum book_genre genre;
    
    // rating of book out of 5
    int rating;
    
    // number of pages in the book
    int pages_count;
    
    // number of pages read
    int pages_read;

    // pointer to the next book
    struct book *next;
};

////////////////////////////////////////////////////////////////////////////////
//////////////////////////// FUNCTION PROTOTYPES ///////////////////////////////
////////////////////////////////////////////////////////////////////////////////

//Stage 1.1 Creating a shelf
struct shelf *create_shelf(char name[MAX_STR_LEN]);

//Stage 1.1 Creating a book
struct book *create_book(
    char title[MAX_STR_LEN],
    char author[MAX_STR_LEN],
    enum book_genre genre,
    int rating,
    int pages_read,
    int pages_count);

//Stage 1.3 Add books
int add_book(struct shelf *shelf_f_book,char title[], char author[], 
enum book_genre, int, int, int );

//Stage 1.4 Printing books on the shelf
void print_book(struct book *book);

//Stage 1.5 Count books on the shelf
int count_shelf_books(struct shelf *shelf);

//Stage 2.1 Error handling
int check_unique_shelf(struct shelf *head_shelf,char shelf_name[MAX_STR_LEN]);
int error_checklist(int position, int genre, int rating, int pages_count);

//Stage 2.2 Insert book
void insert_book(int position, struct shelf *shelf_f_book);

//Stage 2.3 Read pages
void pages_read(struct shelf *shelf, const char *title, const char *author, int);
void stats_summary(struct shelf *head_shelf);

//Stage 2.4 Reading Stats
double calculate_average_rating(struct shelf *shelf);
int calculate_total_read(struct shelf *shelf);
int calculate_total_pages(struct shelf *shelf);
enum book_genre find_longest_grouping(struct shelf *shelf, int *grouping_length);

//Stage 3.1 Create multiple shelves
struct shelf *add_shelf(struct shelf *head_shelf, char shelf_name[MAX_STR_LEN]);

//Stage 3.2 Print previous shelf
struct shelf *prev_shelf(struct shelf *, struct shelf *shelf_address[]);

//Stage 3.3 Print shelf
void print_shelf(struct shelf *head_shelf_ptr);

//Stage 3.4 Delete book
struct book *delete_book(struct shelf *shelf, const char *title, const char *author);

//Stage 3.5 Delete shelf
struct shelf *delete_shelf(struct shelf **head_shelf);

//Stage 4.1 Create genre shelf
void create_genre_shelf(struct shelf *head_shelf, enum book_genre genre);
void move_books_to_genre_shelf(struct shelf *head_shelf, struct shelf *current_shelf, struct book *current_book, enum book_genre genre);
//Other sub-functions prototypes that will be used in various stages
//Functions prototypes that were already provided
struct shelf *get_last_shelf(struct shelf *head_shelf);
struct shelf *get_first_shelf(struct shelf *head_shelf);
void print_usage(void);
void print_book(struct book *book);
void scan_title_author(char title[MAX_STR_LEN], char author[MAX_STR_LEN]);
void scan_string(char string[MAX_STR_LEN]);
enum book_genre scan_genre(void);
void genre_to_string(enum book_genre genre, char genre_string[MAX_STR_LEN]);
int scan_token(char *buffer, int buffer_size);
enum book_genre string_to_genre(char *genre_str);
void print_reading_stats(
    double average_rating,
    int total_read,
    int total_pages,
    enum book_genre longest_grouping,
    int grouping_length);
void print_shelf_summary(
    int is_selected,
    int n,
    char name[MAX_STR_LEN],
    int num_books);

// Freeing memory
void free_memory(struct shelf *head_shelf);    
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

//This is the main function
//All the variables that will be needed in multiple stages are defined below
//When the user enters a command, the relevant function will be called.
//This function will be called repeatedly, until the user enters a CTRL+D.
int main(void) {
    char cmd, user_input, title[MAX_STR_LEN], 
    author[MAX_STR_LEN], shelf_name[MAX_STR_LEN];
    int rating = 0, pages_count = 0, no_of_pages = 0, 
    count, position = 0, page_read = 0;
    enum book_genre genre;
    struct shelf *head_shelf = create_shelf("tbr"), *tbr_shelf = head_shelf;
    struct book *temp_book = NULL; 
    head_shelf->is_selected = 1;
    printf("Welcome to Bookshelf Manager!\n");
    //Stage 1.2 Implement the command loop
    // This while loop runs until the user enters a CTRL+D
    while (1) {
        // On each iteration of the loop the following prompt is printed
        printf("Enter command: ");
        // Scans a cammand character as the user enters
        cmd = scanf(" %c", &user_input);
        // Goodbye is printed if the user enters CTRL+D
        if (cmd == EOF) {
            printf("\nGoodbye\n");
            // Exits the while loop
            break;
        }
        // Stage 1.2 Implement the command loop
        // When the user enter '?' print usage function is called
        // This allows the user to easily look up various commands
        if (user_input == '?') {
            print_usage();
        }
        // Stage 1.3 Add books
        // When the user enters 'a' new book is added to the shelf
        // title, author, genre, rating and page count are scanned
        if (user_input == 'a') { 
            scan_title_author(title, author);
            genre = scan_genre();
            scanf("%d %d", &rating, &pages_count);
            if (!add_book(head_shelf, title, author, genre, 
                rating, page_read, pages_count)) {
                //if all the user inputs are valid, then the book is added to the shelf
                printf("Book: '%s' added!\n", title); 
            }    
        }
        // Stage 1.4 Printing books on the shelf
        // When the user enters 'p' all the book on the shelf are printed
        if (user_input == 'p') {
            print_book(head_shelf->books);
        }  
        // Stage 1.5 Count books on the shelf
        // When the user enters 'c' the number of books on the shelf are counted
        if (user_input == 'c') {
            count = count_shelf_books(head_shelf);
            // If the number of books on the shelf is 0
            if (count == 0 )
                printf("There are no books on this shelf!\n");
            // If the number of books on the shelf is 1
            else if (count == 1)
                printf("There is %d book on this shelf!\n", count);
            // If the number of books on the shelf is more than 1
            else
                printf("There are %d books on this shelf!\n", count);
        }
        //Stage 2.2 Insert book
        // When the user enters 'i' a new book is 'inserted' to the shelf
        if (user_input == 'i') { 
            // User also enters the position of the book to be inserted
            scanf("%d", &position);
            insert_book(position, head_shelf);
        }  
        // Stage 2.3 Read pages
        // When the user enters 'r'
        if (user_input == 'r') {
            // User also enters the title, author, number of pages read
            scan_string(title);
            scan_string(author);
            scanf("%d", &no_of_pages);
            pages_read(head_shelf, title, author, no_of_pages);
        }
        // Stage 2.4 Reading Stats
        // When the user enters's' th statistics of the book are displayed
        if (user_input == 's') {
            stats_summary(head_shelf);
        }
        //Stage 3.1 Create multiple shelves
        // When the user enters 'A' a new shelf is created
        if (user_input == 'A') {
            scan_string(shelf_name); 
            add_shelf(head_shelf, shelf_name);          
        }
        // Stage 3.2 Next shelf commands
        // Sets the selected shelf to the next shelf in the linked list
        if (user_input == '>') {
            // Current head shelf is unselcted 
            head_shelf->is_selected = 0;
            // Head shelf is moved to next shelf
            head_shelf = head_shelf->next;
            // In case last shelf is selected, then the next shelf will be the first shelf
            if (head_shelf == NULL) {
                head_shelf = get_first_shelf(tbr_shelf);
            }
            // New head shelf is selected
            head_shelf->is_selected = 1;
        }
        // Stage 3.2 Previous shelf commands
        // Sets the selected shelf to the previous shelf in the linked list
        if (user_input == '<') {
            // Current head shelf is unselcted
            head_shelf->is_selected = 0;
            // Head shelf is moved to previous shelf
            head_shelf = head_shelf->prev;
            // In case first shelf is selected, then the next shelf will be the last shelf
            if (head_shelf == NULL) {
                head_shelf = get_last_shelf(tbr_shelf);
            }
            // New head shelf is selected 
            head_shelf->is_selected = 1;
        } 
        // Stage 3.3 Print previous and next shelf
        // When the user enters 'P' the shelf is printed
        if (user_input == 'P') {
            print_shelf(head_shelf);
        }
        // Stage 3.4 Delete book
        // When the user enters 'd' a book is deleted from the shelf
        if (user_input == 'd') {
            // Scan the title and author, so that that specific book is deleted
            scan_title_author(title, author);
            temp_book = delete_book(head_shelf, title, author);
            //delete_book(head_shelf, title, author);
        }
        // Stage 3.5 Delete shelf
        // When the user enters 'D' a shelf is deleted from the linked list
        if (user_input == 'D') {
            head_shelf = delete_shelf(&head_shelf);
            tbr_shelf = head_shelf;
            // New head shelf is selected
            head_shelf->is_selected = 1;
        }
        // Stage 4.1 Create genre shelf
        // When the user enters 'G' a new shelf is created
        if (user_input == 'G') {
            scanf("%s", shelf_name);
            create_genre_shelf(head_shelf, string_to_genre(shelf_name));
        }
    }
    // Frees all the allocated memory allocated for the linked list
    free_memory(head_shelf);
    if (!temp_book ) {
        free(temp_book);
    }   
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
/////////////////////////////  FUNCTIONS ///////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

// Frees all the allocated memory allocated
void free_memory(struct shelf *head_shelf) {
    struct shelf *current_shelf = get_first_shelf(head_shelf);
    struct shelf *next_shelf = NULL;
    struct book *current_book = NULL;
    struct book *next_book = NULL;
    while (current_shelf != NULL) {
        current_book = current_shelf->books;
        next_shelf = current_shelf->next;
        while (current_book != NULL) {
            next_book = current_book->next;
            free(current_book);
            current_book = next_book;
        }
        free(current_shelf);
        current_shelf = next_shelf;
    }
    free(next_book); 
    free(next_shelf);
    head_shelf = NULL;
    if (head_shelf) {
        free(head_shelf);
    }
}    


//Stage 1.1 Create a shelf
// Creates a new shelf with the given name.
struct shelf *create_shelf(char name[MAX_STR_LEN]) {
    // Allocate memory for the new shelf
    struct shelf *new_shelf = malloc(sizeof(struct shelf));

    if (new_shelf == NULL) {
        printf("ERROR: Memory allocation failed in create_shelf\n");
        return NULL;
    }

    // Copy the name to the new shelf's name field
    strcpy(new_shelf->name, name);

    // Set the books field to NULL
    new_shelf->books =  NULL;

    // Set the next and prev fields to NULL
    new_shelf->next = NULL;
    new_shelf->prev = NULL;

    // Set is_selected to 0
    new_shelf->is_selected = 0;

    // Initialize the shelf_counter to 0
    new_shelf->shelf_counter = 0;

    // Return the newly created shelf
    return new_shelf;
}

//Stage 1.2 Create a book
///Creates a new book struct.
struct book *create_book (
    char title[MAX_STR_LEN],
    char author[MAX_STR_LEN],
    enum book_genre genre,
    int rating,
    int pages_read,
    int pages_count
) {
    // Allocate memory for the new book struct
    struct book *new_book = malloc(sizeof(struct book));

    // Copy the title and author strings to the new book struct
    strcpy(new_book->title, title);
    strcpy(new_book->author, author);

    // Set the genre, rating, and pages_count properties of the new book struct
    new_book->genre = genre;
    new_book->rating = rating;
    new_book->pages_count = pages_count;

    // Set the pages_read and next properties of the new book struct
    new_book->pages_read = pages_read;
    new_book->next = NULL;

    // Return the pointer to the newly created book struct
    return new_book;
}

//Stage 1.3 Add a book to a shelf
// Adds a book to the given shelf.
int add_book(
    struct shelf *head_shelf, 
    char title[MAX_STR_LEN], 
    char author[MAX_STR_LEN], 
    enum book_genre genre, 
    int rating, 
    int page_read, 
    int pages_count) {

    // Initially the following struct pointer are set to NULL
    struct book *next_book = NULL;
    struct book *last_book = NULL;
    int position = 99;

    //Calls the Error Checklist function
    if (error_checklist(position, genre, rating, pages_count) == 0) {
        return 1;
    }

    // Create a new book
    // If the bookshelf is empty, sets the newbook to first book on the shelf 
    if (head_shelf->books == NULL ) {
        head_shelf->books = create_book(title, author, genre, 
        rating, page_read, pages_count);
    } else {
        // Add the new book to the end of the linked list
        next_book = head_shelf->books;
        // Loop runs until the end of the linked list is reached
        while (next_book != NULL) {
            // If the user enters invalid input
            // If title and author are already in the list
            if (!(strncasecmp(next_book->title, title, MAX_STR_LEN)) 
             && !(strncasecmp(next_book->author, author, MAX_STR_LEN))
             && next_book->pages_read == page_read )
         {
                // Prints out the error statement
                printf("ERROR: a book with title: '%s' by"
                " '%s' already exists in this shelf\n", title, author);
                // Returns 1 to indicate that the function failed
                // Function does not go further
                return 1;
            }
            // Now, new book is assigned to last book
            // So it travers to all the linked list
            last_book = next_book;
            // Move to the next book
            next_book = next_book->next;        
        }
        //Add new book to the end of the linked list
        last_book->next = create_book(title, author, genre, 
        rating, page_read, pages_count);
    }
    return 0;
}

//Stage 1.5 Count books on the shelf
// Counts the number of books in a shelf.
int count_shelf_books(struct shelf *shelf) {
    int count = 0;
    // If the shelf is empty, there will be no books on the shelf
    if (shelf->books == NULL) { 
        count = 0;
    } else {
        struct book *book;
        // Goes through each book in the shelf and increment the count
        for (book = shelf->books; book != NULL; book = book->next) {
            count++;
        }        
    }
    // Return the number of books
    return count;      
}

// Stage 2.1 Handling Errors
//This functtion is called in various stages
// Checks if a shelf with the given name already exists in the linked list of shelves.
int check_unique_shelf(struct shelf *head_shelf, char shelf_name[MAX_STR_LEN]) {

    // Get the first shelf in the linked list
    struct shelf *first_shelf = NULL;
    first_shelf = get_first_shelf(head_shelf);

    // Check for uniqueness while traversing forward in the linked list
    while (first_shelf->next != NULL) {
        first_shelf = first_shelf->next;

        if (!(strncasecmp(first_shelf->name, shelf_name, MAX_STR_LEN))) {
            // Prints out the error statement
            printf ("ERROR: a shelf with name '%s' already exists\n", shelf_name);
            return 0;
        }   
    }
    // Check for uniqueness while traversing backward in the linked list
    while (first_shelf->prev != NULL) {
        first_shelf = first_shelf->prev;
        if (!(strncasecmp(first_shelf->name, shelf_name, MAX_STR_LEN))) {
            // Prints out the error statement
            printf("ERROR: a shelf with name '%s' already exists\n", shelf_name);
            return 0;
        }   
    }
    // The shelf is unique, returns 1, if new errors are found
    return 1;
}

//Stage 2.1 Handling Errors
// These are all the error checklist, which are called in various stages
int error_checklist(int position, int genre, int rating, int pages_count) {
    // Check if all the users input is valid
    if (position < 0 ) {
        // Checks if the position that the user entered is valid
        // Position entered must not be negative
        // Prints out the error statement
        printf ("ERROR: n must be at least 0\n");
        // Function does not go further, if error is found
        return 0;
    }
    // Checks if the genre that the user entered is valid
    if (genre == 5 ) {
        // Prints out the error statement
        printf ("ERROR: Invalid book genre\n");
        // Function does not go further, if error is found
        return 0;
    }
    // Checks if the rating that the user entered is valid
    // Rating must be between 0 and 5
    if (rating <= 0 || rating > 5 ) {
        //Prints out the error statement
        printf ("ERROR: Rating should be between 1 and 5\n");
        // Function does not go further, if error is found
        return 0;
    }
    // Check if the pages_count that the user entered is valid
    // The page count must not be negative
    if (pages_count <= 0 ) {
        //Prints out the error statement
        printf ("ERROR: Page count should be positive\n");
        // Function does not go further, if error is found
        return 0;
    }
    return 1;
}

//Stage 2.2 Insert book
void insert_book(int position, struct shelf *shelf_f_book) {
    struct book *next_book = NULL;
    struct book *prev_book = NULL;
    char title[MAX_STR_LEN];
    char author[MAX_STR_LEN];
    enum book_genre genre;
    int rating, pages_count, count = 0, page_read = 0;

    scan_title_author(title, author);
    genre = scan_genre();
    scanf("%d %d", &rating, &pages_count);
    
    //Calls the Error Checklist function
    if (error_checklist(position, genre, rating, pages_count) == 0) {
        return;
    }

    // If no errors are found above, new book will be created
    next_book = shelf_f_book->books;
    // Loop runs until the end of the linked list is reached
    while (next_book != NULL) {
        // If the user enters invalid input
        // If title and author are already in the list
        if (!(strncasecmp(next_book->title, title, MAX_STR_LEN)) 
         && !(strncasecmp(next_book->author, author, MAX_STR_LEN))) {
            printf("ERROR: a book with title: '%s' by"
            " '%s' already exists in this shelf\n", 
            title, author);
            // Function does not go further
            return;
        }
        // Move to the next book
        next_book = next_book->next;            
    } 
    // If the shelf is empty, creates first book 
    if (shelf_f_book->books == NULL ) {
        shelf_f_book->books = create_book(title, author, genre, 
        rating, page_read, pages_count);
    } 
    // If the book needs to be inserted at the beginning of the shelf
    else if (position == 0 ) {
        next_book = shelf_f_book->books;  
        shelf_f_book->books = create_book(title, author, genre, 
        rating, page_read, pages_count);
        shelf_f_book->books->next = next_book; 
    } 
    // If the book needs to be inserted at a specific position in the shelf
    else {
        next_book = shelf_f_book->books;
        // Runs until the end of the linked list is reached
        while (next_book != NULL && count < position) {
            prev_book = next_book;             
            next_book = next_book->next;
            count++;    
        }
        prev_book->next = create_book(title, author, genre, 
        rating, page_read, pages_count);
        prev_book->next->next = next_book;   
    }
    // Prints out the message that the book has been inserted
    printf("Book: '%s' inserted!\n", title); 
}

//Stage 2.3 
//Increase the number of pages read for a book in the shelf.
void pages_read(struct shelf *shelf, const char *title, const char *author, int n) {
    // Start with the first book in the shelf
    struct book *current = shelf->books;

    // Loop through each book in the shelf
    while (current != NULL) {
        // Check if the current book matches the given title and author
        if (strcmp(current->title, title) == 0 && strcmp(current->author, author) == 0) {
            int remaining = current->pages_count - current->pages_read;

            // Check if n is not a positive integer
            if (n <= 0) {
                // Prints out the error statement
                printf("ERROR: n must be a positive integer\n");
                // Function does not go further
                return;
            }
            // Check if the number of pages to be read exceeds the remaining pages
            else if (current->pages_read + n > current->pages_count) {
                // Prints out the error statement
                printf("ERROR: cannot read %d pages, there are only %d left to read\n", 
                n, remaining);
                // Function does not go further
                return;
            }
            // Update the pages read count and print a message
            else {
                current->pages_read += n;
                printf("Pages read for '%s' has been increased by %d\n",
                current->title, n);
                return;
            }
        }
        // Move to the next book in the shelf
        current = current->next;
    }
    // No matching book found
    printf("ERROR: No book '%s' by '%s' exists\n", title, author);
}

// Stage 2.3 Reading Stats
// This fuction displayes the reading stats
void stats_summary(struct shelf *head_shelf) {
    // If there are no books on the shelf
    if (head_shelf->books == NULL) {
        printf("No books on this shelf, so no stats to display!\n");
    }
    // If there are books on the shelf
    else {
        // All the stats calculating functions are called
        double average_rating = calculate_average_rating(head_shelf);
        int total_read = calculate_total_read(head_shelf);
        int total_pages = calculate_total_pages(head_shelf);
        int grouping_length;
        enum book_genre longest_grouping 
        = find_longest_grouping(head_shelf, &grouping_length);
        // Prints the statistics
        print_reading_stats(average_rating, total_read, 
        total_pages, longest_grouping, grouping_length);
    }
}

// This is the subfunction for Stage 2.4
// Calculate the average rating of books on a shelf
// Input: a pointer to a shelf struct
// Output: the average rating as a double
double calculate_average_rating(struct shelf *shelf) {
    int num_books = 0;
    int total_rating = 0;
    struct book *current = shelf->books;
    // Iterate through each book on the shelf
    // Runs until the end of the linked list is reached
    while (current != NULL) {
        total_rating += current->rating;
        num_books++;
        current = current->next;
    }
    // If there are no books on the shelf
    if (num_books == 0) {
        return 0.0;
    }
    // Calculate and return the average rating
    return (double) total_rating / num_books;
}

// This is the subfunction for Stage 2.4
// Calculates the total number of pages read from all the books on a shelf.
int calculate_total_read(struct shelf *shelf) {
    int total_read = 0;
    struct book *current = shelf->books;
    // Iterate over each book on the shelf
    // Runs until the end of the linked list is reached
    while (current != NULL) {
        // Add the number of pages read from the current book to the total
        total_read += current->pages_read;
        // Move to the next book on the shelf
        current = current->next;
    }
    // Return the total number of pages read from the book
    return total_read;
}

// This is the subfunction for Stage 2.4
// Calculates the total number of pages in a shelf.
int calculate_total_pages(struct shelf *shelf) {
    int total_pages = 0;
    struct book *current = shelf->books;
    // Iterate through each book in the shelf and add its page count to the total.
    // Runs until the end of the linked list is reached
    while (current != NULL) {
        total_pages += current->pages_count;
        current = current->next;
    }
    // Returns the total number
    return total_pages;
}

// Subfunction that is used in various stages
// Finds the longest grouping of books with the same genre on a shelf.
enum book_genre find_longest_grouping(struct shelf *shelf, int *grouping_length) {
    // Length of the current grouping
    int current_length = 1;
    // Length of the longest grouping
    int max_length = 1;
    // Genre of the longest grouping
    enum book_genre longest_grouping = INVALID;
    // Previous book in the iteration
    struct book *prev = shelf->books;
    // Current book in the iteration
    struct book *current = prev->next;
    // Iterate through the books on the shelf
    while (current != NULL) {
        if (prev->genre == current->genre) {
            current_length++;
        } else {
            // The current grouping has ended, check if it's the longest so far
            if (current_length > max_length) {
                max_length = current_length;
                longest_grouping = prev->genre;
            }
            // Start a new grouping
            current_length = 1;
        }
        prev = current;
        current = current->next;
    }
    // Check if the last grouping is the longest
    if (current_length > max_length) {
        max_length = current_length;
        longest_grouping = prev->genre;
    }
    // Store the length of the longest grouping
    *grouping_length = max_length;
    // Return the genre of the longest grouping
    return longest_grouping;
}

// Stage 3.1 Create multiple shelves
// Adds a new shelf to the linked list of shelves.
struct shelf *add_shelf(struct shelf *head_shelf, char shelf_name[MAX_STR_LEN]) {
    struct shelf *new_shelf = NULL, *first_shelf = NULL;
    // Check if the shelf name is unique
    if (check_unique_shelf(head_shelf, shelf_name)) {
        // Create a new shelf
        new_shelf = create_shelf(shelf_name);
        // Get the first shelf in the linked list
        first_shelf = get_first_shelf(head_shelf);
        // If the new shelf name is smaller than the name of the first shelf, 
        //insert it before the first shelf
        if ((strncasecmp(shelf_name,first_shelf->name,MAX_STR_LEN)) < 0) {
            new_shelf->next = first_shelf;
            new_shelf->next->prev = new_shelf;
            first_shelf = new_shelf;
        } else {
            // Traverse the linked list to find the correct position 
            //to insert the new shelf
            while (first_shelf->next != NULL &&  
            (strncasecmp(shelf_name,first_shelf->next->name,MAX_STR_LEN)) > 0 ) {
                first_shelf = first_shelf->next;
            }  
            // Insert the new shelf after the current shelf
            new_shelf->next = first_shelf->next;
            if (first_shelf->next != NULL) {
                new_shelf->next->prev = new_shelf;
            }
            first_shelf->next = new_shelf;
            new_shelf->prev = first_shelf;
        }
    }
    return new_shelf;
}

// Stage 3.2 Previous shelves
// Returns the previous shelf in the linked list of shelves.
struct shelf *prev_shelf(struct shelf *head_shelf, struct shelf *shelf_address[]) {
    struct shelf *prev_shelf = NULL;
    int i = 0;
    while (i < 10) {
        if (shelf_address[i] == head_shelf) {
            prev_shelf = shelf_address[i-1];
            break;
        }
        i++;
    }
    return prev_shelf;
}

//This is a subfunction, that will be used in various stages
//Prints the summary of each shelf in the linked list.
void print_shelf(struct shelf *head_shelf) {
    struct shelf *first_shelf = get_first_shelf(head_shelf);
    int shelf_position = 0;  
    // Iterate through the shelves in the linked list
    while (first_shelf != NULL) {
        print_shelf_summary(first_shelf->is_selected, shelf_position++,
        first_shelf->name, count_shelf_books(first_shelf)); 
        first_shelf = first_shelf->next;
    }
}   

//This is a subfunction, that will be used in various stages
//Returns the first shelf in the linked list of shelves.
struct shelf *get_first_shelf(struct shelf *head_shelf) {
    // Iterate through the shelves in the linked list
    while (head_shelf->prev != NULL) {
        head_shelf = head_shelf->prev;
    }
    return head_shelf;
}

//This is a subfunction, that will be used in various stages
//Returns the last shelf in the linked list of shelves.
struct shelf *get_last_shelf(struct shelf *head_shelf) {
    // Iterate through the shelves in the linked list
    while (head_shelf->next != NULL) {
        head_shelf = head_shelf->next;
    }
    return head_shelf;
}

// Stage 3.4 Delete book
//Deletes a book from the shelf based on the title and author.
struct book *delete_book(struct shelf *shelf, const char *title, const char *author) {
    struct book *current = shelf->books;
    struct book *prev = NULL;

    // Traverse the linked list of books
    while (current != NULL) {
        // Check if the current book matches the title and author
        if (strcmp(current->title, title) == 0 && strcmp(current->author, author) == 0) {
            // If it matches, update the links to remove the book from the shelf
            if (prev == NULL) {
                shelf->books = current->next;
            } else {
                prev->next = current->next;
            }
            // Return the deleted book
            return current;
        }
        prev = current;
        current = current->next;
    }     
    // If the book is not found, print an error message
    printf("ERROR: No book '%s' by '%s' exists\n", title, author);    
    return NULL;
}

// Stage 3.5 Delete shelf
//Deletes a shelf from the linked list of shelves.
struct shelf *delete_shelf(struct shelf **head_shelf) {
    struct shelf *selected_shelf = *head_shelf;
    struct shelf *new_selected_shelf;
    struct book *current = selected_shelf->books;
    struct book *next;
    // Determine the new selected shelf
    if (selected_shelf->prev != NULL) {
        new_selected_shelf = selected_shelf->prev;
    } else if (selected_shelf->next != NULL) {
        new_selected_shelf = selected_shelf->next;
    } else {
        new_selected_shelf = create_shelf("tbr");
    }
    // Free the books in the selected shelf
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    // Update the shelf linked list
    if (selected_shelf->prev != NULL) {
        selected_shelf->prev->next = selected_shelf->next;
    } 
    if (selected_shelf->next != NULL) {
        selected_shelf->next->prev = selected_shelf->prev;
    }
    if (*head_shelf == selected_shelf) {
        *head_shelf = new_selected_shelf;
    }
    // Free the selected shelf
    free(selected_shelf);
    // Mark the new selected shelf
    if (new_selected_shelf != NULL) {
        new_selected_shelf->is_selected = 1;
    }
    return new_selected_shelf;
}

// Stage 4.1 Create a genre shelf
//Creates a shelf for a given book genre and moves 
//books of the same genre to the new shelf.
void create_genre_shelf(struct shelf *head_shelf, enum book_genre genre) {
    struct shelf *current_shelf = NULL;
    struct book *current_book = NULL;
    struct shelf *new_shelf = NULL;
    char genre_name[MAX_STR_LEN];
    // Prints the error message, if the genre entered is invalid
    if (genre == INVALID) {
        printf("ERROR: Invalid book genre\n");
        return; 
    }
    // Converts the genre entered to string
    genre_to_string(genre, genre_name);
    for (int i = 0; genre_name[i]; i++) {
        genre_name[i] = tolower(genre_name[i]);
    }
    new_shelf = add_shelf(head_shelf, genre_name);
    //Iterate over each shelf
    if (new_shelf != NULL) {
        current_shelf = get_first_shelf(head_shelf);
        while (current_shelf != NULL) {
            current_book = current_shelf->books;
            if (strcmp(current_shelf->name, genre_name) != 0) {
                //Iterate over each book in the current shelf
                move_books_to_genre_shelf(new_shelf, current_shelf, current_book, genre);
            }
            current_shelf = current_shelf->next;
        }
        
    }
}

//Subfunction for Stage 4.1 Create a genre shelf
void move_books_to_genre_shelf(struct shelf *new_shelf, struct shelf *current_shelf,
 struct book *current_book, enum book_genre genre) {
    struct book *deleted_book = NULL;
    //Iterate over each book in the current shelf
    while (current_book != NULL) {
        if (current_book->genre == genre) {
            // Delete the book from the current shelf
            deleted_book = delete_book(current_shelf, 
            current_book->title, current_book->author);
            // Add the deleted book to the new shelf
            add_book(new_shelf, deleted_book->title, 
            deleted_book->author, deleted_book->genre, 
            deleted_book->rating, deleted_book->pages_read,
            deleted_book->pages_count);
        }
        current_book = current_book->next;
        if (deleted_book != NULL) {
            free(deleted_book);
            deleted_book = NULL;
        }
    }
}


// Prints the Bookshelf Manager usage instructions,
// displaying the different commands and their arguments.
void print_usage(void) {
    printf(
        "=====================[  Bookshelf Manager ]=====================\n"
        "      ===============[     Usage Info     ]===============      \n"
        "  ?                                                             \n"
        "    Show help                                                   \n"
        "  a [title] [author] [genre] [rating] [pages_count]             \n"
        "    Add a book to the shelf                                     \n"
        "  p                                                             \n"
        "    Print out all of the books on the shelf                     \n"
        "  c                                                             \n"
        "    Count all of the books on the shelf                         \n"
        "                                                                \n"
        "  i [n] [title] [author] [genre] [rating] [page_count]          \n"
        "    Insert a book into the shelf at position `n`                \n"
        "  r [title] [author] [n]                                        \n"
        "    Read `n` pages of the book with matching `title` and        \n"
        "    `author`                                                    \n"
        "  s                                                             \n"
        "    Display the reading stats                                   \n"
        "                                                                \n"
        "  A [name]                                                      \n"
        "    Add a new empty shelf in alphabetical order                 \n"
        "  >                                                             \n"
        "    Select the next shelf in the shelf list.                    \n"
        "  <                                                             \n"
        "    Select the previous shelf in the shelf list.                \n"
        "  P                                                             \n"
        "    Print out the shelves list                                  \n"
        "  d [title] [author]                                            \n"
        "    Delete book with matching `title` and `author` from         \n"
        "    the selected shelf.                                         \n"
        "  D                                                             \n"
        "    Remove the selected shelf.                                  \n"
        "                                                                \n"
        "  G [genre]                                                     \n"
        "    Create a new shelf with all the books of `genre`            \n"
        "  S [pattern]                                                   \n"
        "    Search for titles that match `pattern` across all shelves   \n"
        "================================================================\n"
    );
}

// Formats and prints out a book struct,
// Parameters:
// book - The struct book to print.
void print_book(struct book *book) {
    char genre_string[MAX_STR_LEN];   

    if (!book) {
        printf("There are no books on this shelf!\n");
    }
    else {
        while (book != NULL) { 
            genre_to_string(book->genre, genre_string);           
            printf(" ---------------------------------- \n");
            printf("| %-32s |\n", book->title);
            printf("| %-32s |\n", book->author);
            printf("| %-32s |\n", genre_string);
            printf("| Rating: %d/%d     Pages: %4d/%4d |\n", 
                    book->rating, MAX_RATING, book->pages_read, book->pages_count);
            printf(" -----------------V---------------- \n");
            book = book->next;            
        } 
    }
}

// Scan in the title and authors strings into the provided char array, placing 
// '\0' at the end.
//
// Parameters:
//      title  - a char array of length MAX_STR_LEN, which will be used
//              to store the title.
//      author - a char array of length MAX_STR_LEN, which will be used
//              to store the author.
// 
// Usage: 
// ```
//      char title[MAX_STR_LEN];
//      char author[MAX_STR_LEN];
//      scan_title_author(title, author);
// ```
void scan_title_author(
    char title[MAX_STR_LEN],
    char author[MAX_STR_LEN]
) {
    scan_token(title, MAX_STR_LEN);
    scan_token(author, MAX_STR_LEN);
}

// Scan in a string into the provided char array, placing '\0' at the end.
//
// Parameters:
//      string  - a char array of length MAX_STR_LEN, which will be used
//              to store the string.
//
// Usage: 
// ```
//      char string[MAX_STR_LEN];
//      scan_string(string);
// ```
void scan_string(char string[MAX_STR_LEN]) {
    scan_token(string, MAX_STR_LEN);
}

// Scans a string and converts it to a genre.
//
// Returns:
//      The corresponding genre, if the string was valid,
//      Otherwise, returns INVALID.
// 
// Usage: 
// ```
//      enum genre genre = scan_genre();
// ```
//
enum book_genre scan_genre(void) {
    char genre[MAX_STR_LEN];
    scan_token(genre, MAX_STR_LEN);
    return string_to_genre(genre);
}

// Formats and prints out the reading statistics
//
// Parameters:
//      average_rating  - The average rating of all books in selected shelf
//      total_read      - The total pages read for books on selected shelf.
//      total_pages     - The total pages for books on selected shelf.
//      longest_grouping  - The longest grouping of adjacent genres
//      grouping_length  - The length of the longest genre grouping
void print_reading_stats(
    double average_rating,
    int total_read,
    int total_pages,
    enum book_genre longest_grouping,
    int grouping_length
) {
    char genre_name[MAX_STR_LEN];
    genre_to_string(longest_grouping, genre_name);
    printf("  Average Rating    :  %.2lf / %d\n", average_rating, MAX_RATING);
    printf("  Pages Read        : %5d / %5d\n", total_read, total_pages);
    printf("  Longest Grouping  : %s of length %d\n", 
            genre_name, grouping_length);
}

// Formats and prints out various information about a given shelf.
//
// Parameters:
//      is_selected - 1, if this shelf is the currently selected shelf, 
//                    0, otherwise.
//      n           - The position of the given shelf in the list of shelves, 
//                    starting from 0.
//      name        - The name of the given shelf.
//      num_books   - The number of books in the given shelf.
//
void print_shelf_summary(
    int is_selected, 
    int n, 
    char name[MAX_STR_LEN],
    int num_books
) {
    printf("     ---------------------------------- \n");
    printf("    | Shelf: %-25d |\n", n);

    if (is_selected) {
        printf("--->");
    } else {
        printf("    ");
    }

    printf("| %-32s |\n", name);
    printf("    | Books: %-25d |\n", num_books);
    printf("     -----------------V---------------- \n");
}

// Get a string from an enum book_genre
// 
// Parameters:
//      genre           - the genre to be converted to a string
//      genre_string    - the char array the name of genre should be written to
//
void genre_to_string(enum book_genre genre, char genre_string[MAX_STR_LEN]) {
    if (genre == CLASSICS) {
        strcpy(genre_string, "CLASSICS");
    } else if (genre == FANTASY) {
        strcpy(genre_string, "FANTASY");
    } else if (genre == MYSTERY) {
        strcpy(genre_string, "MYSTERY");
    } else if (genre == NON_FICTION) {
        strcpy(genre_string, "NON_FICTION");
    } else if (genre == SCI_FI) {
        strcpy(genre_string, "SCI_FI");
    } else {
        strcpy(genre_string, "INVALID");
    }
}

// You don't need to use any of these, or understand how they work!
// We use them to implement some of the provided helper functions.

// Convert a string into an enum book_genre
// 
// Parameters:
//      genre_str   - a string version of the genre
// Returns:
//      enum book_genre
//
enum book_genre string_to_genre(char *genre_str) {
    int len = strlen(genre_str);

    if (strncasecmp(genre_str, "classics", len) == 0) {
        return CLASSICS;
    } 
    if (strncasecmp(genre_str, "fantasy", len) == 0) {
        return FANTASY;
    } 
    if (strncasecmp(genre_str, "mystery", len) == 0) {
        return MYSTERY;
    }
    if (strncasecmp(genre_str, "non_fiction", len) == 0) {
        return NON_FICTION;
    } 
    if (strncasecmp(genre_str, "sci_fi", len) == 0) {
        return SCI_FI;
    } 

    return INVALID;
}

// Scan a token into the provided buffer of buffer_size
// 
// Parameters:
//      buffer      - the buffer being scanned into
//      buffer_size - the size of buffer
// Returns:
//      the number of chars scanned
//
int scan_token(char *buffer, int buffer_size) {
    if (buffer_size == 0) {
        return 0;
    }

    char c;
    int i = 0;
    int num_scanned = 0;

    // consume all leading whitespace
    scanf(" ");

    // Scan in characters until whitespace
    while (i < buffer_size - 1
        && (num_scanned = scanf("%c", &c)) == 1 
        && !isspace(c)) {

        buffer[i++] = c;
    }

    if (i > 0) {
        buffer[i] = '\0';
    }

    return num_scanned;
}

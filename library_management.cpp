// =====================================================
//        LIBRARY MANAGEMENT SYSTEM — C++ Mini Project
//
//   DSA Concepts Used:
//   ✔ Arrays (parallel arrays for book data)
//   ✔ Linear Search (search by title / ISBN)
//   ✔ Bubble Sort (sort by title alphabetically)
//   ✔ Stack logic (borrow/return history using array)
//   ✔ Frequency Count (most borrowed book)
// =====================================================

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ──────────────────────────────────────────
//  CONSTANTS
// ──────────────────────────────────────────
const int MAX_BOOKS    = 100;
const int MAX_HISTORY  = 200;

// ──────────────────────────────────────────
//  PARALLEL ARRAYS — Book Catalog
// ──────────────────────────────────────────
int    bookID[MAX_BOOKS];
string title[MAX_BOOKS];
string author[MAX_BOOKS];
string isbn[MAX_BOOKS];
int    totalCopies[MAX_BOOKS];
int    availCopies[MAX_BOOKS];
int    borrowCount[MAX_BOOKS];   // how many times borrowed (for frequency)
int    bookCount = 0;

// ──────────────────────────────────────────
//  ARRAY-BASED STACK — Borrow/Return History
// ──────────────────────────────────────────
struct HistoryEntry {
    string action;   // "BORROW" or "RETURN"
    string bookTitle;
    string member;
};
HistoryEntry history[MAX_HISTORY];
int histTop = -1;  // stack pointer

void pushHistory(string action, string bTitle, string member) {
    if (histTop < MAX_HISTORY - 1) {
        histTop++;
        history[histTop] = {action, bTitle, member};
    }
}

// ──────────────────────────────────────────
//  UTILITY: Print separator
// ──────────────────────────────────────────
void line(char c = '-', int n = 58) {
    cout << "  " << string(n, c) << "\n";
}

// ──────────────────────────────────────────
//  1. ADD BOOK
// ──────────────────────────────────────────
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        cout << "  [!] Library is full!\n";
        return;
    }
    int idx = bookCount;
    bookID[idx] = idx + 1;

    cout << "  Book Title  : "; cin >> ws; getline(cin, title[idx]);
    cout << "  Author      : "; getline(cin, author[idx]);
    cout << "  ISBN        : "; getline(cin, isbn[idx]);
    cout << "  Total Copies: "; cin >> totalCopies[idx];

    while (totalCopies[idx] < 1) {
        cout << "  [!] Must have at least 1 copy: ";
        cin >> totalCopies[idx];
    }

    availCopies[idx] = totalCopies[idx];
    borrowCount[idx] = 0;
    bookCount++;

    cout << "  [✓] Book added with ID: " << bookID[idx] << "\n";
}

// ──────────────────────────────────────────
//  2. DISPLAY ALL BOOKS
// ──────────────────────────────────────────
void displayAll() {
    if (bookCount == 0) { cout << "  No books in library.\n"; return; }

    line('=');
    cout << "  " << left
         << setw(4)  << "ID"
         << setw(24) << "Title"
         << setw(16) << "Author"
         << setw(8)  << "Avail"
         << "Total\n";
    line();
    for (int i = 0; i < bookCount; i++) {
        cout << "  " << left
             << setw(4)  << bookID[i]
             << setw(24) << title[i].substr(0, 22)
             << setw(16) << author[i].substr(0, 14)
             << setw(8)  << availCopies[i]
             << totalCopies[i] << "\n";
    }
    line('=');
}

// ──────────────────────────────────────────
//  3. LINEAR SEARCH — by Title or ISBN
// ──────────────────────────────────────────
int linearSearchTitle(const string& key) {
    for (int i = 0; i < bookCount; i++)
        if (title[i] == key) return i;
    return -1;
}

int linearSearchISBN(const string& key) {
    for (int i = 0; i < bookCount; i++)
        if (isbn[i] == key) return i;
    return -1;
}

void searchBook() {
    cout << "  Search by: 1.Title  2.ISBN  : ";
    int opt; cin >> opt;
    string key;

    if (opt == 1) {
        cout << "  Enter Title: "; cin >> ws; getline(cin, key);
        int idx = linearSearchTitle(key);
        if (idx == -1) { cout << "  [!] Book not found.\n"; return; }
        cout << "\n  Found Book:\n";
        cout << "  ID     : " << bookID[idx]       << "\n";
        cout << "  Title  : " << title[idx]         << "\n";
        cout << "  Author : " << author[idx]        << "\n";
        cout << "  ISBN   : " << isbn[idx]          << "\n";
        cout << "  Avail  : " << availCopies[idx] << " / " << totalCopies[idx] << "\n";
    } else {
        cout << "  Enter ISBN: "; cin >> ws; getline(cin, key);
        int idx = linearSearchISBN(key);
        if (idx == -1) { cout << "  [!] Book not found.\n"; return; }
        cout << "\n  Found Book:\n";
        cout << "  ID     : " << bookID[idx]       << "\n";
        cout << "  Title  : " << title[idx]         << "\n";
        cout << "  Author : " << author[idx]        << "\n";
        cout << "  Avail  : " << availCopies[idx] << " / " << totalCopies[idx] << "\n";
    }
}

// ──────────────────────────────────────────
//  4. BORROW BOOK
// ──────────────────────────────────────────
void borrowBook() {
    string key;
    cout << "  Enter Book Title: "; cin >> ws; getline(cin, key);

    int idx = linearSearchTitle(key);
    if (idx == -1) { cout << "  [!] Book not found.\n"; return; }
    if (availCopies[idx] == 0) { cout << "  [!] No copies available right now.\n"; return; }

    string member;
    cout << "  Member Name : "; getline(cin, member);

    availCopies[idx]--;
    borrowCount[idx]++;
    pushHistory("BORROW", title[idx], member);

    cout << "  [✓] \"" << title[idx] << "\" issued to " << member << ".\n";
    cout << "  Remaining copies: " << availCopies[idx] << "\n";
}

// ──────────────────────────────────────────
//  5. RETURN BOOK
// ──────────────────────────────────────────
void returnBook() {
    string key;
    cout << "  Enter Book Title: "; cin >> ws; getline(cin, key);

    int idx = linearSearchTitle(key);
    if (idx == -1) { cout << "  [!] Book not found.\n"; return; }
    if (availCopies[idx] >= totalCopies[idx]) {
        cout << "  [!] All copies already in library.\n"; return;
    }

    string member;
    cout << "  Member Name : "; getline(cin, member);

    availCopies[idx]++;
    pushHistory("RETURN", title[idx], member);

    cout << "  [✓] \"" << title[idx] << "\" returned by " << member << ". Thanks!\n";
}

// ──────────────────────────────────────────
//  6. BUBBLE SORT — Sort by Title (A-Z)
// ──────────────────────────────────────────
void sortByTitle() {
    if (bookCount == 0) { cout << "  No books to sort.\n"; return; }

    // Bubble sort all parallel arrays together
    for (int i = 0; i < bookCount - 1; i++) {
        for (int j = 0; j < bookCount - i - 1; j++) {
            if (title[j] > title[j + 1]) {
                swap(title[j],        title[j + 1]);
                swap(author[j],       author[j + 1]);
                swap(isbn[j],         isbn[j + 1]);
                swap(totalCopies[j],  totalCopies[j + 1]);
                swap(availCopies[j],  availCopies[j + 1]);
                swap(borrowCount[j],  borrowCount[j + 1]);
                swap(bookID[j],       bookID[j + 1]);
            }
        }
    }

    cout << "  [✓] Books sorted alphabetically by title.\n";
    displayAll();
}

// ──────────────────────────────────────────
//  7. BORROW/RETURN HISTORY (Stack display)
// ──────────────────────────────────────────
void showHistory() {
    if (histTop == -1) { cout << "  No history yet.\n"; return; }

    line('=');
    cout << "  " << left << setw(10) << "Action"
         << setw(26) << "Book Title"
         << "Member\n";
    line();
    // Display from top of stack (most recent first)
    for (int i = histTop; i >= 0; i--) {
        cout << "  " << left
             << setw(10) << history[i].action
             << setw(26) << history[i].bookTitle.substr(0, 24)
             << history[i].member << "\n";
    }
    line('=');
}

// ──────────────────────────────────────────
//  8. MOST BORROWED BOOK (Frequency Count)
// ──────────────────────────────────────────
void mostBorrowed() {
    if (bookCount == 0) { cout << "  No books.\n"; return; }

    int maxIdx = 0;
    for (int i = 1; i < bookCount; i++)
        if (borrowCount[i] > borrowCount[maxIdx]) maxIdx = i;

    if (borrowCount[maxIdx] == 0) {
        cout << "  No book has been borrowed yet.\n"; return;
    }
    cout << "  📚 Most Borrowed: \"" << title[maxIdx] << "\"\n";
    cout << "     Author       : " << author[maxIdx]       << "\n";
    cout << "     Borrow Count : " << borrowCount[maxIdx]  << " time(s)\n";
}

// ──────────────────────────────────────────
//  9. AVAILABILITY SUMMARY
// ──────────────────────────────────────────
void summary() {
    int totalBooks = 0, totalAvail = 0, totalBorrowed = 0;
    for (int i = 0; i < bookCount; i++) {
        totalBooks    += totalCopies[i];
        totalAvail    += availCopies[i];
        totalBorrowed += (totalCopies[i] - availCopies[i]);
    }
    cout << "  Total Titles    : " << bookCount     << "\n";
    cout << "  Total Copies    : " << totalBooks    << "\n";
    cout << "  Available       : " << totalAvail    << "\n";
    cout << "  Currently Out   : " << totalBorrowed << "\n";
}

// ──────────────────────────────────────────
//  MAIN MENU
// ──────────────────────────────────────────
int main() {
    cout << "\n";
    line('*');
    cout << "  *        LIBRARY MANAGEMENT SYSTEM — C++        *\n";
    cout << "  *   DSA: Arrays | Linear Search | Bubble Sort   *\n";
    cout << "  *           Stack (History) | Frequency         *\n";
    line('*');

    // Pre-load sample books so it's usable right away
    title[0]="The Alchemist";       author[0]="Paulo Coelho";
    isbn[0]="978-0062315007";       totalCopies[0]=3; availCopies[0]=3; borrowCount[0]=0;
    title[1]="Clean Code";          author[1]="Robert C. Martin";
    isbn[1]="978-0132350884";       totalCopies[1]=2; availCopies[1]=2; borrowCount[1]=0;
    title[2]="Data Structures C++"; author[2]="Mark Allen Weiss";
    isbn[2]="978-0132847377";       totalCopies[2]=4; availCopies[2]=4; borrowCount[2]=0;
    for (int i = 0; i < 3; i++) bookID[i] = i + 1;
    bookCount = 3;

    cout << "\n  [i] 3 sample books pre-loaded. Enjoy!\n";

    int choice;
    do {
        cout << "\n";
        line();
        cout << "   1. Add Book            5. Return Book\n";
        cout << "   2. Display All Books   6. Sort by Title (Bubble Sort)\n";
        cout << "   3. Search Book         7. Borrow/Return History\n";
        cout << "   4. Borrow Book         8. Most Borrowed Book\n";
        cout << "                          9. Library Summary\n";
        cout << "                          0. Exit\n";
        line();
        cout << "  Choice: ";
        cin >> choice;
        cout << "\n";

        switch (choice) {
            case 1: addBook();      break;
            case 2: displayAll();   break;
            case 3: searchBook();   break;
            case 4: borrowBook();   break;
            case 5: returnBook();   break;
            case 6: sortByTitle();  break;
            case 7: showHistory();  break;
            case 8: mostBorrowed(); break;
            case 9: summary();      break;
            case 0: cout << "  Goodbye! Happy Reading 📚\n"; break;
            default: cout << "  [!] Invalid option.\n";
        }
    } while (choice != 0);

    return 0;
}

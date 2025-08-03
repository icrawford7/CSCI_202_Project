#ifndef LIBRARYSYSTEM_H
#define LIBRARYSYSTEM_H

// --Include--
#include "libraryData.h"
#include <iostream>
#include <limits>
#include <string>
#include <map>
#include <fstream>

// --Global Decleration--
const std::string currentDate = "2025-05-08";
const std::string defaultDueDate = "2025-06-08";
const int PAGESIZE = 10;

const std::string BOOKFILE = "/book.txt";
const std::string MEMBERFILE = "/member.txt";
const std::string TRANSACTIONFILE = "/transaction.txt";
const std::string DUEFILE = "/due.txt";
const std::string OVERDUEFILE = "/overdue.txt";


// --Class--
class LibrarySystem {
public:
    // Constructors/Destructors
    LibrarySystem();
    LibrarySystem(const std::string& directory);
    ~LibrarySystem();

    // Library System "Engine" Function
    void system();

    // View/Search
    void searchBook();
    void searchMember();
    void viewBook();
    void viewMember();
    void viewTransactionHistory();
    void viewDueNotOverdue();
    void viewOverdue();

    // Tree Create
    void createBookTree(const std::string& filePath, SortBook sortMode);
    void createMemberTree(const std::string& filePath, SortMember sortMode);
    void createTransactionTree(const std::string& filePath, SortTransaction sortMode);

    // Database Manipulation
    void checkout();
    void returnBook();
    void addBalance();
    void addBook();
    void addMember();

private:
    std::string databaseDirectory;

    // Primary Trees
    std::map<SortBook, BookTree*> bookList;
    std::map<SortMember, MemberTree*> memberList;
    std::map<SortTransaction, TransactionTree*> transactionList;

    // Special-Case Trees
    TransactionTree* due;
    TransactionTree* overdue;

    // File loading helpers
    void loadBooks(const std::string& bookFile, const std::string& waitlistFile);
    void loadMembers(const std::string& memberFile);
    void loadTransactions(const std::string& transactionFile);
    void loadDueOverdue(const std::string& dueFile, const std::string& overdueFile);

    // File output helpers
    void writeBooks(const std::string& bookFile);
    void writeMembers(const std::string& memberFile);
    void writeTransactions(const std::string& transactionFile);
    void writeDueOverdue(const std::string& dueFile, const std::string& overdueFile);

    // Pagination: display helper (seperates output into pages)
    template <typename TreeType, typename ElementType>
    void displayPaginated(TreeType* tree, std::ostream& out);

    // ID indexing
    int nextBookId;
    int nextMemberId;
};


#endif

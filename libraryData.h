#ifndef LIBRARYDATA_H
#define LIBRARYDATA_H

// --Include--
#include "dataStructure.h"
#include <string>
#include <vector>
#include <map>

// --Macro--
template <typename T>
using Queue = linkedQueueType<T>;

// --Class Prototypes--
class Member;
class Book;
class Transaction;

// --Function Prototype--
// Note: Could be member functions
//Book* find(const Book& book);
//Member* find(const Member& member);
std::ostream& operator<<(std::ostream& os, const Book& book);
std::ostream& operator<<(std::ostream& os, const Member& member);
std::ostream& operator<<(std::ostream& os, const Transaction& transaction);


// --Enum Definitions--
// SortBook
enum SortBook {
    ID,
    TITLE,
    AUTHOR,
    PUBLISH_DATE,
    COUNT_BOOK
};
const std::map<SortBook, std::string> SortBookToString = {
    {ID, "ID"},
    {TITLE, "Title"},
    {AUTHOR, "Author"},
    {PUBLISH_DATE, "Publish Date"}
};

// SortMember
enum SortMember {
    MEMBER_ID,
    NAME,
    COUNT_MEMBER
};
const std::map<SortMember, std::string> SortMemberToString = {
    {MEMBER_ID, "ID"},
    {NAME, "Name"}
};

// SortTransaction
enum SortTransaction {
    DATETIME,
    TRANSACTION_MEMBER_ID,
    COUNT_TRANSACTION
};
const std::map<SortTransaction, std::string> SortTransactionToString = {
    {DATETIME, "DateTime"},
    {TRANSACTION_MEMBER_ID, "Member ID"}
};


// --Class Definitions: Data--
// Book
class Book {
private:
    int id;
    std::string title;
    std::string author;
    std::string publishDate;
    int genre;
    int numAvailable;
    Queue<int> waitList;

public:
    // Constructors
    Book();
    Book(int, const std::string&, const std::string&, const std::string&, int, int);

    // Copy
    Book* deepCopy() const;
    
    // Getters
    int getId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getPublishDate() const;
    int getGenre() const;
    int getNumAvailable() const;
    Queue<int>& getWaitList();

    // Processes
    bool checkout(Member&);
    bool returnBook(Member&);

    // Overloaded Operators
    bool operator==(const Book& other) const {
        return id == other.id;
    }
    bool operator<(const Book& other) const {
        return id < other.id;
    }
    bool operator>(const Book& other) const {
        return id > other.id;
    }
};

// Member
class Member {
private:
    int id;
    std::string name;
    std::string email;
    std::string phone;
    std::string username;
    std::string password;
    std::map<int, int> currentlyBorrowed;
    std::map<int, int> currentlyOverdue;
    int balance;

public:
    // Constructors
    Member();
    Member(int, const std::string&, const std::string&, const std::string&, const std::string&, const std::string&, int);

    // Getters
    int getId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getPhone() const;
    int getBalance() const;

    // Processes
    void checkout(int bookId);
    void returnBook(int bookId);
    void addBalance(int amount);

    // Getters(2)
    // Note: !!Move definitions to "libraryData.cpp"!!
    std::string getUsername() const { return username; }
    std::string getPassword() const { return password; }
    std::map<int, int> getCurrentlyBorrowed() const { return currentlyBorrowed; }
    std::map<int, int> getCurrentlyOverdue() const { return currentlyOverdue; }

    // Overloaded Operators
    bool operator==(const Member& other) const {
        return id == other.id;
    }
    bool operator<(const Member& other) const {
        return id < other.id;
    }
    bool operator>(const Member& other) const {
        return id > other.id;
    }
};

// Transaction
class Transaction {
private:
    std::vector<int> borrowed;
    int memberID;
    std::string date;
    std::string time;
    std::string dueDate;
    std::map<int, int> returned;

public:
    // Constructors
    Transaction();
    Transaction(const std::vector<int>&, int, const std::string&, const std::string&, const std::string&);

    // Getters
    int getMemberID() const;
    std::string getDateTime() const;
    std::vector<int> getBorrowed() const;
    std::map<int, int> getReturned() const;
    std::string getDueDate() const;

    // Processes
    void returnBook(int bookId);
    bool isReturned() const;
    bool isOverdue(const std::string& currentDate) const;

    // Overloaded Operators
    bool operator<(const Transaction& other) const {
        return getDateTime() < other.getDateTime();
    }
    bool operator==(const Transaction& other) const {
        return getDateTime() == other.getDateTime();
    }
    bool operator>(const Transaction& other) const {
        return getDateTime() > other.getDateTime();
    }
};


// --Class Definiton: Tree Types--
// Note: These will ultimately sort in different ways based on how they're constructed
// Book Tree
class BookTree : public AVLTree<Book> {
public:
    BookTree(SortBook sortType);

    SortBook sortBy;

    Book* find(const Book& book);
    void insert(const Book& book);
};

// Member Tree
class MemberTree : public AVLTree<Member> {
public:
    MemberTree(SortMember sortType);

    SortMember sortBy;
    
    Member* find(const Member& member);
    void insert(const Member& member);
};

// Transaction Tree
class TransactionTree : public AVLTree<Transaction> {
public:
    TransactionTree(SortTransaction sortType);

    SortTransaction sortBy;

    Transaction* find(const Transaction& transaction);
    void insert(const Transaction& transaction);
};

#endif
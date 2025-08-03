// --Include--
#include "libraryData.h"
#include <ctime>
#include <iostream>


// --Book: Member Functions--
// Constructor
Book::Book() : id(0), genre(0), numAvailable(0) {}

// Constructor with parameters
Book::Book(int id, const std::string& title, const std::string& author,
           const std::string& publishDate, int genre, int numAvailable)
    : id(id), title(title), author(author), publishDate(publishDate),
      genre(genre), numAvailable(numAvailable) {}

// Deep copy
Book* Book::deepCopy() const {
    Book* copy = new Book(id, title, author, publishDate, genre, numAvailable);

    Queue<int> waitCopy = waitList;
    while (!waitCopy.isEmptyQueue()) {
        copy->getWaitList().enqueue(waitCopy.dequeue());
    }

    return copy;
}

// Getters
int Book::getId() const { return id; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
std::string Book::getPublishDate() const { return publishDate; }
int Book::getGenre() const { return genre; }
int Book::getNumAvailable() const { return numAvailable; }
Queue<int>& Book::getWaitList() { return waitList; }

// Checkout
// Note: Return true if available, otherwise false if added to waitlist
bool Book::checkout(Member& member) {
    if (numAvailable > 0) {
        numAvailable--;
        member.checkout(id);
        return true;
    } else {
        waitList.enqueue(member.getId());
        return false;
    }
}

// Return
// Note: Return true if successful, otherwise false if member ID is invalid
bool Book::returnBook(Member& member) {
    // Attempt to return book
    try {
        member.returnBook(id);
    }
    catch (const std::runtime_error& e) {
        std::cerr << "" << e.what() << std::endl;
        return false;
    }

    // Apply data change
    numAvailable++;
    return true;
}

// Operator overload <<
// Note: Not member function
std::ostream& operator<<(std::ostream& os, const Book& book) {
    os << "ID: " << book.getId()
       << "\nTitle: " << book.getTitle()
       << "\nAuthor: " << book.getAuthor()
       << "\nPublish Date: " << book.getPublishDate()
       << "\nGenre: " << book.getGenre()
       << "\nAvailable: " << book.getNumAvailable();
    return os;
}


// --Member: Member Functions--
// Constructor
Member::Member() : id(0), balance(0) {}

// Constructor with parameters
Member::Member(int id, const std::string& name, const std::string& email,
               const std::string& phone, const std::string& username,
               const std::string& password, int balance)
    : id(id), name(name), email(email), phone(phone),
      username(username), password(password), balance(balance) {}

// Getters
int Member::getId() const { return id; }
std::string Member::getName() const { return name; }
std::string Member::getEmail() const { return email; }
std::string Member::getPhone() const { return phone; }
int Member::getBalance() const { return balance; }

// Checkout
void Member::checkout(int bookId) {
    if (balance < 0) {
        throw std::runtime_error("Negative balance: cannot borrow books.");
    }
    currentlyBorrowed[bookId]++;
}

// Return
// Note: Throws error if book is not borrowed by member
void Member::returnBook(int bookId) {
    if (currentlyBorrowed[bookId] > 0) {
        currentlyBorrowed[bookId]--;
        if (currentlyBorrowed[bookId] == 0) {
            currentlyBorrowed.erase(bookId);
        }
    }
    else {
        throw std::runtime_error("Book not borrowed: cannot return.");
    }
}

// Add balance
void Member::addBalance(int amount) {
    balance += amount;
}

// Operator overload <<
// Note: Not member function
std::ostream& operator<<(std::ostream& os, const Member& member) {
    os << "ID: " << member.getId()
       << "\nName: " << member.getName()
       << "\nEmail: " << member.getEmail()
       << "\nPhone: " << member.getPhone()
       << "\nBalance: " << member.getBalance();
    return os;
}


// --Transaction: Member Functions--
// Constructor
Transaction::Transaction() : memberID(0) {}

// Constructor with parameters
Transaction::Transaction(const std::vector<int>& borrowedBooks, int memberID,
                         const std::string& date, const std::string& time,
                         const std::string& dueDate)
    : borrowed(borrowedBooks), memberID(memberID),
      date(date), time(time), dueDate(dueDate) {}

// Getters
int Transaction::getMemberID() const { return memberID; }
std::string Transaction::getDateTime() const { return date + " " + time; }
std::vector<int> Transaction::getBorrowed() const { return borrowed; }
std::map<int, int> Transaction::getReturned() const { return returned; }
std::string Transaction::getDueDate() const { return dueDate; }

// Return
void Transaction::returnBook(int bookId) {
    returned[bookId]++;
}

// Check if all books are returned
bool Transaction::isReturned() const {
    std::map<int, int> borrowCount;
    for (int id : borrowed) {
        borrowCount[id]++;
    }
    return borrowCount == returned;
}

// Check if transaction is overdue
bool Transaction::isOverdue(const std::string& currentDate) const {
    return !isReturned() && currentDate > dueDate;
}

// Operator overload <<
// Note: Not member function
std::ostream& operator<<(std::ostream& os, const Transaction& transaction) {
    os << "Member ID: " << transaction.getMemberID()
       << "\nDate: " << transaction.getDateTime()
       << "\nDue: " << transaction.getDueDate()
       << "\nBorrowed: ";
    for (int id : transaction.getBorrowed()) {
        os << id << " ";
    }
    os << "\nReturned: ";
    for (const auto& pair : transaction.getReturned()) {
        os << "[" << pair.first << ": " << pair.second << "] ";
    }
    return os;
}



// ----Tree: Member Functions----
// --BookTree--
// BookTree Consructor
BookTree::BookTree(SortBook sortType) : sortBy(sortType) {}

// BookTree Insert
void BookTree::insert(const Book& book) {
    AVLTree<Book>::add(book, [this](const Book& a, const Book& b) {
        switch (sortBy) {
            case ID: return a.getId() < b.getId();
            case TITLE: return a.getTitle() < b.getTitle();
            case AUTHOR: return a.getAuthor() < b.getAuthor();
            case PUBLISH_DATE: return a.getPublishDate() < b.getPublishDate();
            default: return a.getId() < b.getId();
        }
    });
}

// BookTree Find
Book* BookTree::find(const Book& book) {
    return AVLTree<Book>::search(book, [this](const Book& a, const Book& b) {
        switch (sortBy) {
            case ID: return a.getId() < b.getId();
            case TITLE: return a.getTitle() < b.getTitle();
            case AUTHOR: return a.getAuthor() < b.getAuthor();
            case PUBLISH_DATE: return a.getPublishDate() < b.getPublishDate();
            default: return a.getId() < b.getId();
        }
    });
}


// --MemberTree--
// MemberTree Constructor
MemberTree::MemberTree(SortMember sortType) : sortBy(sortType) {}

// MemberTree Insert
void MemberTree::insert(const Member& member) {
    AVLTree<Member>::add(member, [this](const Member& a, const Member& b) {
        switch (sortBy) {
            case MEMBER_ID: return a.getId() < b.getId();
            case NAME: return a.getName() < b.getName();
            default: return a.getId() < b.getId();
        }
    });
}

// MemberTree Find
Member* MemberTree::find(const Member& member) {
    return AVLTree<Member>::search(member, [this](const Member& a, const Member& b) {
        switch (sortBy) {
            case MEMBER_ID: return a.getId() < b.getId();
            case NAME: return a.getName() < b.getName();
            default: return a.getId() < b.getId();
        }
    });
}


// --TransactionTree--
// TransactionTree Constructor
TransactionTree::TransactionTree(SortTransaction sortType) : sortBy(sortType) {}

// TransactionTree Insert
void TransactionTree::insert(const Transaction& transaction) {
    AVLTree<Transaction>::add(transaction, [this](const Transaction& a, const Transaction& b) {
        switch (sortBy) {
            case DATETIME: return a.getDateTime() < b.getDateTime();
            case TRANSACTION_MEMBER_ID: return a.getMemberID() < b.getMemberID();
            default: return a.getDateTime() < b.getDateTime();
        }
    });
}

// TransactionTree Find
Transaction* TransactionTree::find(const Transaction& transaction) {
    return AVLTree<Transaction>::search(transaction, [this](const Transaction& a, const Transaction& b) {
        switch (sortBy) {
            case TRANSACTION_MEMBER_ID: return a.getMemberID() < b.getMemberID();
            case DATETIME: return a.getDateTime() < b.getDateTime();
            default: return a.getDateTime() < b.getDateTime();
        }
    });
}

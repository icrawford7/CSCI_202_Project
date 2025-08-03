// --Include--
#include "librarySystem.h"


// ----LibrarySystem: Constructors, Destructors--
// Default constructor
LibrarySystem::LibrarySystem() : databaseDirectory("Library_System_Database") {
    createBookTree(databaseDirectory + BOOKFILE, ID);
    createMemberTree(databaseDirectory + MEMBERFILE, MEMBER_ID);
    createTransactionTree(databaseDirectory + TRANSACTIONFILE, DATETIME);
    loadDueOverdue(databaseDirectory + DUEFILE, databaseDirectory + OVERDUEFILE);
}

// Constructor with specified directory
LibrarySystem::LibrarySystem(const std::string& directory) : databaseDirectory(directory) {
    createBookTree(directory + BOOKFILE, ID);
    createMemberTree(directory + MEMBERFILE, MEMBER_ID);
    createTransactionTree(directory + TRANSACTIONFILE, DATETIME);
    loadDueOverdue(directory + DUEFILE, directory + OVERDUEFILE);
}

// Destructor
LibrarySystem::~LibrarySystem() {
    writeBooks(databaseDirectory + BOOKFILE);
    writeMembers(databaseDirectory + MEMBERFILE);
    writeTransactions(databaseDirectory + TRANSACTIONFILE);
    writeDueOverdue(databaseDirectory + DUEFILE, databaseDirectory + OVERDUEFILE);

    for (int i = 0; i < COUNT_BOOK; ++i)
        if (bookList.count(static_cast<SortBook>(i)))
            delete bookList[static_cast<SortBook>(i)];

    for (int i = 0; i < COUNT_MEMBER; ++i)
        if (memberList.count(static_cast<SortMember>(i)))
            delete memberList[static_cast<SortMember>(i)];

    for (int i = 0; i < COUNT_TRANSACTION; ++i)
        if (transactionList.count(static_cast<SortTransaction>(i)))
            delete transactionList[static_cast<SortTransaction>(i)];

    delete due;
    delete overdue;
}


// --LibrarySystem: System Navigation--
// Library system "engine" function
void LibrarySystem::system() {
    int choice = -1;
    while (choice != 0) {
        std::cout << std::endl;
        std::cout << "--- Library Management System ---" << std::endl;
        std::cout << "1. View Books" << std::endl;
        std::cout << "2. View Members" << std::endl;
        std::cout << "3. View Transaction History" << std::endl;
        std::cout << "4. View Due Books" << std::endl;
        std::cout << "5. View Overdue Books" << std::endl;
        std::cout << "6. Search Book" << std::endl;
        std::cout << "7. Search Member" << std::endl;
        std::cout << "8. Checkout" << std::endl;
        std::cout << "9. Return" << std::endl;
        std::cout << "10. Add Balance" << std::endl;
        std::cout << "11. Add Book" << std::endl;
        std::cout << "12. Add Member" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: viewBook(); break;
            case 2: viewMember(); break;
            case 3: viewTransactionHistory(); break;
            case 4: viewDueNotOverdue(); break;
            case 5: viewOverdue(); break;
            case 6: searchBook(); break;
            case 7: searchMember(); break;
            case 8: checkout(); break;
            case 9: returnBook(); break;
            case 10: addBalance(); break;
            case 11: addBook(); break;
            case 12: addMember(); break;
            case 0: std::cout << "Exiting system." << std::endl; break;
            default: std::cout << "Invalid option." << std::endl; break;
        }
    }
}


// --LibrarySystem: File Read Helper--
// Read: book.txt
void LibrarySystem::createBookTree(const std::string& filePath, SortBook sortMode) {
    // Open File
    std::ifstream inFile(filePath);

    // Create Tree
    BookTree* tree = new BookTree(sortMode);

    // Read File
    std::string line;
    while (std::getline(inFile, line)) {
        // Temp Variables (for reading)
        std::stringstream ss(line); // reads the line item by item
        std::string token;
        int id, genre, numAvailable;
        std::string title, author, publishDate;

        // Reads Data (before waitlists)
        std::getline(ss, token, '|'); id = std::stoi(token);    // my wierd solution for reading integers
        std::getline(ss, title, '|');
        std::getline(ss, author, '|');
        std::getline(ss, publishDate, '|');
        std::getline(ss, token, '|'); genre = std::stoi(token); //!!!
        std::getline(ss, token, '|'); numAvailable = std::stoi(token);
        Book book(id, title, author, publishDate, genre, numAvailable);
        
        // Reads Waitlist
        std::getline(ss, token);
        std::stringstream wl(token);    // I made another stringstream for the waitlist
        std::string memberIdStr;
        while (std::getline(wl, memberIdStr, ',')) {
            if (!memberIdStr.empty()) {
                book.getWaitList().enqueue(std::stoi(memberIdStr));
            }
        }

        // Insert book into tree
        tree->insert(book);
        if (book.getId() >= nextBookId) {
            nextBookId = book.getId() + 1;
        }
    }

    // Add new tree into map of trees
    bookList[sortMode] = tree;

    // Close File
    inFile.close();
}

// Read: member.txt
void LibrarySystem::createMemberTree(const std::string& filePath, SortMember sortMode) {
    // Open File
    std::ifstream inFile(filePath);

    // Create Tree
    MemberTree* tree = new MemberTree(sortMode);

    // Read File
    std::string line;
    while (std::getline(inFile, line)) {
        // Temp Variables (for reading)
        std::stringstream ss(line); // reads the line item by item
        std::string token;
        int id, balance;
        std::string name, email, phone, username, password;

        // Reads Data
        std::getline(ss, token, '|'); id = std::stoi(token);    // my wierd solution for reading integers
        std::getline(ss, name, '|');
        std::getline(ss, email, '|');
        std::getline(ss, phone, '|');
        std::getline(ss, username, '|');
        std::getline(ss, password, '|');
        std::getline(ss, token); balance = std::stoi(token);
        Member member(id, name, email, phone, username, password, balance);

        // Read currentlyBorrowed
        std::getline(ss, token, '|');
        std::stringstream bss(token);
        std::string pair;
        while (std::getline(bss, pair, ',')) {
            if (!pair.empty()) {
                size_t colon = pair.find(':');
                if (colon != std::string::npos) {
                    int bookId = std::stoi(pair.substr(0, colon));
                    int amount = std::stoi(pair.substr(colon + 1));
                    member.getCurrentlyBorrowed()[bookId] = amount;
                }
            }
        }

        // Read currentlyOverdue
        std::getline(ss, token);
        std::stringstream oss(token);
        while (std::getline(oss, pair, ',')) {
            if (!pair.empty()) {
                size_t colon = pair.find(':');
                if (colon != std::string::npos) {
                    int bookId = std::stoi(pair.substr(0, colon));
                    int amount = std::stoi(pair.substr(colon + 1));
                    member.getCurrentlyOverdue()[bookId] = amount;
                }
            }
        }

        // Insert member into tree
        tree->insert(member);
        if (member.getId() >= nextMemberId) {
            nextMemberId = member.getId() + 1;
        }
    }

    // Add new tree into map of trees
    memberList[sortMode] = tree;

    // Close File
    inFile.close();
}

// Read: transaction.txt
void LibrarySystem::createTransactionTree(const std::string& filePath, SortTransaction sortMode) {
    // Open File
    std::ifstream inFile(filePath);

    // Create Tree
    TransactionTree* tree = new TransactionTree(sortMode);

    // Read File
    std::string line;
    while (std::getline(inFile, line)) {
        // Temp Variables (for reading)
        std::stringstream ss(line);
        std::string token;
        int memberId;
        std::vector<int> borrowed;
        std::string borrowedStr, date, time, dueDate;

        // Reads Data (before borrowed)
        std::getline(ss, token, '|'); memberId = std::stoi(token);
        std::getline(ss, borrowedStr, '|');
        std::getline(ss, date, '|');
        std::getline(ss, time, '|');
        std::getline(ss, dueDate);

        // Reads Borrowed
        std::stringstream bs(borrowedStr);
        while (std::getline(bs, token, ',')) {
            if (!token.empty()) borrowed.push_back(std::stoi(token));
        }
        Transaction t(borrowed, memberId, date, time, dueDate);

        // Insert transaction into tree
        tree->insert(t);
    }

    // Add new tree into map of trees
    transactionList[sortMode] = tree;

    // Close File
    inFile.close();
}

// Read: due.txt, overdue.txt
void LibrarySystem::loadDueOverdue(const std::string& dueFile, const std::string& overdueFile) {
    // Create Trees
    due = new TransactionTree(TRANSACTION_MEMBER_ID);
    overdue = new TransactionTree(TRANSACTION_MEMBER_ID);

    // --Internal Function: Similar to "createTransactionTree" but for due/overdue context--
    // Note: I could just make this a member function
    auto loadTree = [](TransactionTree* tree, const std::string& filePath) {
        // Open File
        std::ifstream inFile(filePath);

        // Read File
        std::string line;
        while (std::getline(inFile, line)) {
            // Temp Variables (for reading)
            std::stringstream ss(line);
            std::string token;
            int memberId;
            std::vector<int> borrowed;
            std::string borrowedStr, date, time, dueDate;

            // Reads Data (before borrowed)
            std::getline(ss, token, '|'); memberId = std::stoi(token);
            std::getline(ss, borrowedStr, '|');
            std::getline(ss, date, '|');
            std::getline(ss, time, '|');
            std::getline(ss, dueDate);

            // Reads Borrowed
            std::stringstream bs(borrowedStr);
            while (std::getline(bs, token, ',')) {
                if (!token.empty()) borrowed.push_back(std::stoi(token));
            }
            Transaction t(borrowed, memberId, date, time, dueDate);
            
            // Insert transaction into tree
            tree->insert(t);
        }

        // Close File
        inFile.close();
    };

    // Load Due and Overdue Trees (function definition is above)
    loadTree(due, dueFile);
    loadTree(overdue, overdueFile);


    // --Migrate Overdue Entries On Startup--
    TransactionTree* updatedDue = new TransactionTree(TRANSACTION_MEMBER_ID);

    AVLTree<Transaction>::Iterator it = due->begin();
    while (it.hasNext()) {
        Transaction t = it.next();
        if (t.getDueDate() < currentDate) {
            overdue->insert(t);
            // Also update the member's overdue list
            Member* m = memberList[MEMBER_ID]->find(Member(t.getMemberID(), "", "", "", "", "", 0));
            if (m) {
                for (int bookId : t.getBorrowed()) {
                    m->getCurrentlyOverdue()[bookId]++;
                }
            }
        } 
        else {
            updatedDue->insert(t);
        }
    }

    // Replace old tree
    delete due;
    due = updatedDue;
}


// --File Write Helper--
// Write: book.txt
void LibrarySystem::writeBooks(const std::string& bookFile) {
    // Open File
    std::ofstream outFile(bookFile);

    // Check if bookList is empty
    if (!bookList.count(ID)) {
        return;
    }

    // Write File (in order of ID, so tree mapped to ID)
    BookTree* tree = bookList[ID];  // id ordered bookTree
    AVLTree<Book>::Iterator it = tree->begin(); // iterator
    while (it.hasNext()) {
        // Write data (before waitlist)
        Book book = it.next();
        outFile << book.getId() << '|'
                << book.getTitle() << '|'
                << book.getAuthor() << '|'
                << book.getPublishDate() << '|'
                << book.getGenre() << '|'
                << book.getNumAvailable() << '|';

        // Write waitlist
        Queue<int>& waitList = book.getWaitList();
        Queue<int> copy = waitList;  // copy to preserve original (this is ultimatley uneeded)
        while (!copy.isEmptyQueue()) {
            outFile << copy.dequeue();
            if (!copy.isEmptyQueue()) {
                outFile << ',';
            }
        }
        outFile << '\n';
    }

    // Close File
    outFile.close();
}

// Write: member.txt
void LibrarySystem::writeMembers(const std::string& memberFile) {
    // Open File
    std::ofstream outFile(memberFile);

    // Check if memberList is empty
    if (!memberList.count(MEMBER_ID)) {
        return;
    }

    // Write File (in order of ID, so tree mapped to ID)
    MemberTree* tree = memberList[MEMBER_ID];   // id ordered memberTree
    AVLTree<Member>::Iterator it = tree->begin();   // iterator
    while (it.hasNext()) {
        // Write data
        Member member = it.next();
        outFile << member.getId() << '|'
                << member.getName() << '|'
                << member.getEmail() << '|'
                << member.getPhone() << '|'
                << member.getUsername() << '|'
                << member.getPassword() << '|'
                << member.getBalance() << '|';

        // Write currentlyBorrowed
        const std::map<int, int>& borrowed = member.getCurrentlyBorrowed();
        for (auto it = borrowed.begin(); it != borrowed.end(); ++it) {
            outFile << it->first << ':' << it->second;
            if (std::next(it) != borrowed.end()) outFile << ',';
        }
        outFile << '|';
        
        // Write currentlyOverdue
        const std::map<int, int>& overdue = member.getCurrentlyOverdue();
        for (auto it = overdue.begin(); it != overdue.end(); ++it) {
            outFile << it->first << ':' << it->second;
            if (std::next(it) != overdue.end()) outFile << ',';
        }
        outFile << "\n";
    }

    // Close File
    outFile.close();
}

// Write: transaction.txt 
void LibrarySystem::writeTransactions(const std::string& transactionFile) {
    // Open File
    std::ofstream outFile(transactionFile);

    // Check if transactionList is empty
    if (!transactionList.count(DATETIME)) {
        return;
    }

    // Write File (in order of DATETIME, so tree mapped to DATETIME)
    TransactionTree* tree = transactionList[DATETIME];  // datetime ordered transactionTree
    AVLTree<Transaction>::Iterator it = tree->begin();  // iterator
    while (it.hasNext()) {
        // Write data (before borrowed)
        Transaction t = it.next();
        outFile << t.getMemberID() << '|';

        // Borrowed books
        std::vector<int> borrowed = t.getBorrowed();
        for (size_t i = 0; i < borrowed.size(); ++i) {
            outFile << borrowed[i];
            if (i < borrowed.size() - 1) outFile << ',';
        }

        // Write data (after borrowed)
        outFile << '|'
                << t.getDateTime().substr(0, 10) << '|'
                << t.getDateTime().substr(11) << '|'
                << t.getDueDate() << '\n';
    }

    // Close File
    outFile.close();
}

// Write: due.txt, overdue.txt
void LibrarySystem::writeDueOverdue(const std::string& dueFile, const std::string& overdueFile) {
    // --Internal Function: Similar to "writeTransactions" but for due/overdue context--
    // Note: I could just make this a member function
    void (*writeTree)(TransactionTree*, const std::string&) =
        [](TransactionTree* tree, const std::string& filePath) {
            // Open File
            std::ofstream outFile(filePath);

            // Write File (in order of member id, so tree mapped to member id)
            AVLTree<Transaction>::Iterator it = tree->begin();  // iterator
            while (it.hasNext()) {
                // Write data (before borrowed)
                Transaction t = it.next();
                outFile << t.getMemberID() << '|';

                // Borrowed books
                std::vector<int> borrowed = t.getBorrowed();
                for (size_t i = 0; i < borrowed.size(); ++i) {
                    outFile << borrowed[i];
                    if (i < borrowed.size() - 1) outFile << ',';
                }

                // Write data (after borrowed)
                outFile << '|'
                        << t.getDateTime().substr(0, 10) << '|'
                        << t.getDateTime().substr(11) << '|'
                        << t.getDueDate() << '\n';
            }

            // Close File
            outFile.close();
        };

    // Write Due and Overdue Files (function definition is above)
    writeTree(due, dueFile);
    writeTree(overdue, overdueFile);
}


// --LibrarySystem: Display Functions--
// Pagination: display helper (separates output into pages)
template <typename TreeType, typename ElementType>
void LibrarySystem::displayPaginated(TreeType* tree, std::ostream& out) {
    // Prints tree in pages
    std::vector<std::string> buffer;    // string buffer
    int count = 0;
    typename AVLTree<ElementType>::Iterator it = tree->begin();   // iterator
    while (it.hasNext()) {
        // Inputs tree data into buffer
        // Note: I might be able to make this faster by reducing nested loops
        std::ostringstream oss; // stringstream for buffer push_back
        oss << it.next();
        oss << "\n------------------------------\n";
        buffer.push_back(oss.str());

        // When reached max PAGESIZE
        if (++count % PAGESIZE == 0) {
            // Prints line by line from buffer (uses iterator) (this is a stupid line of code)
            for (std::vector<std::string>::const_iterator line = buffer.begin(); line != buffer.end(); ++line) {
                out << *line << "\n";
            }

            // Clear buffer
            buffer.clear();

            // Proceeds after user input
            out << "\n--- Press Enter to continue, or type -1 to exit ---\n";
            std::string input;
            std::getline(std::cin, input);
            do {
                std::getline(std::cin, input);
            } while (input != "" && input != "-1");

            // Exit view loop
            // Note: I could remove break
            if (input == "-1") {
                break;
            }
        }
    }

    // Prints remaining buffer
    if (!buffer.empty()) {
        for (const auto& line : buffer) {
            out << line << "\n";
        }
    }
}

// View: book
void LibrarySystem::viewBook() {
    // Display dort options (prints all options (prints all enum strings))
    std::cout << "\nView Books - Choose Sort Option:\n";
    for (int i = 0; i < COUNT_BOOK; ++i) {
        std::cout << i << ": " << SortBookToString.at(static_cast<SortBook>(i)) << "\n";
    }

    // Input for sort option
    int sortChoice;
    std::cout << "Enter sort option: ";
    std::cin >> sortChoice;
    SortBook sortMode = static_cast<SortBook>(sortChoice);

    // Lazy identifier for if certain tree organization isn't created yet
    if (!bookList.count(sortMode)) {
        createBookTree(databaseDirectory + BOOKFILE, sortMode);
    }

    // Display paginated tree
    displayPaginated<BookTree, Book>(bookList[sortMode], std::cout);
}

// View: member
void LibrarySystem::viewMember() {
    // Display sort options (prints all options (prints all enum strings))
    std::cout << "\nView Members - Choose Sort Option:\n";
    for (int i = 0; i < COUNT_MEMBER; ++i) {
        std::cout << i << ": " << SortMemberToString.at(static_cast<SortMember>(i)) << "\n";
    }

    // Input for sort option
    int sortChoice;
    std::cout << "Enter sort option: ";
    std::cin >> sortChoice;
    SortMember sortMode = static_cast<SortMember>(sortChoice);

    // Lazy identifier for if certain tree organization isn't created yet
    if (!memberList.count(sortMode)) {
        createMemberTree(databaseDirectory + MEMBERFILE, sortMode);
    }

    // Display paginated tree
    displayPaginated<MemberTree, Member>(memberList[sortMode], std::cout);
}

// View: transaction history
void LibrarySystem::viewTransactionHistory() {
    // Display sort options (prints all options (prints all enum strings))
    std::cout << "\nView Transactions - Choose Sort Option:\n";
    for (int i = 0; i < COUNT_TRANSACTION; ++i) {
        std::cout << i << ": " << SortTransactionToString.at(static_cast<SortTransaction>(i)) << "\n";
    }

    // Input for sort option
    int sortChoice;
    std::cout << "Enter sort option: ";
    std::cin >> sortChoice;
    SortTransaction sortMode = static_cast<SortTransaction>(sortChoice);

    // Lazy identifier for if certain tree organization isn't created yet
    if (!transactionList.count(sortMode)) {
        createTransactionTree(databaseDirectory + TRANSACTIONFILE, sortMode);
    }

    // Display paginated tree
    displayPaginated<TransactionTree, Transaction>(transactionList[sortMode], std::cout);
}

// View: due books
void LibrarySystem::viewDueNotOverdue() {
    displayPaginated<TransactionTree, Transaction>(due, std::cout);
}

// View: overdue books
void LibrarySystem::viewOverdue() {
    displayPaginated<TransactionTree, Transaction>(overdue, std::cout);
}


// --LibrarySystem: Search Functions--
// Search: book
// Note: Only searches FIRST instance
void LibrarySystem::searchBook() {
    // Display search options (prints all options (prints all enum strings))
    std::cout << "\nSearch Book - Choose Search Mode:\n";
    for (int i = 0; i < COUNT_BOOK; ++i) {
        std::cout << i << ": " << SortBookToString.at(static_cast<SortBook>(i)) << "\n";
    }

    // Input for search option
    int mode;
    std::cout << "Enter search mode: ";
    std::cin >> mode;
    std::cin.ignore();
    SortBook sortMode = static_cast<SortBook>(mode);

    // Lazy identifier for if certain tree organization isn't created yet
    if (!bookList.count(sortMode)) {
        createBookTree(databaseDirectory + BOOKFILE, sortMode);
    }

    // Input search value for book (this will ultimately depend on sortMode, so input is string)
    Book target;
    std::string input;
    std::cout << "Enter value to search for: ";
    std::getline(std::cin, input);

    // Identifies what type of input is processed from "input" string
    // This creates an object with JUST the needed type of data
    switch (sortMode) {
        case ID: target = Book(std::stoi(input), "", "", "", 0, 0); break;
        case TITLE: target = Book(0, input, "", "", 0, 0); break;
        case AUTHOR: target = Book(0, "", input, "", 0, 0); break;
        case PUBLISH_DATE: target = Book(0, "", "", input, 0, 0); break;
        default: break;
    }

    // Search for book in tree
    Book* found = bookList[sortMode]->find(target);
    // If found, print book data
    if (found) {
        std::cout << "Book found:\n";
        std::cout << "ID: " << found->getId()
                  << ", Title: " << found->getTitle()
                  << ", Author: " << found->getAuthor()
                  << ", Published: " << found->getPublishDate()
                  << ", Genre: " << found->getGenre()
                  << ", Available: " << found->getNumAvailable()
                  << ", Waitlist Count: " << found->getWaitList().length() << "\n";
    // If not found, print error message
    } else {
        std::cout << "Book not found in the database.\n";
    }
}

// Search: member
// Note: Only searches FIRST instance
void LibrarySystem::searchMember() {
    // Display search options (prints all options (prints all enum strings))
    std::cout << "\nSearch Member - Choose Search Mode:\n";
    for (int i = 0; i < COUNT_MEMBER; ++i) {
        std::cout << i << ": " << SortMemberToString.at(static_cast<SortMember>(i)) << "\n";
    }

    // Input for search option
    int mode;
    std::cout << "Enter search mode: ";
    std::cin >> mode;
    std::cin.ignore();
    SortMember sortMode = static_cast<SortMember>(mode);

    // Lazy identifier for if certain tree organization isn't created yet
    if (!memberList.count(sortMode)) {
        createMemberTree(databaseDirectory + MEMBERFILE, sortMode);
    }

    // Input search value for member (this will ultimately depend on sortMode, so input is string)
    Member target;
    std::string input;
    std::cout << "Enter value to search for: ";
    std::getline(std::cin, input);

    // Identifies what type of input is processed from "input" string
    switch (sortMode) {
        case MEMBER_ID: target = Member(std::stoi(input), "", "", "", "", "", 0); break;
        case NAME: target = Member(0, input, "", "", "", "", 0); break;
        default: break;
    }

    // Search for member in tree
    Member* found = memberList[sortMode]->find(target);
    // If found, print member data
    if (found) {
        std::cout << "Member found:\n";
        std::cout << "ID: " << found->getId()
                  << ", Name: " << found->getName()
                  << ", Email: " << found->getEmail()
                  << ", Phone: " << found->getPhone()
                  << ", Balance: " << found->getBalance() << "\n";

        // Print borrowed
        std::cout << "Borrowed: ";
        for (const auto& b : found->getCurrentlyBorrowed()) {
            std::cout << "[" << b.first << ": " << b.second << "] ";
        }
        
        // Print overdue
        std::cout << "\nOverdue: ";
        for (const auto& o : found->getCurrentlyOverdue()) {
            std::cout << "[" << o.first << ": " << o.second << "] ";
        }
        std::cout << "\n";
    // If not found, print error message
    } else {
        std::cout << "Member not found in the database.\n";
    }
}


// --LibrarySystem: Checkout/Return Functions--
// Checkout
void LibrarySystem::checkout() {
    // --Input--
    // Input member ID
    int memberId;
    std::string username, password;
    std::cout << "Enter Member ID: ";
    std::cin >> memberId;
    std::cin.ignore();

    // Input username and password
    std::cout << "Enter Username: ";
    std::getline(std::cin, username);
    std::cout << "Enter Password: ";
    std::getline(std::cin, password);


    // --Validate Member--
    // Lazy identifier for if certain tree organization isn't created yet
    MemberTree* tree = nullptr;
    if (!memberList.count(MEMBER_ID)) {
        createMemberTree(databaseDirectory + MEMBERFILE, MEMBER_ID);
    }

    // Find member in tree (searches by id only)
    tree = memberList[MEMBER_ID];
    Member tempMember(memberId, "", "", "", username, password, 0);
    Member* memberPtr = tree->find(tempMember);

    // In case of no matching member id
    if (!memberPtr) {
        std::cout << "Member not found.\n";
        return; // ends checkout session
    }

    // Checks if username and password match
    if (memberPtr->getId() != memberId || username != memberPtr->getUsername() || password != memberPtr->getPassword()) {
        std::cout << "Invalid credentials.\n";
        return; // ends checkout session
    }


    // --Input Checkout Information--
    // Note: I could make this a lot neater by not having any breaks
    std::vector<int> borrowedBooks;     // list of book ids
    std::map<int, int> waitlistCount;   // list of book ids that would be put on a waitlist
    bool warned = false;
    while (true) {
        // Input for book ID
        int bookId, quantity;
        std::cout << "Enter Book ID (or -1 to finish): ";
        std::cin >> bookId;

        // Exit input loop
        if (bookId == -1) {
            break;
        }
        
        // Input for quantity
        std::cout << "Enter Quantity: ";
        std::cin >> quantity;

        // Find book in tree
        Book temp(bookId, "", "", "", 0, 0);
        // Lazy identifier for if certain tree organization isn't created yet
        if (!bookList.count(ID)) {
            createBookTree(databaseDirectory + BOOKFILE, ID);
        }
        BookTree* bTree = bookList[ID];
        Book* bookPtr = bTree->find(temp);

        // In case of no matching book id
        if (!bookPtr) {
            std::cout << "Book with ID " << bookId << " not found.\n";
            continue;
        }
        Book* bookCopy = bookPtr->deepCopy(); // deep copy of book for waitlist

        // Recording process for book stock and waitlist tracking
        for (int i = 0; i < quantity; ++i) {
            try {
                if (!bookCopy->checkout(*memberPtr)) {
                    waitlistCount[bookId]++;
                    warned = true;
                } else {
                    borrowedBooks.push_back(bookId);
                }
            } catch (std::runtime_error& e) {
                std::cout << "Checkout failed for book " << bookId << ": " << e.what() << "\n";
            }
        }

        // Delete deep copy (uneeded)
        delete bookCopy;
    }


    // --Processes Checkout Based on Waitlist--
    // Displays when no books where successfully checked out
    if (borrowedBooks.empty()) {
        std::cout << "No books successfully checked out.\n";
    }

    // Displays if user wants to apply checkout input if there are waitlist items
    if (warned) {
        char confirm;
        std::cout << "Some items are on waitlist. Proceed anyway? (y/n): ";
        std::cin >> confirm;
        if (confirm != 'y' && confirm != 'Y') {
            std::cout << "Checkout canceled.\n";
            return;
        }
    }

    // Apply checkout changes to all book trees
    for (int i = 0; i < COUNT_BOOK; ++i) {
        // Cycles through all book trees
        SortBook sortMode = static_cast<SortBook>(i);
        if (bookList.find(sortMode) == bookList.end()) {
            continue;
        }
        BookTree* tree = bookList[sortMode];

        // Apply checkout to current tree
        std::vector<int>::const_iterator it1;   // borrowed books iterator
        for (it1 = borrowedBooks.begin(); it1 != borrowedBooks.end(); ++it1) {
            // Finds book in tree (again)
            int bookId = *it1;
            Book temp(bookId, "", "", "", 0, 0);
            Book* bookPtr = tree->find(temp);   // finds book (again) in tree

            // Applies ceckout to book
            if (bookPtr != nullptr) {
                try {
                    bookPtr->checkout(*memberPtr);
                } catch (std::runtime_error& e) {
                    std::cout << "Error applying checkout to book ID " << bookId
                              << " in tree " << sortMode << ": " << e.what() << "\n";
                }
            }
        }

        // Applly checkout to current tree, even though it will go in waitlist
        std::map<int, int>::const_iterator it2; // waitlist iterator
        for (it2 = waitlistCount.begin(); it2 != waitlistCount.end(); ++it2) {
            // Finds book in tree (again)
            int bookId = it2->first;
            int times = it2->second;
            Book temp(bookId, "", "", "", 0, 0);
            Book* bookPtr = tree->find(temp);

            // Applies checkout to book (will end up going in waitlist)
            if (bookPtr != nullptr) {
                for (int j = 0; j < times; ++j) {
                    bookPtr->checkout(*memberPtr);  // sill go to waitlist if unavailable
                }
            }
        }
    }


    // --Processes Transaction--
    // Get current date and time
    std::string date = currentDate;
    time_t now = time(0);
    tm* localtm = localtime(&now);
    char buffer[9];
    strftime(buffer, 9, "%H:%M:%S", localtm);
    std::string timeStr = buffer;

    // Create transaction object
    Transaction transaction(borrowedBooks, memberPtr->getId(), date, timeStr, defaultDueDate);

    // Lazy identifier for if certain tree organization isn't created yet
    if (transactionList.find(DATETIME) == transactionList.end()) {
        createTransactionTree(databaseDirectory + TRANSACTIONFILE, DATETIME);
    }

    // Insert transaction into all active transaction trees
    std::map<SortTransaction, TransactionTree*>::iterator it;
    for (it = transactionList.begin(); it != transactionList.end(); ++it) {
        TransactionTree* tree = it->second;
        if (tree != nullptr) {
            tree->insert(transaction);
        }
    }

    // Insert into due tree as well
    if (due != nullptr) {
        due->insert(transaction);
    }


    // --End of Checkout--
    std::cout << "Checkout complete. Transaction recorded.\n";
}

// Return
void LibrarySystem::returnBook() {
    // --Input--
    // Input member ID
    int memberId;
    std::cout << "Enter Member ID: ";
    std::cin >> memberId;
    std::cin.ignore();

    // Find member in tree
    Member tempMember(memberId, "", "", "", "", "", 0);
    // Lazy identifier for if certain tree organization isn't created yet
    if (!memberList.count(MEMBER_ID)) {
        createMemberTree(databaseDirectory + MEMBERFILE, MEMBER_ID);
    }
    MemberTree* tree = memberList[MEMBER_ID];
    Member* memberPtr = tree->find(tempMember);

    // In case of no matching member id
    if (!memberPtr) {
        std::cout << "Member not found.\n";
        return;
    }

    // --Input Return Information--
    // Note: I could make this a lot neater by not having any breaks
    std::vector<int> returnedBooks;
    std::map<int, int> returnCount;
    while (true) {
        // Input for book ID
        int bookId, quantity;
        std::cout << "Enter Book ID to return (or -1 to finish): ";
        std::cin >> bookId;

        // Exit input loop
        if (bookId == -1) {
            break;
        }

        // Input for quantity
        std::cout << "Enter Quantity: ";
        std::cin >> quantity;


        // --Find Book In Tree--
        // Lazy identifier for if certain tree organization isn't created yet
        if (!bookList.count(ID)) {
            createBookTree(databaseDirectory + BOOKFILE, ID);
        }

        // Cycle through ALL book trees
        bool foundInAnyTree = false;
        for (int i = 0; i < COUNT_BOOK; ++i) {
            // Identifies if tree exists
            SortBook sortMode = static_cast<SortBook>(i);
            if (bookList.find(sortMode) == bookList.end()) {
                continue;
            }

            // Finds book in tree (again)
            BookTree* tree = bookList[sortMode];
            Book tempBook(bookId, "", "", "", 0, 0);
            Book* bookPtr = tree->find(tempBook);

            // If no book is found in tree
            if (!bookPtr) {
                continue;
            }

            // If book is found, return (will not be flaged if member doesn't have book on hand)
            for (int j = 0; j < quantity; ++j) {
                if (bookPtr->returnBook(*memberPtr)) {
                    foundInAnyTree = true;
                }
            }
        }

        // If book is found in any tree, add to returned books
        if (foundInAnyTree) {
            for (int i = 0; i < quantity; ++i) {
                returnedBooks.push_back(-1 * bookId);
                returnCount[bookId]++;
            }
        } 
        else {
            std::cout << "Book " << bookId << " not found (or exceeded quantity) in member's borrowed list.\n";
        }
    }

    // No books ended up being returned
    if (returnedBooks.empty()) {
        std::cout << "No books returned.\n";
        return;
    }


    // --Processes Transaction--
    // Get current date and time
    std::string date = currentDate;
    time_t now = time(0);
    tm* localtm = localtime(&now);
    char buffer[9];
    strftime(buffer, 9, "%H:%M:%S", localtm);
    std::string timeStr = buffer;

    // Create transaction object
    Transaction transaction(returnedBooks, memberId, date, timeStr, "none");

    // Lazy identifier for if certain tree organization isn't created yet
    if (!transactionList.count(DATETIME)) {
        createTransactionTree(databaseDirectory + TRANSACTIONFILE, DATETIME);
    }
    
    // Insert transaction into all active transaction trees
    std::map<SortTransaction, TransactionTree*>::iterator it;
    for (it = transactionList.begin(); it != transactionList.end(); ++it) {
        if (it->second != nullptr) {
            it->second->insert(transaction);
        }
    }


    // --Process Original Due/Overdue Transactions--
    for (int bookId : returnedBooks) {
        Transaction target({}, memberId, "", "", "");
        bool found = false;

        for (TransactionTree* tTree : {due, overdue}) {
            Transaction* original = tTree->find(target);
            if (original) {
                original->returnBook(bookId);
                if (original->isReturned()) {
                    // Remove transaction if fully returned
                    tTree->deleteNode(*original);
                }
                found = true;
                break;
            }
        }

        if (!found) {
            std::cout << "Original transaction not found for book ID " << bookId << ".\n";
        }
    }


    // --End of Return--
    std::cout << "Return recorded in transaction history.\n";
}


// --LibrarySystem: Database Update--
// Add balance
void LibrarySystem::addBalance() {
    // --Input Credentials--
    // Input member ID
    int memberId;
    std::string username, password;
    std::cout << "Enter Member ID: ";
    std::cin >> memberId;
    std::cin.ignore();
    
    // Input username and password
    std::cout << "Enter Username: ";
    std::getline(std::cin, username);
    std::cout << "Enter Password: ";
    std::getline(std::cin, password);


    // --Validate Member and Credentials--
    // Lazy identifier for if certain tree organization isn't created yet
    if (memberList.find(MEMBER_ID) == memberList.end()) {
        createMemberTree(databaseDirectory + MEMBERFILE, MEMBER_ID);
    }

    // Find matching member id, username, and password (all at once)
    Member temp(memberId, "", "", "", username, password, 0);
    Member* memberPtr = memberList[MEMBER_ID]->find(temp);
    if (!memberPtr || memberPtr->getUsername() != username || memberPtr->getPassword() != password) {
        std::cout << "Invalid credentials.\n";
        return;
    }


    // --Input Amount--
    // Input amount to add to balance
    int amount;
    std::cout << "Enter amount to add to balance: ";
    std::cin >> amount;

    // Apply balance update across all member trees
    for (int i = 0; i < COUNT_MEMBER; ++i) {
        SortMember sortMode = static_cast<SortMember>(i);
        if (memberList.find(sortMode) == memberList.end()) {
            continue;
        }

        MemberTree* tree = memberList[sortMode];
        Member* memberNode = tree->find(temp);
        if (memberNode != nullptr) {
            memberNode->addBalance(amount);
        }
    }


    // --End of Add Balance--
    std::cout << "Balance updated. New balance: " << memberPtr->getBalance() << "\n";
}

// Add book
void LibrarySystem::addBook() {
    int /*id, */genre, numAvailable;
    std::string title, author, publishDate;

    //std::cout << "Enter Book ID: ";
    //std::cin >> id;
    std::cin.ignore();
    std::cout << "Enter Title: ";
    std::getline(std::cin, title);
    std::cout << "Enter Author: ";
    std::getline(std::cin, author);
    std::cout << "Enter Publish Date: ";
    std::getline(std::cin, publishDate);
    std::cout << "Enter Genre (as int): ";
    std::cin >> genre;
    std::cout << "Enter Number Available: ";
    std::cin >> numAvailable;

    //Book newBook(id, title, author, publishDate, genre, numAvailable);
    Book newBook(nextBookId++, title, author, publishDate, genre, numAvailable);

    for (auto& pair : bookList) {
        pair.second->insert(newBook);
    }

    std::cout << "Book added to all existing book trees.\n";
}

// Add member
void LibrarySystem::addMember() {
    int /*id, */balance;
    std::string name, email, phone, username, password;

    //std::cout << "Enter Member ID: ";
    //std::cin >> id;
    std::cin.ignore();
    std::cout << "Enter Name: ";
    std::getline(std::cin, name);
    std::cout << "Enter Email: ";
    std::getline(std::cin, email);
    std::cout << "Enter Phone: ";
    std::getline(std::cin, phone);
    std::cout << "Enter Username: ";
    std::getline(std::cin, username);
    std::cout << "Enter Password: ";
    std::getline(std::cin, password);
    std::cout << "Enter Balance: ";
    std::cin >> balance;

    //Member newMember(id, name, email, phone, username, password, balance);
    Member newMember(nextMemberId++, name, email, phone, username, password, balance);

    for (auto& pair : memberList) {
        pair.second->insert(newMember);
    }

    std::cout << "Member added to all existing member trees.\n";
}

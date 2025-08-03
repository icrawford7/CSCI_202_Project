#ifndef DATASTRUCTURE_H
#define DATASTRUCTURE_H
// --Include--
#include "binarySearchTree.h"
#include "linkedQueue.h"
#include <map>
#include <string>
#include <iostream>
#include <functional>
#include <sstream>
#include <stack>
#include <stdexcept>


// --AVLTree Class Definition--
template <class T>
class AVLTree : public binarySearchTree<T>
{
public:
    void add(const T &insertItem);
    void deleteNode(const T &deleteItem);

    template <typename Compare>
    void add(const T& insertItem, Compare comp);

    template <typename Compare>
    T* search(const T& searchItem, Compare comp);

    class Iterator
    {
    public:
        Iterator(binaryNode<T> *root);

        bool hasNext();
        T next();

    private:
        std::stack<binaryNode<T> *> nodeStack;
        void pushLeftNodes(binaryNode<T> *node);
    };

    Iterator begin() { return Iterator(this->getRoot()); }

private:
    void rotateToLeft(binaryNode<T> *&root);
    void rotateToRight(binaryNode<T> *&root);
    void balanceFromLeft(binaryNode<T> *&root);
    void balanceFromRight(binaryNode<T> *&root);
    void insertIntoAVL(binaryNode<T> *&root, binaryNode<T> *newNode, bool &isTaller);
};


// --AVL Tree Member Function Definitions--
// Search
template <class T>
template <typename Compare>
T* AVLTree<T>::search(const T& searchItem, Compare comp) {
    binaryNode<T>* current = this->getRoot();

    while (current != nullptr) {
        // Equality check: if not less in either direction, then they are "equal"
        if (!comp(searchItem, *current->data) && !comp(*current->data, searchItem)) {
            return current->data;
        } else if (comp(searchItem, *current->data)) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return nullptr;
}

// Delete
template <class T>
void AVLTree<T>::deleteNode(const T& deleteItem) {
    std::function<void(binaryNode<T>*&, bool&)> deleteRec = [&](binaryNode<T>*& root, bool& isShorter) {
        if (!root) return;
        if (deleteItem < *root->data) {
            deleteRec(root->left, isShorter);
            // Balance if needed...
        } else if (deleteItem > *root->data) {
            deleteRec(root->right, isShorter);
            // Balance if needed...
        } else {
            binaryNode<T>* temp = root;
            if (!root->left) {
                root = root->right;
                delete temp;
                isShorter = true;
            } else if (!root->right) {
                root = root->left;
                delete temp;
                isShorter = true;
            } else {
                binaryNode<T>* pred = root->left;
                while (pred->right) pred = pred->right;
                *root->data = *pred->data;
                deleteRec(root->left, isShorter);
            }
        }
    };

    bool isShorter = false;
    deleteRec(this->getRoot(), isShorter);
}

// Add
template <class T>
inline void AVLTree<T>::add(const T &insertItem)
{
    bool isTaller = false;
    binaryNode<T> *newNode = new binaryNode<T>;
    newNode->data = new T(insertItem);
    newNode->bfactor = 0;
    newNode->height = 1;
    newNode->left = nullptr;
    newNode->right = nullptr;
    insertIntoAVL(this->getRoot(), newNode, isTaller);
}

// Add(2)
template <class T>
template <typename Compare>
void AVLTree<T>::add(const T& insertItem, Compare comp) {
    bool isTaller = false;
    binaryNode<T>* newNode = new binaryNode<T>;
    newNode->data = new T(insertItem);
    newNode->bfactor = 0;
    newNode->height = 1;
    newNode->left = nullptr;
    newNode->right = nullptr;

    std::function<void(binaryNode<T>*&, binaryNode<T>*, bool&)> insertWithCompare = [&](binaryNode<T>*& root, binaryNode<T>* node, bool& isTaller) {
        if (root == nullptr) {
            root = node;
            isTaller = true;
        } else if (!comp(*node->data, *root->data) && !comp(*root->data, *node->data)) {
            //throw std::invalid_argument("No duplicates allowed.");
            return;
        } else if (comp(*node->data, *root->data)) {
            insertWithCompare(root->left, node, isTaller);
            if (isTaller) {
                switch (root->bfactor) {
                    case -1: balanceFromLeft(root); isTaller = false; break;
                    case 0:  root->bfactor = -1; isTaller = true; break;
                    case 1:  root->bfactor = 0; isTaller = false; break;
                }
            }
        } else {
            insertWithCompare(root->right, node, isTaller);
            if (isTaller) {
                switch (root->bfactor) {
                    case -1: root->bfactor = 0; isTaller = false; break;
                    case 0:  root->bfactor = 1; isTaller = true; break;
                    case 1:  balanceFromRight(root); isTaller = false; break;
                }
            }
        }
    };

    insertWithCompare(this->getRoot(), newNode, isTaller);
}

// Rotate Left
template <class T>
inline void AVLTree<T>::rotateToLeft(binaryNode<T> *&root)
{
    binaryNode<T> *p;
    if (root == nullptr)
    {
        throw std::out_of_range("Cannot rotate empty node.");
    }
    else if (root->right == nullptr)
    {
        throw std::out_of_range("Cannot rotate empty node.");
    }
    else
    {
        p = root->right;
        root->right = p->left;
        p->left = root;
        root = p;
    }
}

// Rotate Right
template <class T>
inline void AVLTree<T>::rotateToRight(binaryNode<T> *&root)
{
    binaryNode<T> *p;
    if (root == nullptr)
    {
        throw std::out_of_range("Cannot rotate empty node.");
    }
    else if (root->left == nullptr)
    {
        throw std::out_of_range("Cannot rotate empty node.");
    }
    else
    {
        p = root->left;
        root->left = p->right;
        p->right = root;
        root = p;
    }
}

// Balance from Left
template <class T>
inline void AVLTree<T>::balanceFromLeft(binaryNode<T> *&root)
{
    binaryNode<T> *p;
    binaryNode<T> *w;
    p = root->left;
    switch (p->bfactor)
    {
    case -1: // left high
        root->bfactor = 1;
        p->bfactor = 0;
        rotateToRight(root);
        break;
    case 0: // even high
        //throw std::runtime_error("Left subtree is balanced.");
        return;
    case 1: // right high
        w = p->right;
        switch (w->bfactor)
        {
        case -1:
            root->bfactor = 0;
            p->bfactor = 0;
            break;
        case 0:
            root->bfactor = 0;
            p->bfactor = 0;
        case 1:
            root->bfactor = 0;
            p->bfactor = -1;
        }
        w->bfactor = 0;
        rotateToLeft(p);
        root->left = p;
        rotateToRight(root);
    }
}

// Balance from Right
template <class T>
inline void AVLTree<T>::balanceFromRight(binaryNode<T> *&root)
{
    binaryNode<T> *p;
    binaryNode<T> *w;
    p = root->right;
    switch (p->bfactor)
    {
    case 1: // right high
        root->bfactor = 0;
        p->bfactor = 0;
        rotateToLeft(root);
        break;
    case 0: // even high
        //throw std::runtime_error("Right subtree is balanced.");
        return;
    case -1: // left high
        w = p->left;
        switch (w->bfactor)
        {
        case -1:
            root->bfactor = 0;
            p->bfactor = 1;
            break;
        case 0:
            root->bfactor = 0;
            p->bfactor = 0;
        case 1:
            root->bfactor = -1;
            p->bfactor = 0;
        }
        w->bfactor = 0;
        rotateToRight(p);
        root->right = p;
        rotateToLeft(root);
    }
}

// Insert into AVL
template <class T>
inline void AVLTree<T>::insertIntoAVL(binaryNode<T> *&root, binaryNode<T> *newNode, bool &isTaller)
{
    if (root == nullptr)
    {
        root = newNode;
        isTaller = true;
    }
    else if (*(root->data) == *(newNode->data))
    {
        //throw std::invalid_argument("No duplicates allowed.");
        if (newNode->data->getId() < root->data->getId()) {
            insertIntoAVL(root->left, newNode, isTaller);
            if (isTaller) {
                updateBalanceAfterLeftInsert(root, isTaller);
            }
        }
        else {
            insertIntoAVL(root->right, newNode, isTaller);
            if (isTaller) {
                updateBalanceAfterRightInsert(root, isTaller);
            }
        }
    }
    else if (*(root->data) > *(newNode->data))
    {
        insertIntoAVL(root->left, newNode, isTaller);
        // root->height = 1 + max(this->height(root->left), this->height(root->right));
        if (isTaller)
        {
            switch (root->bfactor)
            {
            case -1:
                balanceFromLeft(root);
                isTaller = false;
                break;
            case 0:
                root->bfactor = -1;
                isTaller = true;
                break;
            case 1:
                root->bfactor = 0;
                isTaller = false;
            }
        }
    }
    else
    {
        insertIntoAVL(root->right, newNode, isTaller);
        // root->height = 1 + max(this->height(root->left), this->height(root->right));
        if (isTaller)
        {
            switch (root->bfactor)
            {
            case -1:
                root->bfactor = 0;
                isTaller = false;
                break;
            case 0:
                root->bfactor = 1;
                isTaller = true;
                break;
            case 1:
                balanceFromRight(root);
                isTaller = false;
            }
        }
    }
}


// --Iterator Implementation--
template <class T>
AVLTree<T>::Iterator::Iterator(binaryNode<T> *root)
{
    pushLeftNodes(root);
}

template <class T>
bool AVLTree<T>::Iterator::hasNext()
{
    return !nodeStack.empty();
}

template <class T>
T AVLTree<T>::Iterator::next()
{
    if (nodeStack.empty())
    {
        throw std::out_of_range("No more elements.");
    }
    binaryNode<T> *node = nodeStack.top();
    nodeStack.pop();
    T data = *(node->data);
    if (node->right != nullptr)
    {
        pushLeftNodes(node->right);
    }
    return data;
}

template <class T>
void AVLTree<T>::Iterator::pushLeftNodes(binaryNode<T> *node)
{
    while (node != nullptr)
    {
        nodeStack.push(node);
        node = node->left;
    }
}


// --Linked Queue Class Definition--
template <class Type>
class linkedQueueType: public queueADT<Type>
{
public:
	bool isEmptyQueue() const;
	bool isFullQueue() const;
	void initializeQueue();
	Type front() const;
	Type back() const;
	void enqueue(const Type& queueElement);
	Type dequeue();
	const linkedQueueType<Type>& operator= (const linkedQueueType<Type>&);
	linkedQueueType();
	linkedQueueType(const linkedQueueType<Type>&);
	~linkedQueueType();

    int length() const;
private:	
	nodeType<Type> * queueFront;
	nodeType<Type> * queueRear;
	void copyQueue(const linkedQueueType<Type>&);
};


// --Linked Queue Member Function Definitions--
// Is Empty
template <class Type>
bool linkedQueueType<Type>::isEmptyQueue() const
{
	return queueFront == nullptr;
}

// Is Full
template <class Type>
bool linkedQueueType<Type>::isFullQueue() const
{
	return false;
}

// Initialize Queue
template <class Type>
void linkedQueueType<Type>::initializeQueue()
{
	nodeType<Type> * current;
	
	
	while(queueFront != nullptr)
	{
		current = queueFront;
		queueFront = queueFront->link;
		delete current;
	}
	queueRear = nullptr;
}

// Front
template <class Type>
Type linkedQueueType<Type>::front() const
{
	return *(queueFront->info);
}

// Back
template <class Type>
Type linkedQueueType<Type>::back() const
{
	return *(queueRear->info);
}

// Enqueue
template <class Type>
void linkedQueueType<Type>::enqueue(const Type& queueElement)
{
	nodeType<Type> * newNode;
	newNode = new nodeType<Type>;
	newNode->info = new Type(queueElement);
	newNode->link = nullptr;
	if(isEmptyQueue())
	{
		queueFront = newNode;
		queueRear = newNode;	
	}
	else 
	{
		queueRear->link = newNode;
		queueRear = newNode;
	}
}

// Dequeue
template <class Type>
Type linkedQueueType<Type>::dequeue()
{
	if(isEmptyQueue())
		throw out_of_range("Cannot remove from an empty queue.");
	else
	{
		nodeType<Type> * temp;
		temp = queueFront;
		queueFront = queueFront->link;
		Type t(*(temp->info));
		delete temp;
		return t;
	}
}

// Constructor
template <class Type>
linkedQueueType<Type>::linkedQueueType()
{
	queueFront = nullptr;
	queueRear = nullptr;
}

// Destructor
template <class Type>
linkedQueueType<Type>::~linkedQueueType()
{
	initializeQueue();
}

// Copy Queue
template <class Type>
void linkedQueueType<Type>::copyQueue(const linkedQueueType<Type>& otherQueue)
{
	this->initializeQueue();
	nodeType<Type> * current;
	current = otherQueue.queueFront;
	while(current != nullptr)
	{
		enqueue(*(current->info));
		current = current->link;
	}
}

// Copy Constructor
template <class Type>
linkedQueueType<Type>::linkedQueueType(const linkedQueueType<Type>& otherQueue)
{
	queueFront = nullptr;
	queueRear = nullptr;
	copyQueue(otherQueue);
}

// Assignment Operator
template <class Type>
const linkedQueueType<Type>& linkedQueueType<Type>::operator=(const linkedQueueType<Type>& otherQueue)
{
	if(this != &otherQueue)
		copyQueue(otherQueue);
	
	return *this;
}

// Length
template <class Type>
int linkedQueueType<Type>::length() const {
    int count = 0;
    nodeType<Type>* current = queueFront;
    while (current != nullptr) {
        count++;
        current = current->link;
    }
    return count;
}


#endif

// This class fully writes the code for the methods and how they work to do the commands needed
// EECS 2510
// Author:    Jack Kerg, University of Toledo
// Date:      September 20, 2026

#include "BST.h"
#include <iostream>

using namespace std;

BST::BST() //constructor
{
    root = NULL; //empty tree
}

BST::~BST()
{
    clear(); //deconstruct list
}

BST::node* BST::findNode(const string word)
{
    node* p = root; //search from root

    while (p != NULL) //loop til word found
    {
        if (p->word == word) //found
            return p;

        if (word < p->word) //search left if smaller
            p = p->left;
        else
            p = p->right; //search right
    }

    return NULL; //not found
}

void BST::search(const string word)
{
    node* p = findNode(word); //find word

    if (p == NULL)
        cout << word << " 0" << endl; //not found
    else
        cout << word << " " << p->count << endl; //output word and count
}

void BST::insert(const string word)
{
    node* p = root; //traverse tree
    node* q = NULL; //p parent

    while (p != NULL) //find location
    {
        if (p->word == word) //inc count
        {
            p->count++;

            cout << word << " "
                << p->count << endl;

            return;
        }

        q = p; 

        if (word < p->word) //move left
            p = p->left;
        else
            p = p->right; //move right
    }

    node* newNode = new node; //create node for word

    newNode->word = word; 

    if (root == NULL) 
    {
        root = newNode; //add word as root if empty
    }
    else
    {
        newNode->parent = q; //attatch to parent

        if (word < q->word)
            q->left = newNode;
        else
            q->right = newNode;
    }

    cout << word << " 1" << endl;
}

BST::node* BST::minimum(node* p)
{
    if (p == NULL) //empty check
        return NULL;

    while (p->left != NULL) //search for smallest by going left
        p = p->left;

    return p;
}

BST::node* BST::maximum(node* p)
{
    if (p == NULL) //empty check
        return NULL;

    while (p->right != NULL) //traverse right
        p = p->right;

    return p;
}

void BST::min()
{
    node* p = minimum(root); //find min node

    if (p == NULL)
        cout << endl;
    else
        cout << p->word << endl;
}

void BST::max()
{
    node* p = maximum(root); //find max node

    if (p == NULL)
        cout << endl;
    else
        cout << p->word << endl;
}

void BST::next(const string word)
{
    node* p = findNode(word); //find node

    if (p == NULL)
    {
        cout << endl;
        return;
    }

    node* q;

    if (p->right != NULL) //right subtree exists
    {
        q = minimum(p->right);
    }
    else
    {
        q = p->parent; //move til larger node is found

        while (q != NULL && p == q->right)
        {
            p = q;
            q = q->parent;
        }
    }

    if (q == NULL)
        cout << endl;
    else
        cout << q->word << endl;
}

void BST::prev(const string word)
{
    node* p = findNode(word); //find node

    if (p == NULL)
    {
        cout << endl;
        return;
    }

    node* q;

    if (p->left != NULL) //left subtree exists
    {
        q = maximum(p->left);
    }
    else
    {
        q = p->parent; //move til smaller node is found

        while (q != NULL && p == q->left)
        {
            p = q;
            q = q->parent;
        }
    }

    if (q == NULL)
        cout << endl;
    else
        cout << q->word << endl;
}

void BST::parent(const string word)
{
    node* p = findNode(word); //find node

    if (p == NULL || p->parent == NULL) //node not found or root
    {
        cout << endl;
        return;
    }

    cout << p->parent->word << endl; //output parent
}

void BST::child(const string word)
{
    node* p = findNode(word); //find node

    if (p == NULL)
    {
        cout << endl;
        return;
    }

    if (p->left != NULL) //find left child
        cout << p->left->word;
    else
        cout << "NULL"; //none

    cout << ", ";

    if (p->right != NULL) //find right child
        cout << p->right->word;
    else
        cout << "NULL"; //none

    cout << endl;
}

void BST::list()
{
    if (root == NULL) //no nodes
    {
        cout << "Set is empty" << endl;
        return;
    }

    cout << "Set contains: "; //recursive calls with format

    int itemNumber = 1;
    bool firstItem = true;

    listHelper(root, itemNumber, firstItem);

    cout << endl;
}

void BST::listHelper(node* p, int& itemNumber, bool& firstItem)
{
    if (p == NULL) //empty subtree
        return;

    // Left subtree

    listHelper(p->left, itemNumber, firstItem);

    // Current node

    if (!firstItem) //comma except first
        cout << ", ";

    cout << "(" << itemNumber << ") " //node info print
        << p->word << " "
        << p->count;

    firstItem = false;  //update number
    itemNumber++;

    // Right subtree

    listHelper(p->right, itemNumber, firstItem);
}

void BST::clearHelper(node* p)
{
    if (p == NULL) //subtree is empty
        return;

    clearHelper(p->left); //delete left subtree
    clearHelper(p->right); //delete right subtree

    delete p; //delete trash
}

void BST::clear()
{
    clearHelper(root); //delete nodes recursively
    root = NULL; //mark as empty
}

void BST::remove(const string word)
{
    node* p = findNode(word); //find node

    if (p == NULL) //not found
        return;

    // Multiple occurrences reduce by 1
    if (p->count > 1)
    {
        p->count--;
        cout << word << " " << p->count << endl;
        return;
    }

    // Two children
    if (p->left != NULL && p->right != NULL)
    {
        node* s = minimum(p->right);

        p->word = s->word;
        p->count = s->count;

        p = s; // delete successor instead
    }

    // Now p has possiblt one child

    node* child;

    if (p->left != NULL)
        child = p->left;
    else
        child = p->right;

    if (child != NULL)
        child->parent = p->parent; //update child pointer

    if (p->parent == NULL)
    {
        root = child; //update root pointer
    }
    else if (p == p->parent->left)
    {
        p->parent->left = child; //reconnect left child w pointer
    }
    else
    {
        p->parent->right = child; //reconnect right child w pointer
    }

    delete p; //delete trash

    cout << word << " 0" << endl; //show word count
}
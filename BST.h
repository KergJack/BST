// This class gives the outline for the binary search tree and our main methods which will be used
// EECS 2510
// Author:    Jack Kerg, University of Toledo
// Date:      September 20, 2026



#pragma once



#include <string>

using namespace std;


class BST
	
{
	
public:
	
		BST(); // Constructor

		~BST(); // Destructor

		void insert(const string word); // Insert a word
	
		void remove(const string word); // Delete a word
	
		void search(const string word); //search for word
	
		void next(const string word); //go to the next word in list
	
		void prev(const string word); //go to previous word in list
	
		void parent(const string word); //find parent to node
	
		void child(const string word); //find child to node
	
		void min(); //fist value in list
	
		void max(); //last value in list
	
		void list(); //write list
	
		void clear(); //empty list
	
private:
	

		
		struct node //node creator
		
	{
		
			string word; //node name
		
			int count = 1; //node occurance number
		
			node * left = NULL; //node left pointer
		
			node * right = NULL; //node right pointer
		
			node * parent = NULL; //node parent
		
	};
	
		node * root = NULL;
	
		node * findNode(const string word); //search for node with word in list
	
		node * minimum(node * p); //leftmost node
	
		node * maximum(node * p); //rightmost node
	
		void listHelper(node * p, int& itemNumber, bool& firstItem); //recursive traversal
	
		void clearHelper(node * p); //recursive delete
	
};
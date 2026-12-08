// This class implements the binary search tree and the user can enter items into that will be  
// alphabetically sorted in and they can do different commands to effect the tree itself 
// such as printing it out or deleting the entire list and starting fresh
// the only way out of this program is to type quit
// EECS 2510
// Author:    Jack Kerg, University of Toledo
// Date:      September 20, 2026

#include <iostream> //importing
#include "BST.h"

using namespace std;

int main()
{
	BST myTree;
	string command;
	string word;

	while (cin >> command) //infinite loop while user enters commands
	{

		for (int i = 0; i < command.length(); i++)
		{
			command[i] = tolower(command[i]); //sets the command to be lowercase
		}

		if (command == "insert")
		{
			cin >> word;
			myTree.insert(word);
		}

		else if (command == "delete")
		{
			cin >> word;
			myTree.remove(word); //puts word into remove method
		}

		else if (command == "search")
		{
			cin >> word;
			myTree.search(word);
		}

		else if (command == "next") //checks if command is next
		{
			cin >> word;
			myTree.next(word);
		}

		else if (command == "prev")
		{
			cin >> word;
			myTree.prev(word); //puts word into prev method
		}

		else if (command == "parent")
		{
			cin >> word;
			myTree.parent(word); //puts word into parent method
		}

		else if (command == "child")
		{
			cin >> word;
			myTree.child(word);
		}

		else if (command == "min")
		{
			myTree.min();
		}

		else if (command == "max")
		{
			myTree.max();
		}

		else if (command == "list") //checks if command is list
		{
			myTree.list();
		}

		else if (command == "clear")
		{
			myTree.clear();
		}

		else if (command == "help") //displays help commands
		{
			cout << "Available Commands:\n";
			cout << "insert <string>\n";
			cout << "delete <string>\n";
			cout << "search <string>\n";
			cout << "min\n";
			cout << "max\n";
			cout << "next <string>\n";
			cout << "prev <string>\n";
			cout << "list\n";
			cout << "parent <string>\n";
			cout << "child <string>\n";
			cout << "clear\n";
			cout << "help\n";
			cout << "quit\n";
		}
		else if (command == "quit") //quit loop
		{
			return 0;
		}
	}

	return 0;
}
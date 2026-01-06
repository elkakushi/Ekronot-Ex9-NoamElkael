#include "BSNode.h"
#include <iostream>
#include "printTreeToFile.h"

using std::cout;
using std::endl;


BSNode::BSNode(const std::string& text)
{
	// constructor
	_data = text;
	_left = nullptr;
	_right = nullptr;
	_count = 1;
}

BSNode::BSNode(const BSNode& other)
{
	// copy constructor
	_data = other._data;
	_count = other._count;

	if (other._left != nullptr)
	{
		_left = new BSNode(*other._left);
	}
	else
	{
		_left = nullptr;
	}

	if (other._right != nullptr)
	{
		_right = new BSNode(*other._right);
	}
	else
	{
		_right = nullptr;
	}
}

BSNode::~BSNode()
{
	// destructor
	delete _left;
	delete _right;
}


BSNode& BSNode::operator=(const BSNode& other)
{
	// copy operator
	if (this != &other)
	{
		delete _left;
		delete _right;

		_data = other._data;
		_count = other._count;

		if (other._left != nullptr)
		{
			_left = new BSNode(*other._left);
		}
		else
		{
			_left = nullptr;
		}

		if (other._right != nullptr)
		{
			_right = new BSNode(*other._right);
		}
		else
		{
			_right = nullptr;
		}
	}
	return *this;
}

void BSNode::insert(const std::string& value)
{
	// inserts a value to the tree according to the BST rules.
	// inputs:
	// * value - the value were inserting to the tree.
	// outputs: 
	// * none.
	if (value == _data)
	{
		_count = _count + 1;
	}
	else if (value < _data)
	{
		if (_left != nullptr)
		{
			_left->insert(value);
		}
		else
		{
			_left = new BSNode(value);
		}
	}
	else
	{
		if (_right != nullptr)
		{
			_right->insert(value);
		}
		else
		{
			_right = new BSNode(value);
		}
	}
}

bool BSNode::search(const std::string& val) const
{
	// searches for a value in the tree.
	// inputs:
	// * val - the value were searching for.
	// outputs:
	// * true / false based on the search.
	if (val == _data)
	{
		return true;
	}
	if (val < _data)
	{
		if (_left != nullptr)
		{
			return _left->search(val);
		}
		return false;
	}
	else
	{
		if (_right != nullptr)
		{
			return _right->search(val);
		}
		return false;
	}
}

bool BSNode::isLeaf() const
{
	// checks if the node is a leaf or not.
	if (_left == nullptr && _right == nullptr)
	{
		return true;
	}
	return false;
}

// getters

const std::string& BSNode::getData() const
{
	return _data;
}

int BSNode::getCount() const
{
	return _count;
}

BSNode* BSNode::getLeft() const
{
	return _left;
}

BSNode* BSNode::getRight() const
{
	return _right;
}

int BSNode::getHeight() const
{
	int leftHeight = 0;
	int rightHeight = 0;

	if (_left != nullptr)
	{
		leftHeight = _left->getHeight();
	}
	if (_right != nullptr)
	{
		rightHeight = _right->getHeight();
	}

	if (leftHeight > rightHeight)
	{
		return leftHeight + 1;
	}
	else
	{
		return rightHeight + 1;
	}
}

int BSNode::getDepth(const BSNode& root) const
{
	return root.getCurrNodeDistFromInputNode(this);
}

int BSNode::getCurrNodeDistFromInputNode(const BSNode* node) const
{
	if (this == node)
	{
		return 0;
	}

	if (node->_data < _data && _left != nullptr)
	{
		return _left->getCurrNodeDistFromInputNode(node) + 1;
	}

	if (node->_data > _data && _right != nullptr)
	{
		return _right->getCurrNodeDistFromInputNode(node) + 1;
	}

	return -1;
}

void BSNode::printNodes() const
{
	// prints all nodes
	if (_left != nullptr)
	{
		_left->printNodes();
	}

	std::cout << _data << " " << _count << std::endl;

	if (_right != nullptr)
	{
		_right->printNodes();
	}
}


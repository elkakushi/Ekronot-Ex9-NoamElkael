#pragma once
#include <iostream>

template <typename T>
class BSNode {
public:
    BSNode(const T& data);
    BSNode(const BSNode& other);
    ~BSNode();

    void insert(const T& value);
    BSNode& operator=(const BSNode& other);

    bool isLeaf() const;
    const T& getData() const;
    int getCount() const;
    BSNode* getLeft() const;
    BSNode* getRight() const;

    bool search(const T& val) const;

    int getHeight() const;
    int getDepth(const BSNode& root) const;

    void printNodes() const;

private:
    T _data;
    BSNode* _left;
    BSNode* _right;

    int _count;
    int getCurrNodeDistFromInputNode(const BSNode* node) const;
};

template <typename T>
BSNode<T>::BSNode(const T& text)
{
    _data = text;
    _left = nullptr;
    _right = nullptr;
    _count = 1;
}

template <typename T>
BSNode<T>::BSNode(const BSNode& other)
{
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

template <typename T>
BSNode<T>::~BSNode()
{
    delete _left;
    delete _right;
}

template <typename T>
BSNode<T>& BSNode<T>::operator=(const BSNode& other)
{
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

template <typename T>
void BSNode<T>::insert(const T& value)
{
    if (value == _data)
    {
        _count++;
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

template <typename T>
bool BSNode<T>::search(const T& val) const
{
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

template <typename T>
bool BSNode<T>::isLeaf() const
{
    if (_left == nullptr && _right == nullptr)
    {
        return true;
    }
    return false;
}

template <typename T>
const T& BSNode<T>::getData() const
{
    return _data;
}

template <typename T>
int BSNode<T>::getCount() const
{
    return _count;
}

template <typename T>
BSNode<T>* BSNode<T>::getLeft() const
{
    return _left;
}

template <typename T>
BSNode<T>* BSNode<T>::getRight() const
{
    return _right;
}

template <typename T>
int BSNode<T>::getHeight() const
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

template <typename T>
int BSNode<T>::getDepth(const BSNode& root) const
{
    return root.getCurrNodeDistFromInputNode(this);
}

template <typename T>
int BSNode<T>::getCurrNodeDistFromInputNode(const BSNode* node) const
{
    if (this == node)
    {
        return 0;
    }

    if (node->_data < _data)
    {
        if (_left != nullptr)
        {
            return _left->getCurrNodeDistFromInputNode(node) + 1;
        }
    }

    if (node->_data > _data)
    {
        if (_right != nullptr)
        {
            return _right->getCurrNodeDistFromInputNode(node) + 1;
        }
    }

    return -1;
}

template <typename T>
void BSNode<T>::printNodes() const
{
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

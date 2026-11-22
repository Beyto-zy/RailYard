#include "WagonStack.h"

const int WagonStack::DEFAULT_CAPACITY;

WagonStack::WagonStack()
    : data(nullptr), capacity(0), top(-1)
{
    this->data = new int[DEFAULT_CAPACITY];
    this->capacity = DEFAULT_CAPACITY;
    // TODO: Allocate an array of DEFAULT_CAPACITY wagons. The stack is empty.
}

WagonStack::~WagonStack()
{   
    delete[] data;
    data = nullptr;
    // TODO: Free the array.
}

WagonStack::WagonStack(const WagonStack &other)
    : data(nullptr), capacity(0), top(-1)
{
    this->capacity = other.capacity;
    this->top = other.top;
    this->data = new int[capacity];

    for(int i = 0; i < size(); i++){
        this->data[i] = other.data[i];
    }
    // TODO: Deep copy: an array of its own with other.capacity elements and the same wagons.
}

WagonStack &WagonStack::operator=(const WagonStack &other)
{
    if (this == &other){
        return *this;
    }

    delete[] data;

    this->capacity = other.capacity;
    this->top = other.top;
    this->data = new int[capacity];

    for(int i = 0 ; i < size(); i++){
        this->data[i] = other.data[i];
    }
    return *this;
    // TODO: Deep copy. The old array must not leak, and s = s must change nothing.
}

bool WagonStack::isEmpty() const
{
    if(top != -1){
        return false;
    }
    // TODO
    return true;
}

int WagonStack::size() const
{
    return top+1;
    // TODO
}

void WagonStack::resize(int newCapacity)
{
    int* newData = new int[newCapacity];
    
    for(int i = 0; i < size() ; i++){
        newData[i] = data[i];
    }

    delete[] data;
    
    data = newData;
    capacity = newCapacity;
    // TODO: A new array of newCapacity elements with the same wagons at the same indices.
    //  Delete the old array.
}

void WagonStack::push(int wagon)
{   
    if(size() == capacity){
        resize(2*capacity);
    }

    top++;
    data[top] = wagon;
    // TODO: If the array is full, resize(2 * capacity) first. Then put the wagon on top.
}

bool WagonStack::pop(int &out)
{
    // TODO: Return false if empty. Otherwise write the top wagon into out and remove it.
    if(isEmpty()) return false;
    out = data[top--]; 
    return true;
}

bool WagonStack::peek(int &out) const
{
    // TODO: Return false if empty. Otherwise write the top wagon into out.
    if(isEmpty()) return false;
    out = data[top];
    return true;
}

int WagonStack::get(int i) const
{
    // TODO: The i-th wagon from the BOTTOM (0 = bottom).
    if(i < 0 || i > top){
        return -1;
    }
    return data[i];
}

int WagonStack::indexOf(int wagon) const
{
    // TODO: The position of the wagon from the BOTTOM, or -1 if it is not in the stack.
    for(int i = 0; i<size(); i++){
        if(data[i] == wagon){
            return i;
        }
    }
    return -1;
}

void WagonStack::clear()
{
    top = -1;
    // TODO: Remove all wagons. The capacity does not change.
}

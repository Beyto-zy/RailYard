#include "WagonQueue.h"

const int WagonQueue::DEFAULT_CAPACITY;

WagonQueue::WagonQueue()
    : data(nullptr), capacity(0), front(0), count(0)
{
    data = new int[DEFAULT_CAPACITY];
    capacity = DEFAULT_CAPACITY;
    // TODO: Allocate an array of DEFAULT_CAPACITY wagons. The queue is empty, front = 0.
}

WagonQueue::~WagonQueue()
{
    delete[] data;
    data = nullptr;
    // TODO: Free the array.
}

WagonQueue::WagonQueue(const WagonQueue &other)
    : data(nullptr), capacity(0), front(0), count(0)
{
    // TODO: Deep copy: an array of its own with other.capacity elements,
    //  the same wagons in the same order.
    this->capacity = other.capacity;
    this->front = other.front;
    this->count = other.count;
    this->data = new int[capacity];

    for(int i = 0; i < size(); i++){
        data[i] = other.data[(front+i)% other.capacity];
    }
    this->front = 0;
}

WagonQueue &WagonQueue::operator=(const WagonQueue &other)
{
    // TODO: Deep copy. The old array must not leak, and q = q must change nothing.
    if(this == &other) return *this;

    delete[] data;

    this->capacity = other.capacity;
    this->front = other.front;
    this->count = other.count;
    this->data = new int[capacity];

    for(int i = 0; i < size(); i++){
        data[i] = other.data[(front+i)% other.capacity];
    }
    this->front = 0;
    return *this;
}

bool WagonQueue::isEmpty() const
{
    if(count != 0) return false;
    // TODO
    return true;
}

int WagonQueue::size() const
{
    if(count != 0) return count;
    // TODO
    return 0;
}

void WagonQueue::resize(int newCapacity)
{
    int* newData = new int[newCapacity];
    for(int i = 0; i < count; i++){
        newData[i] = data[(front+i) % capacity];
    }
    delete[] data;

    data = newData;
    capacity = newCapacity;
    front = 0;
    // TODO: A new array of newCapacity elements. Copy the wagons IN QUEUE ORDER
    //  to indices 0 .. count-1 and set front = 0. Delete the old array.
}

void WagonQueue::enqueue(int wagon)
{
    if(count == capacity) resize(2*capacity);
    data[(front + count) % capacity] = wagon;
    count++; 
    // TODO: If the array is full, resize(2 * capacity) first.
    //  Then write the wagon at (front + count) % capacity.
}

bool WagonQueue::dequeue(int &out)
{
    // TODO: Return false if empty. Otherwise write the front wagon into out
    //  and move front one step (circularly).
    if(isEmpty()) return false;
    out = data[front];
    front = (front + 1) % capacity;
    count--;
    return true;
}

bool WagonQueue::peek(int &out) const
{
    // TODO: Return false if empty. Otherwise write the front wagon into out.
    if(isEmpty()) return false;
    out = data[front];
    return true;

}

int WagonQueue::get(int i) const
{
    // TODO: The i-th wagon from the FRONT (0 = front).
    if(i < 0 || i >= count) return -1;
    return data[(front+i) % capacity];
}

int WagonQueue::indexOf(int wagon) const
{
    // TODO: The position of the wagon from the FRONT, or -1 if it is not in the queue.
    for(int i = 0; i < size(); i++){
        if(data[(front+i) % capacity] == wagon) return i;
    }
    return -1;

}

void WagonQueue::clear()
{
    front = 0;
    count = 0;
    // TODO: count = 0 and front = 0. The capacity does not change.
}

#include "ch6_ch8_ch11_homework/QUEUE.h"
#include <sstream>

QUEUE::QUEUE(int m) : elems(new int[m]), max(m), size(0)
{
}

QUEUE::QUEUE(const QUEUE& q) : elems(new int[q.max]), max(q.max), size(q.size)
{
    for (int i = 0; i < size; i++)
        elems[i] = q.elems[i];
}

QUEUE::QUEUE(QUEUE&& q) noexcept : elems(q.elems), max(q.max), size(q.size)
{
    q.elems = nullptr;
    q.max = 0;
    q.size = 0;
}

QUEUE::operator int() const noexcept
{
    return size;
}

int QUEUE::capacity() const noexcept
{
    return max;
}

QUEUE& QUEUE::operator<<(int e)
{
    if (size >= max)
        throw std::string("QUEUE is full!");
    elems[size++] = e;
    return *this;
}

QUEUE& QUEUE::operator>>(int& e)
{
    if (size <= 0)
        throw std::string("QUEUE is empty!");
    e = elems[0];
    for (int i = 0; i < size - 1; i++)
        elems[i] = elems[i + 1];
    size--;
    return *this;
}

QUEUE& QUEUE::operator=(const QUEUE& q)
{
    if (this != &q)
    {
        delete[] elems;
        max = q.max;
        size = q.size;
        elems = new int[max];
        for (int i = 0; i < size; i++)
            elems[i] = q.elems[i];
    }
    return *this;
}

QUEUE& QUEUE::operator=(QUEUE&& q) noexcept
{
    if (this != &q)
    {
        delete[] elems;
        elems = q.elems;
        max = q.max;
        size = q.size;
        q.elems = nullptr;
        q.max = 0;
        q.size = 0;
    }
    return *this;
}

std::string QUEUE::toString()
{
    std::ostringstream oss;
    for (int i = 0; i < size; i++)
    {
        if (i != 0)
            oss << " ";
        oss << elems[i];
    }
    return oss.str();
}

QUEUE::~QUEUE()
{
    delete[] elems;
    elems = nullptr;
    max = 0;
    size = 0;
}

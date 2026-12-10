#include "ch4_homework/MyArray.h"
#include <sstream>

MyArray::MyArray(int size) : p(new int[size]), size(size)
{
}

MyArray::MyArray(const MyArray& a) : p(new int[a.size]), size(a.size)
{
    for (int i = 0; i < size; i++)
        p[i] = a.p[i];
}

MyArray::MyArray(MyArray&& a) noexcept : p(a.p), size(a.size)
{
    a.p = nullptr;
    a.size = 0;
}

MyArray& MyArray::operator=(const MyArray& a)
{
    if (this != &a)
    {
        delete[] p;
        size = a.size;
        p = new int[size];
        for (int i = 0; i < size; i++)
            p[i] = a.p[i];
    }
    return *this;
}

MyArray& MyArray::operator=(MyArray&& a) noexcept
{
    if (this != &a)
    {
        delete[] p;
        p = a.p;
        size = a.size;
        a.p = nullptr;
        a.size = 0;
    }
    return *this;
}

int MyArray::length() const noexcept
{
    return size;
}

std::string MyArray::toString() const
{
    std::ostringstream oss;
    for (int i = 0; i < size; i++)
    {
        if (i != 0)
            oss << " ";
        oss << p[i];
    }
    return oss.str();
}

bool MyArray::equals(const MyArray& a) const
{
    if (size != a.size)
        return false;
    for (int i = 0; i < size; i++)
        if (p[i] != a.p[i])
            return false;
    return true;
}

MyArray::~MyArray()
{
    delete[] p;
    p = nullptr;
    size = 0;
}

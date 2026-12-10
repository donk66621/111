#include "ch6_ch8_ch11_homework/DUALQUEUE.h"
#include <string>
#include <utility>

DUALQUEUE::DUALQUEUE(int m) : QUEUE(m), q(m)
{
}

DUALQUEUE::DUALQUEUE(const DUALQUEUE& s) : QUEUE(s), q(s.q)
{
}

DUALQUEUE::DUALQUEUE(DUALQUEUE&& s) noexcept : QUEUE(std::move(s)), q(std::move(s.q))
{
}

int DUALQUEUE::capacity() const noexcept
{
    return QUEUE::capacity() + q.capacity();
}

DUALQUEUE::operator int() const noexcept
{
    return QUEUE::operator int() + q.operator int();
}

DUALQUEUE& DUALQUEUE::operator<<(int e)
{
    // 入队列满
    if (QUEUE::operator int() >= QUEUE::capacity())
    {
        // 出队列非空，无法搬移，说明双队列已满
        if (q.operator int() > 0)
            throw std::string("DUALQUEUE is full!");
        // 把入队列全部搬到出队列
        int x;
        while (QUEUE::operator int() > 0)
        {
            QUEUE::operator>>(x);
            q << x;
        }
    }
    QUEUE::operator<<(e);
    return *this;
}

DUALQUEUE& DUALQUEUE::operator>>(int& e)
{
    // 出队列为空，先把入队列全部搬到出队列
    if (q.operator int() == 0)
    {
        int x;
        while (QUEUE::operator int() > 0)
        {
            QUEUE::operator>>(x);
            q << x;
        }
    }
    // 搬完还是空，说明双队列为空
    if (q.operator int() == 0)
        throw std::string("DUALQUEUE is empty!");
    q >> e;
    return *this;
}

DUALQUEUE& DUALQUEUE::operator=(const DUALQUEUE& s)
{
    if (this != &s)
    {
        QUEUE::operator=(s);
        q = s.q;
    }
    return *this;
}

DUALQUEUE& DUALQUEUE::operator=(DUALQUEUE&& s) noexcept
{
    if (this != &s)
    {
        QUEUE::operator=(std::move(s));
        q = std::move(s.q);
    }
    return *this;
}

std::string DUALQUEUE::toString()
{
    std::string inStr = QUEUE::toString();
    std::string outStr = q.toString();
    if (outStr.empty())
        return inStr;
    if (inStr.empty())
        return outStr;
    return outStr + " " + inStr;
}

DUALQUEUE::~DUALQUEUE() noexcept
{
}

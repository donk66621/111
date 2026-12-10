#pragma once
#include <string>

/**
 * 动态整型数组
 */
class MyArray
{
    int* p;     // 存放数组元素
    int  size;  // 数组实际元素个数

public:
    MyArray(int size);                        // 初始化数组：数组大小为size
    MyArray(const MyArray& a);                // 深拷贝构造
    MyArray(MyArray&& a) noexcept;            // 移动构造
    MyArray& operator=(const MyArray& a);     // 深拷贝赋值
    MyArray& operator=(MyArray&& a) noexcept; // 移动赋值
    virtual ~MyArray();                       // 析构

    int length() const noexcept;              // 返回元素个数
    int& operator[](int i) { return p[i]; }              // 非const访问
    const int& operator[](int i) const { return p[i]; }  // const访问
    std::string toString() const;             // 内容转成字符串 "1 2 3 4 5"
    bool equals(const MyArray& a) const;      // 内容是否相等

    // 返回内部指针，仅用于测试
    const int* const getP() const { return p; }
};

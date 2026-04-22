#pragma once
// NumberArray.h
// NumberArray Class Declaration
// CSC 222 - Introduction to Classes Project 2

#ifndef NUMBERARRAY_H
#define NUMBERARRAY_H
using namespace std;

class NumberArray
{
public:
    // Static class constant: default array size
    static const int MAX_SIZE = 10;

private:
    int     size;   // number of elements in the array
    double* data;   // pointer to dynamically allocated array

public:
    // Constructor / Destructor
    NumberArray(int size = MAX_SIZE);
    ~NumberArray();

    // Mutator
    void setNumber(int index, double value);

    // Accessor
    double getNumber(int index) const;

    // Size accessor (inline)
    int getSize() const { return size; }

    // Statistical functions (computed dynamically)
    double getMin()     const;
    double getMax()     const;
    double getAverage() const;

    // Print function
    void print() const;
};

#endif // NUMBERARRAY_H
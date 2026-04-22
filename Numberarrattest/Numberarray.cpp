#include "Numberarray.h"
// NumberArray.cpp
// NumberArray Class Implementation
// CSC 222 - Introduction to Classes

#include "NumberArray.h"
#include <iostream>
#include <iomanip>
using namespace std;

// Static default value returned when an index is out of bounds
static const double INVALID_INDEX_DEFAULT = 0.0;

// Constructor
NumberArray::NumberArray(int sz)
{
    // Ensure a positive size; fall back to MAX_SIZE if invalid
    if (sz < 1)
        size = MAX_SIZE;
    else
        size = sz;

    // Dynamically allocate the array and initialize every element to 0.0
    data = new double[size];
    for (int i = 0; i < size; i++)
        data[i] = 0.0;
}
// Destructor
NumberArray::~NumberArray()
{
    delete[] data;
    data = nullptr;
    cout << "[Destructor] NumberArray of size " << size
        << " has been destroyed and memory released.\n";
}

// Mutator: setNumber
void NumberArray::setNumber(int index, double value)
{
    if (index < 0 || index >= size)
    {
        cout << "[setNumber] Index " << index
            << " is out of bounds (valid range: 0 to " << size - 1
            << "). Value not stored.\n";
        return;
    }
    data[index] = value;
}
// Accessor: getNumber
double NumberArray::getNumber(int index) const
{
    if (index < 0 || index >= size)
    {
        cout << "[getNumber] Index " << index
            << " is out of bounds (valid range: 0 to " << size - 1
            << "). Returning default value " << INVALID_INDEX_DEFAULT << ".\n";
        return INVALID_INDEX_DEFAULT;
    }
    return data[index];
}

// Statistical functions (all computed dynamically)
double NumberArray::getMin() const
{
    double min = data[0];
    for (int i = 1; i < size; i++)
        if (data[i] < min)
            min = data[i];
    return min;
}

double NumberArray::getMax() const
{
    double max = data[0];
    for (int i = 1; i < size; i++)
        if (data[i] > max)
            max = data[i];
    return max;
}

double NumberArray::getAverage() const
{
    double sum = 0.0;
    for (int i = 0; i < size; i++)
        sum += data[i];
    return sum / size;
}
// Print function
void NumberArray::print() const
{
    cout << fixed << setprecision(2);
    cout << "Array (" << size << " elements): [ ";
    for (int i = 0; i < size; i++)
    {
        cout << data[i];
        if (i < size - 1)
            cout << ", ";
    }
    cout << " ]\n";
}
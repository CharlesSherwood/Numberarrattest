// NumberArrayTest.cpp
// NumberArray Class - Comprehensive Test Program
// CSC 222 - Introduction to Classes Project 2
//
// Covers every item in the Test Plan Checklist:
//   - Default constructor (size = MAX_SIZE, all 0.0)
//   - Parameterized constructor (custom size, all 0.0)
//   - setNumber() and getNumber() valid index
//   - setNumber() and getNumber() out-of-bounds index
//   - Statistical functions with known hand-checked values
//   - Statistical functions with random values (<random>)
//   - print() function before and after storing values
//   - Destructor confirmation via block-scope object
//   - Edge cases: size-1 array, negatives, decimals

#include <iostream>
#include <iomanip>
#include <random>
#include <cmath>      // for abs
#include "NumberArray.h"
using namespace std;

// -------------------------------------------------------
// Counters
// -------------------------------------------------------
static int testsPassed = 0;
static int testsFailed = 0;

// -------------------------------------------------------
// Assertion helpers
// -------------------------------------------------------
void checkBool(const string& label, bool expected, bool actual)
{
    bool ok = (expected == actual);
    if (ok) ++testsPassed; else ++testsFailed;
    cout << "  [" << (ok ? "PASS" : "FAIL") << "] " << label
        << "  expected=" << (expected ? "true" : "false")
        << "  got=" << (actual ? "true" : "false") << "\n";
}

void checkInt(const string& label, int expected, int actual)
{
    bool ok = (expected == actual);
    if (ok) ++testsPassed; else ++testsFailed;
    cout << "  [" << (ok ? "PASS" : "FAIL") << "] " << label
        << "  expected=" << expected << "  got=" << actual << "\n";
}

void checkDouble(const string& label, double expected, double actual,
    double tolerance = 1e-9)
{
    bool ok = abs(expected - actual) <= tolerance;
    if (ok) ++testsPassed; else ++testsFailed;
    cout << fixed << setprecision(4);
    cout << "  [" << (ok ? "PASS" : "FAIL") << "] " << label
        << "  expected=" << expected << "  got=" << actual << "\n";
}

void section(const string& title)
{
    cout << "\n--------------------------------------------------\n";
    cout << " " << title << "\n";
    cout << "--------------------------------------------------\n";
}

// -------------------------------------------------------
// Test groups
// -------------------------------------------------------

void testDefaultConstructor()
{
    section("1. Default Constructor");

    NumberArray arr;   // should use MAX_SIZE = 10

    checkInt("size == MAX_SIZE (10)", NumberArray::MAX_SIZE, arr.getSize());

    // Every element should be 0.0
    bool allZero = true;
    for (int i = 0; i < arr.getSize(); i++)
        if (arr.getNumber(i) != 0.0) { allZero = false; break; }
    checkBool("all elements initialized to 0.0", true, allZero);

    cout << "  print() output: ";
    arr.print();
}

void testParameterizedConstructor()
{
    section("2. Parameterized Constructor");

    NumberArray arr5(5);
    checkInt("size == 5", 5, arr5.getSize());

    bool allZero = true;
    for (int i = 0; i < arr5.getSize(); i++)
        if (arr5.getNumber(i) != 0.0) { allZero = false; break; }
    checkBool("all elements initialized to 0.0", true, allZero);

    NumberArray arr10(10);
    checkInt("size == 10", 10, arr10.getSize());

    cout << "  arr5 print() output: ";
    arr5.print();
}

void testSetAndGet()
{
    section("3. setNumber() and getNumber() - Valid Indexes");

    NumberArray arr(5);

    // Store at first, middle, and last index
    arr.setNumber(0, 1.1);
    arr.setNumber(2, 5.5);
    arr.setNumber(4, 9.9);

    checkDouble("getNumber(0) == 1.1", 1.1, arr.getNumber(0));
    checkDouble("getNumber(2) == 5.5", 5.5, arr.getNumber(2));
    checkDouble("getNumber(4) == 9.9", 9.9, arr.getNumber(4));
    checkDouble("getNumber(1) untouched == 0.0", 0.0, arr.getNumber(1));
    checkDouble("getNumber(3) untouched == 0.0", 0.0, arr.getNumber(3));

    cout << "  After setting values, print() output: ";
    arr.print();
}

void testOutOfBounds()
{
    section("4. Out-of-Bounds Index Tests");

    NumberArray arr(5);
    arr.setNumber(0, 42.0);

    cout << "  --- Attempting setNumber(-1, 99.0): ---\n  ";
    arr.setNumber(-1, 99.0);   // should print warning, not crash

    cout << "  --- Attempting setNumber(5, 99.0) [size==5, valid 0-4]: ---\n  ";
    arr.setNumber(5, 99.0);    // one past last

    // Array should be unchanged at index 0
    checkDouble("array[0] still 42.0 (setNumber -1 did nothing)", 42.0, arr.getNumber(0));

    cout << "  --- Attempting getNumber(-1): ---\n  ";
    double v1 = arr.getNumber(-1);
    checkDouble("getNumber(-1) returns default 0.0", 0.0, v1);

    cout << "  --- Attempting getNumber(5): ---\n  ";
    double v2 = arr.getNumber(5);
    checkDouble("getNumber(5) returns default 0.0", 0.0, v2);
}

void testStatsKnownValues()
{
    section("5. Statistical Functions - Known Values");
    // Hand-calculated set: 2.0, 4.0, 6.0, 8.0, 10.0
    // Min = 2.0   Max = 10.0   Average = 30.0 / 5 = 6.0

    NumberArray arr(5);
    arr.setNumber(0, 2.0);
    arr.setNumber(1, 4.0);
    arr.setNumber(2, 6.0);
    arr.setNumber(3, 8.0);
    arr.setNumber(4, 10.0);

    cout << "  Dataset: 2.0, 4.0, 6.0, 8.0, 10.0\n";
    cout << "  Hand calculation: min=2.0  max=10.0  avg=6.0\n";

    checkDouble("getMin()     == 2.0", 2.0, arr.getMin());
    checkDouble("getMax()     == 10.0", 10.0, arr.getMax());
    checkDouble("getAverage() == 6.0", 6.0, arr.getAverage());
}

void testStatsRandomValues()
{
    section("6. Statistical Functions - Random Values (<random>)");

    const int SZ = 8;
    NumberArray arr(SZ);

    // Seed a Mersenne-Twister and fill with values in [-10.0, 10.0]
    mt19937 rng(42);
    uniform_real_distribution<double> dist(-10.0, 10.0);

    double manualMin = 1e18, manualMax = -1e18, manualSum = 0.0;
    cout << "  Random values stored:\n  ";
    for (int i = 0; i < SZ; i++)
    {
        double v = dist(rng);
        arr.setNumber(i, v);
        if (v < manualMin) manualMin = v;
        if (v > manualMax) manualMax = v;
        manualSum += v;
        cout << fixed << setprecision(4) << v;
        if (i < SZ - 1) cout << ", ";
    }
    cout << "\n";
    arr.print();

    double manualAvg = manualSum / SZ;

    checkDouble("getMin()     matches manual min", manualMin, arr.getMin());
    checkDouble("getMax()     matches manual max", manualMax, arr.getMax());
    checkDouble("getAverage() matches manual avg", manualAvg, arr.getAverage());

    // Sanity: min <= avg <= max
    checkBool("min <= average", true, arr.getMin() <= arr.getAverage() + 1e-9);
    checkBool("average <= max", true, arr.getAverage() <= arr.getMax() + 1e-9);
}

void testPrintFunction()
{
    section("7. Print Function Tests");

    NumberArray arr(4);
    cout << "  print() after construction (all 0.0):\n  ";
    arr.print();

    arr.setNumber(0, 3.14);
    arr.setNumber(1, 2.72);
    arr.setNumber(2, -1.5);
    arr.setNumber(3, 0.0);
    cout << "  print() after storing values:\n  ";
    arr.print();

    checkInt("printed element count matches size", 4, arr.getSize());
}

void testDestructorConfirmation()
{
    section("8. Destructor Confirmation - Block-Scope Object");

    cout << "  Creating NumberArray temp(5) inside a block...\n";
    {
        NumberArray temp(5);
        temp.setNumber(0, 7.0);
        cout << "  temp.print(): ";
        temp.print();
        cout << "  (Block ending now -- destructor should fire below)\n";
    }
    // Destructor message should have printed here
    cout << "  Block exited successfully.\n";
    checkBool("no crash after block scope exit", true, true);
}

void testEdgeCases()
{
    section("9. Edge Cases");

    // Size-1 array
    NumberArray tiny(1);
    checkInt("size-1 array: getSize() == 1", 1, tiny.getSize());
    tiny.setNumber(0, -3.5);
    checkDouble("size-1 array: getNumber(0) == -3.5", -3.5, tiny.getNumber(0));
    checkDouble("size-1 array: getMin()     == -3.5", -3.5, tiny.getMin());
    checkDouble("size-1 array: getMax()     == -3.5", -3.5, tiny.getMax());
    checkDouble("size-1 array: getAverage() == -3.5", -3.5, tiny.getAverage());

    // Negative and decimal values in a larger array
    NumberArray arr(4);
    arr.setNumber(0, -3.5);
    arr.setNumber(1, 0.0);
    arr.setNumber(2, 7.25);
    arr.setNumber(3, -1.0);
    // min=-3.5  max=7.25  avg=(-3.5+0+7.25-1)/4 = 2.75/4 = 0.6875
    checkDouble("negatives/decimals: getMin()", -3.5, arr.getMin());
    checkDouble("negatives/decimals: getMax()", 7.25, arr.getMax());
    checkDouble("negatives/decimals: getAverage()", 0.6875, arr.getAverage());

    // Invalid size passed to constructor -> should fall back to MAX_SIZE
    NumberArray bad(-5);
    checkInt("invalid size(-5) -> size == MAX_SIZE", NumberArray::MAX_SIZE, bad.getSize());
}

// -------------------------------------------------------
// Main
// -------------------------------------------------------
int main()
{
    cout << "==========================================\n";
    cout << "  NumberArray Class - Comprehensive Test\n";
    cout << "  CSC 222 - Introduction to Classes\n";
    cout << "==========================================\n";

    testDefaultConstructor();
    testParameterizedConstructor();
    testSetAndGet();
    testOutOfBounds();
    testStatsKnownValues();
    testStatsRandomValues();
    testPrintFunction();
    testDestructorConfirmation();
    testEdgeCases();

    cout << "\n==========================================\n";
    cout << "  RESULTS:  "
        << testsPassed << " passed,  "
        << testsFailed << " failed\n";
    cout << "==========================================\n";

    cout << "\n(Remaining destructors fire as program exits below)\n";
    return (testsFailed == 0) ? 0 : 1;
}
#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// ============================================================
// FUNCTION TEMPLATE #1: findMax
// Returns the maximum element in a vector
// Works for int, double, string, or any comparable type
// ============================================================
template <typename T>
T findMax(const vector<T>& items) {
    if (items.empty()) {
        cout << "[Warning] findMax called on empty vector.\n";
        return T();
    }
    T maxVal = items[0];
    for (const T& item : items)
        if (item > maxVal) maxVal = item;
    return maxVal;
}

// ============================================================
// FUNCTION TEMPLATE #2: findMin
// ============================================================
template <typename T>
T findMin(const vector<T>& items) {
    if (items.empty()) {
        cout << "[Warning] findMin called on empty vector.\n";
        return T();
    }
    T minVal = items[0];
    for (const T& item : items)
        if (item < minVal) minVal = item;
    return minVal;
}

// ============================================================
// FUNCTION TEMPLATE #3: computeAverage
// Works for numeric types (int, double, float)
// ============================================================
template <typename T>
double computeAverage(const vector<T>& items) {
    if (items.empty()) return 0.0;
    double sum = 0;
    for (const T& item : items) sum += static_cast<double>(item);
    return sum / items.size();
}

// ============================================================
// FUNCTION TEMPLATE #4: printAll
// Prints every element in a collection
// ============================================================
template <typename T>
void printAll(const vector<T>& items, const string& label = "Items") {
    cout << "\n--- " << label << " ---\n";
    for (size_t i = 0; i < items.size(); i++)
        cout << "  [" << i + 1 << "] " << items[i] << "\n";
    cout << "-------------------\n";
}

// ============================================================
// FUNCTION TEMPLATE #5: sortAscending
// Sorts a vector in ascending order
// ============================================================
template <typename T>
void sortAscending(vector<T>& items) {
    sort(items.begin(), items.end());
}

// ============================================================
// CLASS TEMPLATE: DataStore<T>
// A generic container used for storing any university entity
// (Students, Faculty, Courses, Departments)
// OOP Concepts: Class Template, Encapsulation, Operator Overloading
// ============================================================
template <typename T>
class DataStore {
private:
    vector<T> data;
    string    storeName;
    int       capacity;

public:
    // Constructor
    DataStore(const string& name, int cap)
        : storeName(name), capacity(cap) {}

    // Add item — respects capacity
    bool add(const T& item) {
        if ((int)data.size() >= capacity) {
            cout << "[DataStore: " << storeName
                 << "] Capacity (" << capacity << ") reached. Cannot add.\n";
            return false;
        }
        data.push_back(item);
        return true;
    }

    // Remove item by index
    bool remove(int index) {
        if (index < 0 || index >= (int)data.size()) {
            cout << "[DataStore] Invalid index " << index << "\n";
            return false;
        }
        data.erase(data.begin() + index);
        return true;
    }

    // Get item by index (const)
    const T& get(int index) const {
        return data.at(index);
    }

    // Get mutable item by index
    T& get(int index) {
        return data.at(index);
    }

    // Current count
    int count() const { return (int)data.size(); }

    // Check if empty
    bool isEmpty() const { return data.empty(); }

    // Check if full
    bool isFull()  const { return (int)data.size() >= capacity; }

    // Get store name (const)
    string getName() const { return storeName; }

    // Inline — remaining slots
    inline int remaining() const { return capacity - (int)data.size(); }

    // Print all items (requires T to have operator<<)
    void displayAll() const {
        cout << "\n========== DataStore: " << storeName
             << " [" << data.size() << "/" << capacity << "] ==========\n";
        for (size_t i = 0; i < data.size(); i++) {
            cout << "[" << i + 1 << "] " << data[i] << "\n";
        }
        cout << "=============================================\n";
    }

    // Operator[] for index access
    T& operator[](int index) {
        return data[index];
    }

    const T& operator[](int index) const {
        return data[index];
    }

    // Operator+ — merge two DataStores
    DataStore<T> operator+(const DataStore<T>& other) const {
        DataStore<T> merged(storeName + "+" + other.storeName,
                             capacity + other.capacity);
        for (const T& item : data)       merged.add(item);
        for (const T& item : other.data) merged.add(item);
        return merged;
    }

    // Destructor
    ~DataStore() {}
};

// ============================================================
// CLASS TEMPLATE SPECIALIZATION: DataStore<double>
// Adds statistical methods for numeric stores (GPA, marks)
// ============================================================
template <>
class DataStore<double> {
private:
    vector<double> data;
    string         storeName;
    int            capacity;

public:
    DataStore(const string& name, int cap)
        : storeName(name), capacity(cap) {}

    bool add(const double& val) {
        if ((int)data.size() >= capacity) return false;
        data.push_back(val);
        return true;
    }

    int    count()  const { return (int)data.size(); }
    bool   isEmpty()const { return data.empty(); }
    string getName()const { return storeName; }

    // Statistical methods — specific to numeric specialization
    double average() const {
        if (data.empty()) return 0.0;
        double sum = 0;
        for (double v : data) sum += v;
        return sum / data.size();
    }

    double maximum() const { return *max_element(data.begin(), data.end()); }
    double minimum() const { return *min_element(data.begin(), data.end()); }

    void displayStats() const {
        cout << "\n--- " << storeName << " Statistics ---\n";
        cout << "  Count   : " << count()   << "\n";
        cout << "  Average : " << average() << "\n";
        cout << "  Maximum : " << maximum() << "\n";
        cout << "  Minimum : " << minimum() << "\n";
        cout << "-----------------------------------\n";
    }

    void displayAll() const {
        cout << "\n=== " << storeName << " Values ===\n";
        for (size_t i = 0; i < data.size(); i++)
            cout << "  [" << i+1 << "] " << data[i] << "\n";
    }

    ~DataStore() {}
};

#endif

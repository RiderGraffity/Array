#pragma once
#include <iostream>
using namespace std;

class DynamicArray {
private:
    int* data;
    int length;
    int capacityVal;

    void resize(int newCapacity) {
        int* newData = new int[newCapacity];
        for (int i = 0; i < length; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacityVal = newCapacity;
    }

public:
    DynamicArray() : data(nullptr), length(0), capacityVal(0) {}

    DynamicArray(int capacity) : length(0), capacityVal(capacity) {
        if (capacity < 0) capacityVal = 0;
        data = (capacityVal > 0) ? new int[capacityVal] : nullptr;
    }

    DynamicArray(const DynamicArray& other)
        : length(other.length), capacityVal(other.capacityVal) {
        if (other.data != nullptr && other.capacityVal > 0) {
            data = new int[other.capacityVal];
            for (int i = 0; i < other.length; i++) {
                data[i] = other.data[i];
            }
        }
        else {
            data = nullptr;
            length = 0;
            capacityVal = 0;
        }
    }

    DynamicArray(DynamicArray&& other) noexcept
        : data(other.data), length(other.length), capacityVal(other.capacityVal) {
        other.data = nullptr;
        other.length = 0;
        other.capacityVal = 0;
    }

    ~DynamicArray() {
        delete[] data;
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) return *this;
        delete[] data;
        length = other.length;
        capacityVal = other.capacityVal;

        if (other.data != nullptr && other.capacityVal > 0) {
            data = new int[other.capacityVal];
            for (int i = 0; i < other.length; i++) {
                data[i] = other.data[i];
            }
        }
        else {
            data = nullptr;
            length = 0;
            capacityVal = 0;
        }

        return *this;
    }

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this == &other) return *this;
        delete[] data;
        data = other.data;
        length = other.length;
        capacityVal = other.capacityVal;
        other.data = nullptr;
        other.length = 0;
        other.capacityVal = 0;

        return *this;
    }

    void add(int value) {
        if (length >= capacityVal) {
            int newCap = (capacityVal == 0) ? 1 : capacityVal * 2;
            resize(newCap);
        }
        data[length++] = value;
    }

    void remove(int index) {
        if (index < 0 || index >= length) {
            cout << "ERROR index" << endl;
            return;
        }
        for (int i = index; i < length - 1; i++) {
            data[i] = data[i + 1];
        }
        length--;
    }

    int get(int index) const {
        if (index < 0 || index >= length) {
            cout << "ERROR index" << endl;
            return 0;
        }
        return data[index];
    }

    int size() const {
        return length;
    }

    int capacity() const {
        return capacityVal;
    }

    void print() const {
        cout << "[";
        for (int i = 0; i < length; i++) {
            cout << data[i];
            if (i != length - 1) cout << ", ";
        }
        cout << "]" << endl;
    }

    int& operator[](int index) {
        if (index < 0 || index >= length) {
            cout << "ERROR index" << endl;
            static int dummy = 0;
            return dummy;
        }
        return data[index];
    }

    const int& operator[](int index) const {
        if (index < 0 || index >= length) {
            cout << "ERROR index" << endl;
            static int dummy = 0;
            return dummy;
        }
        return data[index];
    }

    DynamicArray operator+(const DynamicArray& other) const {
        DynamicArray result(length + other.length);
        for (int i = 0; i < length; i++) {
            result.add(data[i]);
        }
        for (int i = 0; i < other.length; i++) {
            result.add(other.data[i]);
        }
        return result;
    }

    DynamicArray& operator+=(int value) {
        add(value);
        return *this;
    }

    bool operator==(const DynamicArray& other) const {
        if (length != other.length) return false;
        for (int i = 0; i < length; i++) {
            if (data[i] != other.data[i]) return false;
        }
        return true;
    }
};
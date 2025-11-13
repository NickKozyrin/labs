#include <iostream>
#include <stdexcept>
#include <algorithm>

class Array {
private:
    int* data;
    size_t size;

    void swap(Array& other) {
        std::swap(data, other.data);
        std::swap(size, other.size);
    }

public:
    explicit Array(size_t size = 0) : size(size), data(size ? new int[size]() : nullptr) {
        if (size != 0 && data == nullptr) {
            throw std::bad_alloc();
        }
    }

    Array(const Array& other) : size(other.size), data(other.size ? new int[other.size] : nullptr) {
        if (size != 0 && data == nullptr) {
            throw std::bad_alloc();
        }
        std::copy(other.data, other.data + size, data);
    }

    Array& operator=(const Array& other) {
        if (this != &other) {
            Array temp(other);
            swap(temp);
        }
        return *this;
    }

    ~Array() {
        delete[] data;
    }

    int& operator[](size_t index) {
        if (index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    const int& operator[](size_t index) const {
        if (index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    size_t getSize() const {
        return size;
    }

    void resize(size_t newSize) {
        if (newSize == size) {
            return;
        }

        int* newData = newSize ? new int[newSize]() : nullptr;
        if (newSize != 0 && newData == nullptr) {
            throw std::bad_alloc();
        }

        size_t minSize = std::min(newSize, size);
        std::copy(data, data + minSize, newData);

        delete[] data;
        data = newData;
        size = newSize;
    }

    void fill(int value) {
        std::fill(data, data + size, value);
    }

    void print() const {
        std::cout << "[ ";
        for (size_t i = 0; i < size; ++i)
            std::cout << data[i] << " ";
        std::cout << "]\n";
    }

    void clear() {
        delete[] data;
        data = nullptr;
        size = 0;
    }
};


int main() {
    
    Array arr1(5);
    arr1.fill(1);
    std::cout << "Array arr1: ";
    arr1.print();
    
    
    arr1[2] = 3;
    std::cout << "Array arr1 after modification: ";
    arr1.print();

    
    Array arr2 = arr1;
    std::cout << "Array arr2 (copy of arr1): ";
    arr2.print();

    
    arr2.resize(7);
    std::cout << "Array arr2 after resize: ";
    arr2.print();

    
    Array arr3;
    arr3 = arr1;
    std::cout << "Array arr3 (assigned from arr1): ";
    arr3.print();

    
    arr3.resize(3);
    std::cout << "Array arr3 after resize to smaller size: ";
    arr3.print();

    
    arr3.fill(5);
    std::cout << "Array arr3 after fill with 5: ";
    arr3.print();

    
    arr3.clear();
    std::cout << "Array arr3 after clear: ";
    arr3.print();

    
    Array arr4(0);
    std::cout << "Array arr4 (size 0): ";
    arr4.print();

    
    arr4.resize(4);
    arr4.fill(10);
    std::cout << "Array arr4 after resize and fill: ";
    arr4.print();

    return 0;
}
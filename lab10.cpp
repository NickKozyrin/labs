#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <map>

class ArrayProcessor {
private:
    std::vector<int> data;

    void generateRandomArray(int size) {
        data.resize(size);
        for (int i = 0; i < size; ++i) {
            data[i] = std::rand() % 201 - 100;
        }
    }

public:
    ArrayProcessor(int size) {
        generateRandomArray(size);
    }

    void rearrangeMaxMin() {
        std::vector<int> original = data;

        std::sort(original.begin(), original.end(), std::greater<int>());

        std::vector<int> maxElements;
        std::vector<int> minElements;

        int half = original.size() / 2;
        maxElements.assign(original.begin(), original.begin() + half);
        minElements.assign(original.begin() + half, original.end());

        std::sort(minElements.begin(), minElements.end());

        int maxIndex = 0;
        int minIndex = 0;

        for (size_t i = 0; i < data.size(); ++i) {
            if (i % 2 == 0) {
                if (maxIndex < maxElements.size()) {
                    data[i] = maxElements[maxIndex++];
                }
            } else {
                if (minIndex < minElements.size()) {
                    data[i] = minElements[minIndex++];
                }
            }
        }
    }

    int findMaxIndex() {
        return std::max_element(data.begin(), data.end()) - data.begin();
    }

    int findMinIndex() {
        return std::min_element(data.begin(), data.end()) - data.begin();
    }

    int countNegativesBetweenExtremes() {
        int maxIndex = findMaxIndex();
        int minIndex = findMinIndex();

        int start = std::min(maxIndex, minIndex);
        int end = std::max(maxIndex, minIndex);

        int count = 0;
        for (int i = start + 1; i < end; ++i) {
            if (data[i] < 0) {
                ++count;
            }
        }

        return count;
    }

    int findMaxDuplicateCount() {
        std::map<int, int> countMap;
        int maxCount = 1;

        for (int num : data) {
            countMap[num]++;
            if (countMap[num] > maxCount) {
                maxCount = countMap[num];
            }
        }

        return maxCount;
    }

    void printArray() {
        for (int num : data) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
    }

    int getSize() {
        return data.size();
    }
};

int main() {
    std::srand(std::time(0));

    int size;
    while (true) {
        std::cout << "Enter the size of the array (10-1000): ";
        std::cin >> size;

        if (std::cin.fail() || size < 10 || size > 1000) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number between 10 and 1000." << std::endl;
        } else {
            break;
        }
    }

    ArrayProcessor processor(size);

    std::cout << "\nOriginal array:" << std::endl;
    processor.printArray();

    std::cout << "\nNumber of negative elements between max and min: "
              << processor.countNegativesBetweenExtremes() << std::endl;

    std::cout << "\nMaximum count of identical elements: "
              << processor.findMaxDuplicateCount() << std::endl;

    processor.rearrangeMaxMin();

    std::cout << "\nRearranged array (max on even indices, min on odd indices):" << std::endl;
    processor.printArray();

    return 0;
}
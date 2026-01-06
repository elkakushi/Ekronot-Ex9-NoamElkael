#include "Functions.h"
#include <iostream>

class MyClass {
public:
    int value;
    MyClass(int v = 0) : value(v) {}

    bool operator>(const MyClass& other) const {
        return value > other.value;
    }

    bool operator==(const MyClass& other) const {
        return value == other.value;
    }

    friend std::ostream& operator<<(std::ostream& os, const MyClass& obj) {
        os << obj.value;
        return os;
    }
};

int main() {

    //check compare
    std::cout << "correct print is 1 -1 0" << std::endl;
    std::cout << compare<double>(1.0, 2.5) << std::endl;
    std::cout << compare<double>(4.5, 2.4) << std::endl;
    std::cout << compare<double>(4.4, 4.4) << std::endl;

    //check bubbleSort
    std::cout << "correct print is sorted array" << std::endl;
    const int arr_size = 5;
    double doubleArr[arr_size] = { 1000.0, 2.0, 3.4, 17.0, 50.0 };
    bubbleSort<double>(doubleArr, arr_size);
    for (int i = 0; i < arr_size; i++) {
        std::cout << doubleArr[i] << " ";
    }
    std::cout << std::endl;

    //check printArray
    std::cout << "correct print is sorted array" << std::endl;
    printArray<double>(doubleArr, arr_size);
    std::cout << std::endl;

    //check bubbleSort with char
    std::cout << "correct print is sorted char array" << std::endl;
    const int char_size = 6;
    char charArr[char_size] = { 'z', 'a', 'm', 'b', 'k', 'c' };
    bubbleSort<char>(charArr, char_size);
    printArray<char>(charArr, char_size);
    std::cout << std::endl;

    //check bubbleSort with MyClass
    std::cout << "correct print is sorted MyClass array" << std::endl;
    const int obj_size = 4;
    MyClass objArr[obj_size] = { MyClass(5), MyClass(2), MyClass(8), MyClass(1) };
    bubbleSort<MyClass>(objArr, obj_size);
    printArray<MyClass>(objArr, obj_size);
    std::cout << std::endl;

    system("pause");
    return 0;
}

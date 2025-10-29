#include <iostream>
#include "Header.h"

int main() {
    DynamicArray arr1;
    arr1.add(1);
    arr1.add(2);
    arr1.add(3);
    DynamicArray arr2 = arr1; 
    DynamicArray arr3;
    arr3 = arr1; 
    arr1.print();
    arr2.print();
    arr3.print();
    DynamicArray arr4 = std::move(arr1); 
    arr4.print();
    arr1.print();
    DynamicArray arr5;
    arr5.add(10);
    arr5.add(20);
    arr5 = std::move(arr4); 
    arr5.print();
    arr4.print(); 

}
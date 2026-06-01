#include <iostream>
#include "point.h" 
#include "triangle.h"
#include "list.h"

List<Triangle> extractTrianglesByPerimeter(List<Triangle>& source, double minP, double maxP) {
    List<Triangle> result;
    auto it = source.begin();
    while (it != source.end()) {
        Triangle t = *it;
        double p = t.perimeter();
        if (p >= minP && p <= maxP) {
            result.push_back(t);
            auto toDelete = it;
            ++it;
            source.erase(toDelete);
        } else {
            ++it;
        }
    }
    return result; 
}

int main() {
    try {
        List<Triangle> list1;
        
        list1.push_back(Triangle({0,0}, {0,3}, {4,0})); 
        list1.push_back(Triangle({0,0}, {0,1}, {1,0})); 
        list1.push_back(Triangle({0,0}, {0,4}, {3,0})); 
        list1.push_back(Triangle({0,0}, {0,6}, {8,0})); 

        std::cout << "Initial list\n";
        for (auto& t : list1) { std::cout << t << "\n"; }

        list1.sort();
        
        std::cout << "\nAfter sorting by area\n";
        for (auto& t : list1) { std::cout << t << "\n"; }

        std::cout << "\nWe draw triangles with perimeter [10, 15]\n";
        List<Triangle> list2 = extractTrianglesByPerimeter(list1, 10, 15);

        std::cout << "\nThe first list\n";
        for (auto& t : list1) { std::cout << t << "\n"; }

        std::cout << "\nThe second list\n";
        for (auto& t : list2) { std::cout << t << "\n"; }

    } catch (const MyException& e) {
        std::cerr << "Error: " << e.what() << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Standart error: " << e.what() << '\n';
    }
    return 0;
}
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

        std::cout << "--- Початковий список ---\n";
        for (auto& t : list1) { std::cout << t << "\n"; }

        list1.sort();
        
        std::cout << "\n--- Після сортування за площею ---\n";
        for (auto& t : list1) { std::cout << t << "\n"; }

        std::cout << "\n--- Витягуємо трикутники з периметром [10, 15] ---\n";
        List<Triangle> list2 = extractTrianglesByPerimeter(list1, 10, 15);

        std::cout << "\n--- Перший список (залишок) ---\n";
        for (auto& t : list1) { std::cout << t << "\n"; }

        std::cout << "\n--- Другий список (відфільтрований) ---\n";
        for (auto& t : list2) { std::cout << t << "\n"; }

    } catch (const MyException& e) {
        std::cerr << "Помилка програми: " << e.what() << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Стандартна помилка: " << e.what() << '\n';
    }
    return 0;
}
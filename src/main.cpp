#include <iostream>
#include <string>
#include "memory_resource.hpp"
#include "dynamic_array.hpp"

struct Person {
    std::string name;
    int age;
    double height;

    Person(std::string n, int a, double h) : name(n), age(a), height(h) {}
    
    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        return os << p.name << " (" << p.age << " y.o, " << p.height << "m)";
    }
};

int main() {
    // Инициализация кастомного ресурса памяти (управляет жизненным циклом блоков).
    CustomMemoryResource memory_resource;
    
    // Создание аллокаторов, привязанных к конкретному ресурсу.
    std::pmr::polymorphic_allocator<int> int_alloc(&memory_resource);
    std::pmr::polymorphic_allocator<Person> person_alloc(&memory_resource);

    std::cout << "=== Demo with int ===" << std::endl;
    // Внедрение зависимости: контейнер использует переданный аллокатор.
    DynamicArray<int> intArray(int_alloc);
    
    intArray.push_back(10);
    intArray.push_back(20);
    intArray.push_back(30);

    for(auto it = intArray.begin(); it != intArray.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    std::cout << "=== Demo with Complex Type (Person) ===" << std::endl;
    DynamicArray<Person> personArray(person_alloc);
    
    personArray.push_back(Person("Alice", 25, 1.65));
    personArray.push_back(Person("Bob", 30, 1.80));

    for(const auto& p : personArray) {
        std::cout << p << std::endl;
    }

    return 0;
}
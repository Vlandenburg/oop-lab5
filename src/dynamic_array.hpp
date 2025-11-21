#pragma once
#include <memory_resource>
#include <iterator>
#include <stdexcept>
#include <utility>

// Шаблонный класс динамического массива, совместимый с std::pmr
template <typename T>
class DynamicArray {
public:
    // Использование полиморфного аллокатора для управления памятью элементов
    using allocator_type = std::pmr::polymorphic_allocator<T>;
    using value_type = T;
    using size_type = size_t;

    // Реализация Forward Iterator для совместимости с алгоритмами STL
    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator(pointer ptr) : m_ptr(ptr) {}

        reference operator*() const { return *m_ptr; }
        pointer operator->() { return m_ptr; }

        Iterator& operator++() {
            m_ptr++;
            return *this;
        }

        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        friend bool operator==(const Iterator& a, const Iterator& b) { return a.m_ptr == b.m_ptr; }
        friend bool operator!=(const Iterator& a, const Iterator& b) { return a.m_ptr != b.m_ptr; }

    private:
        pointer m_ptr;
    };

    explicit DynamicArray(allocator_type alloc = {}) 
        : m_alloc(alloc), m_data(nullptr), m_size(0), m_capacity(0) {}

    ~DynamicArray() {
        clear();
        if (m_data) {
            // Возврат сырой памяти обратно аллокатору (в CustomMemoryResource)
            m_alloc.deallocate(m_data, m_capacity);
        }
    }

    void push_back(const T& value) {
        if (m_size == m_capacity) {
            reserve(m_capacity == 0 ? 1 : m_capacity * 2);
        }
        // Конструирование объекта (вызов конструктора) в выделенной памяти
        std::allocator_traits<allocator_type>::construct(m_alloc, m_data + m_size, value);
        m_size++;
    }

    T& operator[](size_type index) {
        if (index >= m_size) throw std::out_of_range("Index out of range");
        return m_data[index];
    }

    const T& operator[](size_type index) const {
        if (index >= m_size) throw std::out_of_range("Index out of range");
        return m_data[index];
    }

    size_type size() const { return m_size; }
    bool empty() const { return m_size == 0; }

    // Уничтожение объектов без освобождения буфера памяти
    void clear() {
        for (size_type i = 0; i < m_size; ++i) {
            std::allocator_traits<allocator_type>::destroy(m_alloc, m_data + i);
        }
        m_size = 0;
    }

    Iterator begin() { return Iterator(m_data); }
    Iterator end() { return Iterator(m_data + m_size); }

private:
    // Переаллокация буфера: выделение нового, перенос данных, очистка старого
    void reserve(size_type new_cap) {
        if (new_cap <= m_capacity) return;

        // 1. Запрос новой области памяти через аллокатор
        T* new_data = m_alloc.allocate(new_cap);

        // 2. Перемещение (move construct) существующих элементов в новый буфер
        for (size_type i = 0; i < m_size; ++i) {
            std::allocator_traits<allocator_type>::construct(m_alloc, new_data + i, std::move(m_data[i]));
            std::allocator_traits<allocator_type>::destroy(m_alloc, m_data + i);
        }

        // 3. Возврат старого буфера ресурсу памяти
        if (m_data) {
            m_alloc.deallocate(m_data, m_capacity);
        }

        m_data = new_data;
        m_capacity = new_cap;
    }

    allocator_type m_alloc;
    T* m_data;
    size_type m_size;
    size_type m_capacity;
};
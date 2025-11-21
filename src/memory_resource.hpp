#pragma once
#include <memory_resource>
#include <vector>
#include <algorithm>
#include <new>

// Реализация кастомного ресурса памяти с поддержкой повторного использования
class CustomMemoryResource : public std::pmr::memory_resource {
private:
    struct BlockInfo {
        void* ptr;
        size_t size;
        bool is_free;
    };

    // Хранилище метаданных о выделенных блоках
    std::vector<BlockInfo> allocated_blocks;

protected:
    // Выделение памяти: пытается найти свободный блок в пуле, иначе запрашивает у ОС
    void* do_allocate(size_t bytes, size_t alignment) override {
        // Проход по вектору для поиска освобожденного блока подходящего размера
        for (auto& block : allocated_blocks) {
            if (block.is_free && block.size >= bytes) {
                block.is_free = false;
                return block.ptr;
            }
        }

        // Выделение новой памяти в куче, если подходящий блок не найден
        void* ptr = ::operator new(bytes);
        allocated_blocks.push_back({ptr, bytes, false});
        return ptr;
    }

    // Освобождение памяти: не возвращает память ОС, а помечает блок как свободный
    void do_deallocate(void* p, size_t bytes, size_t alignment) override {
        auto it = std::find_if(allocated_blocks.begin(), allocated_blocks.end(),
            [p](const BlockInfo& block) { return block.ptr == p; });

        if (it != allocated_blocks.end()) {
            it->is_free = true;
        }
    }

    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }

public:
    // При уничтожении ресурса физически освобождаем всю накопленную память
    ~CustomMemoryResource() {
        for (const auto& block : allocated_blocks) {
            ::operator delete(block.ptr);
        }
        allocated_blocks.clear();
    }
};
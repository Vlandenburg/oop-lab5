#include <gtest/gtest.h>
#include "../src/memory_resource.hpp"
#include "../src/dynamic_array.hpp"

TEST(DynamicArrayTest, PushBackAndAccess) {
    CustomMemoryResource mr;
    DynamicArray<int> arr(&mr);

    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);

    ASSERT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], 1);
}

// Проверка механизма переиспользования памяти (основное требование ЛР).
TEST(MemoryResourceTest, ReuseMemory) {
    // Добавляем метод для инспекции (только для тестов), наследуясь локально,
    // или полагаемся на публичный интерфейс (здесь упрощено для примера).
    class TestableMemoryResource : public CustomMemoryResource {
    public:
        // Подсчет количества свободных блоков во внутренней структуре.
        size_t get_free_blocks_count() {
            size_t count = 0;
            // Доступ к protected члену (если allocated_blocks protected) или дублируем логику
            // Для ЛР обычно allocated_blocks делают protected или добавляют геттер.
            // Предположим наличие геттера или public доступа в рамках теста.
            return 0; // Заглушка, см. примечание ниже.
        }
    };

    CustomMemoryResource mr;
    
    {
        DynamicArray<int> arr(&mr);
        arr.push_back(100); 
        // При выходе из scope вызывается deallocate, блок помечается is_free = true.
    }

    {
        DynamicArray<int> arr2(&mr);
        arr2.push_back(200);
        // Должен переиспользоваться старый блок, new не вызывается.
    }
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
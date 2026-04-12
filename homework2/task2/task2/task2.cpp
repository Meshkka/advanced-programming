#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include <stdexcept>

struct ListNode
{
public:
    ListNode(int value, ListNode* prev = nullptr, ListNode* next = nullptr)
        : value(value), prev(prev), next(next)
    {
        if (prev != nullptr) prev->next = this;
        if (next != nullptr) next->prev = this;
    }

public:
    int value;
    ListNode* prev;
    ListNode* next;
};

class List
{
public:
    List()
        : m_head(new ListNode(static_cast<int>(0))), m_size(0),
        m_tail(new ListNode(0, m_head))
    {
    }

    virtual ~List()
    {
        Clear();
        delete m_head;
        delete m_tail;
    }

    bool Empty() { return m_size == 0; }

    unsigned long Size() { return m_size; }

    void PushFront(int value)
    {
        new ListNode(value, m_head, m_head->next);
        ++m_size;
    }

    void PushBack(int value)
    {
        new ListNode(value, m_tail->prev, m_tail);
        ++m_size;
    }

    int PopFront()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_head->next->next);
        int ret = node->value;
        delete node;
        return ret;
    }

    int PopBack()
    {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_tail);
        int ret = node->value;
        delete node;
        return ret;
    }

    void Clear()
    {
        auto current = m_head->next;
        while (current != m_tail)
        {
            current = current->next;
            delete extractPrev(current);
        }
    }

private:
    ListNode* extractPrev(ListNode* node)
    {
        auto target = node->prev;
        target->prev->next = target->next;
        target->next->prev = target->prev;
        --m_size;
        return target;
    }

private:
    ListNode* m_head;
    ListNode* m_tail;
    unsigned long m_size;
};

TEST_CASE("PushFront tests", "[PushFront]")
{
    SECTION("PushFront on empty list")
    {
        List list;
        REQUIRE(list.Size() == 0);

        list.PushFront(10);

        REQUIRE(list.Size() == 1);
        REQUIRE(list.Empty() == false);
        REQUIRE(list.PopFront() == 10);
    }

    SECTION("PushFront multiple elements")
    {
        List list;

        list.PushFront(30);
        list.PushFront(20);
        list.PushFront(10);

        REQUIRE(list.Size() == 3);
        REQUIRE(list.PopFront() == 10);
        REQUIRE(list.PopFront() == 20);
        REQUIRE(list.PopFront() == 30);
    }

    SECTION("PushFront after PushBack")
    {
        List list;
        list.PushBack(100);
        list.PushBack(200);
        list.PushFront(50);
        list.PushFront(25);

        REQUIRE(list.Size() == 4);
        REQUIRE(list.PopFront() == 25);
        REQUIRE(list.PopFront() == 50);
        REQUIRE(list.PopFront() == 100);
        REQUIRE(list.PopFront() == 200);
    }
}

TEST_CASE("PushBack tests", "[PushBack]")
{
    SECTION("PushBack on empty list")
    {
        List list;
        REQUIRE(list.Size() == 0);

        list.PushBack(10);

        REQUIRE(list.Size() == 1);
        REQUIRE(list.Empty() == false);
        REQUIRE(list.PopBack() == 10);
    }

    SECTION("PushBack multiple elements")
    {
        List list;

        list.PushBack(10);
        list.PushBack(20);
        list.PushBack(30);

        REQUIRE(list.Size() == 3);
        REQUIRE(list.PopBack() == 30);
        REQUIRE(list.PopBack() == 20);
        REQUIRE(list.PopBack() == 10);
    }

    SECTION("PushBack after PushFront")
    {
        List list;
        list.PushFront(1);
        list.PushFront(2);
        list.PushBack(3);
        list.PushBack(4);

        REQUIRE(list.Size() == 4);
        REQUIRE(list.PopFront() == 2);
        REQUIRE(list.PopFront() == 1);
        REQUIRE(list.PopBack() == 4);
        REQUIRE(list.PopBack() == 3);
    }
}

TEST_CASE("PopFront tests", "[PopFront]")
{
    SECTION("PopFront on empty list throws exception")
    {
        List list;
        REQUIRE_THROWS_AS(list.PopFront(), std::runtime_error);
        REQUIRE_THROWS_WITH(list.PopFront(), "list is empty");
    }

    SECTION("PopFront on list with one element")
    {
        List list;
        list.PushBack(42);

        REQUIRE(list.Size() == 1);
        REQUIRE(list.PopFront() == 42);
        REQUIRE(list.Size() == 0);
        REQUIRE(list.Empty() == true);
    }

    SECTION("PopFront on list with multiple elements")
    {
        List list;
        list.PushBack(10);
        list.PushBack(20);
        list.PushBack(30);

        REQUIRE(list.PopFront() == 10);
        REQUIRE(list.Size() == 2);
        REQUIRE(list.PopFront() == 20);
        REQUIRE(list.Size() == 1);
        REQUIRE(list.PopFront() == 30);
        REQUIRE(list.Size() == 0);
        REQUIRE(list.Empty() == true);
    }

    SECTION("PopFront after PushFront")
    {
        List list;
        list.PushFront(100);
        list.PushFront(200);
        list.PushFront(300);

        REQUIRE(list.PopFront() == 300);
        REQUIRE(list.PopFront() == 200);
        REQUIRE(list.PopFront() == 100);
        REQUIRE(list.Empty() == true);
    }
}

TEST_CASE("PopBack tests", "[PopBack]")
{
    SECTION("PopBack on empty list throws exception")
    {
        List list;
        REQUIRE_THROWS_AS(list.PopBack(), std::runtime_error);
        REQUIRE_THROWS_WITH(list.PopBack(), "list is empty");
    }

    SECTION("PopBack on list with one element")
    {
        List list;
        list.PushBack(99);

        REQUIRE(list.Size() == 1);
        REQUIRE(list.PopBack() == 99);
        REQUIRE(list.Size() == 0);
        REQUIRE(list.Empty() == true);
    }

    SECTION("PopBack on list with multiple elements")
    {
        List list;
        list.PushBack(10);
        list.PushBack(20);
        list.PushBack(30);

        REQUIRE(list.PopBack() == 30);
        REQUIRE(list.Size() == 2);
        REQUIRE(list.PopBack() == 20);
        REQUIRE(list.Size() == 1);
        REQUIRE(list.PopBack() == 10);
        REQUIRE(list.Size() == 0);
        REQUIRE(list.Empty() == true);
    }

    SECTION("PopBack after PushFront")
    {
        List list;
        list.PushFront(1);
        list.PushFront(2);
        list.PushFront(3);

        REQUIRE(list.PopBack() == 1);
        REQUIRE(list.PopBack() == 2);
        REQUIRE(list.PopBack() == 3);
        REQUIRE(list.Empty() == true);
    }
}

TEST_CASE("Complex scenarios with mixed operations", "[Complex]")
{
    SECTION("Alternating PushFront and PushBack")
    {
        List list;

        list.PushBack(10); // [10]
        list.PushFront(5); // [5, 10]
        list.PushBack(15); // [5, 10, 15]
        list.PushFront(1); // [1, 5, 10, 15]

        REQUIRE(list.Size() == 4);

        REQUIRE(list.PopFront() == 1); // [5, 10, 15]
        REQUIRE(list.PopBack() == 15); // [5, 10]
        REQUIRE(list.PopFront() == 5); // [10]
        REQUIRE(list.PopBack() == 10); // []

        REQUIRE(list.Empty() == true);
    }

    SECTION("Complex interleaved operations")
    {
        List list;

        list.PushBack(100);
        list.PushFront(50);
        list.PushBack(200);
        list.PushFront(25);
        list.PushBack(300); // [25, 50, 100, 200, 300]

        REQUIRE(list.Size() == 5);

        REQUIRE(list.PopFront() == 25); // [50, 100, 200, 300]
        REQUIRE(list.PopBack() == 300); // [50, 100, 200]
        REQUIRE(list.PopFront() == 50); // [100, 200]

        list.PushFront(10); // [10, 100, 200]
        list.PushBack(400); // [10, 100, 200, 400]

        REQUIRE(list.Size() == 4);

        REQUIRE(list.PopFront() == 10); // [100, 200, 400]
        REQUIRE(list.PopFront() == 100);// [200, 400]
        REQUIRE(list.PopBack() == 400); // [200]
        REQUIRE(list.PopBack() == 200); // []

        REQUIRE(list.Empty() == true);
    }

    SECTION("Push and Pop in random order")
    {
        List list;

        list.PushBack(1);
        list.PushBack(2);
        list.PushBack(3);

        REQUIRE(list.PopFront() == 1);
        REQUIRE(list.PopBack() == 3);

        list.PushFront(0);
        list.PushBack(4);

        REQUIRE(list.Size() == 3);
        REQUIRE(list.PopFront() == 0);
        REQUIRE(list.PopFront() == 2);
        REQUIRE(list.PopFront() == 4);

        REQUIRE(list.Empty() == true);
    }

    SECTION("Multiple PushBack then multiple PopFront")
    {
        List list;

        for (int i = 1; i <= 10; ++i)
        {
            list.PushBack(i);
        }

        REQUIRE(list.Size() == 10);

        for (int i = 1; i <= 10; ++i)
        {
            REQUIRE(list.PopFront() == i);
        }

        REQUIRE(list.Empty() == true);
    }

    SECTION("Multiple PushFront then multiple PopBack")
    {
        List list;

        for (int i = 1; i <= 10; ++i)
        {
            list.PushFront(i);
        }

        REQUIRE(list.Size() == 10);

        for (int i = 1; i <= 10; ++i)
        {
            REQUIRE(list.PopBack() == i);
        }

        REQUIRE(list.Empty() == true);
    }

    SECTION("Stress test: many operations")
    {
        List list;
        const int N = 1000;

        for (int i = 0; i < N; ++i)
        {
            list.PushBack(i);
        }
        REQUIRE(list.Size() == N);

        for (int i = 0; i < N / 2; ++i)
        {
            REQUIRE(list.PopFront() == i);
        }
        REQUIRE(list.Size() == N / 2);

        for (int i = N; i < N + N / 2; ++i)
        {
            list.PushBack(i);
        }
        REQUIRE(list.Size() == N);

        for (int i = 0; i < N; ++i)
        {
            list.PopBack();
        }
        REQUIRE(list.Empty() == true);
    }

    SECTION("Check LIFO behavior with PushFront and PopFront")
    {
        List list;

        list.PushFront(1);
        list.PushFront(2);
        list.PushFront(3);

        REQUIRE(list.PopFront() == 3);
        REQUIRE(list.PopFront() == 2);
        REQUIRE(list.PopFront() == 1);
    }

    SECTION("Check FIFO behavior with PushBack and PopFront")
    {
        List list;

        list.PushBack(1);
        list.PushBack(2);
        list.PushBack(3);

        REQUIRE(list.PopFront() == 1);
        REQUIRE(list.PopFront() == 2);
        REQUIRE(list.PopFront() == 3);
    }

    SECTION("Mix of all operations with size verification")
    {
        List list;

        list.PushBack(10);   // size: 1
        list.PushFront(5);   // size: 2
        list.PushBack(15);   // size: 3
        list.PushFront(1);   // size: 4
        list.PushBack(20);   // size: 5

        REQUIRE(list.Size() == 5);

        REQUIRE(list.PopFront() == 1);  // size: 4
        REQUIRE(list.PopBack() == 20);  // size: 3
        REQUIRE(list.PopFront() == 5);  // size: 2
        REQUIRE(list.PopBack() == 15);  // size: 1

        REQUIRE(list.Size() == 1);
        REQUIRE(list.PopFront() == 10); // size: 0

        REQUIRE(list.Empty() == true);
    }
}

TEST_CASE("Exception safety tests", "[Exceptions]")
{
    SECTION("PopFront on empty list after Clear")
    {
        List list;
        list.PushBack(10);
        list.Clear();

        REQUIRE_THROWS_AS(list.PopFront(), std::runtime_error);
    }

    SECTION("PopBack on empty list after Clear")
    {
        List list;
        list.PushBack(10);
        list.Clear();

        REQUIRE_THROWS_AS(list.PopBack(), std::runtime_error);
    }

    SECTION("Multiple PopFront on empty list")
    {
        List list;

        REQUIRE_THROWS_AS(list.PopFront(), std::runtime_error);
        REQUIRE_THROWS_AS(list.PopFront(), std::runtime_error);
        REQUIRE_THROWS_AS(list.PopFront(), std::runtime_error);
    }

    SECTION("Multiple PopBack on empty list")
    {
        List list;

        REQUIRE_THROWS_AS(list.PopBack(), std::runtime_error);
        REQUIRE_THROWS_AS(list.PopBack(), std::runtime_error);
    }
}
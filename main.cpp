#include <catch2/catch_test_macros.hpp>
#include <stdexcept>

struct ListNode {
public:
    ListNode(int value, ListNode* prev = nullptr, ListNode* next = nullptr)
        : value(value), prev(prev), next(next) {
        if (prev != nullptr) prev->next = this;
        if (next != nullptr) next->prev = this;
    }
    int value;
    ListNode* prev;
    ListNode* next;
};

class List {
public:
    List()
        : m_head(new ListNode(0)), m_size(0),
        m_tail(new ListNode(0, m_head)) {}

    virtual ~List() {
        Clear();
        delete m_head;
        delete m_tail;
    }

    bool Empty() { return m_size == 0; }
    unsigned long Size() { return m_size; }

    void PushFront(int value) {
        new ListNode(value, m_head, m_head->next);
        ++m_size;
    }

    void PushBack(int value) {
        new ListNode(value, m_tail->prev, m_tail);
        ++m_size;
    }

    void Clear() {
        auto current = m_head->next;
        while (current != m_tail) {
            current = current->next;
            delete extractPrev(current);
        }
    }

private:
    ListNode* extractPrev(ListNode* node) {
        auto target = node->prev;
        target->prev->next = target->next;
        target->next->prev = target->prev;
        --m_size;
        return target;
    }

    ListNode* m_head;
    ListNode* m_tail;
    unsigned long m_size;
};



TEST_CASE("List functions: Empty, Size, Clear", "[list]") {
    List list;

    SECTION("Empty() should return true for a new list") {
      
        CHECK(list.Empty() == true);
        CHECK(list.Size() == 0);
    }

    SECTION("Size() should return correct number of elements") {
       
        list.PushBack(10);
        list.PushBack(20);
        list.PushFront(30);

        CHECK(list.Empty() == false);
        CHECK(list.Size() == 3);
    }

    SECTION("Clear() should make the list empty") {
        
        list.PushBack(1);
        list.PushBack(2);
        list.PushBack(3);

        
        list.Clear();

       
        CHECK(list.Empty() == true);
    }
}
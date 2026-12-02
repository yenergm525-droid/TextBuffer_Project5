#include "List.hpp"
#include "unit_test_framework.hpp"

using namespace std;

// Add your test cases here

TEST(test_is_empty) {
    List<int> m;
    ASSERT_TRUE(m.empty());
}
TEST(test_is_not_empty1) {
    List<int> m;
    ASSERT_TRUE(m.empty());
    m.push_front(1);
    ASSERT_FALSE(m.empty());
}
TEST(test_is_not_empty2) {
    List<int> m;
    m.push_front(1);
    m.push_front(2);
    ASSERT_FALSE(m.empty());
    ASSERT_EQUAL(m.size(),2);
}
TEST(test_size) {
    List<int> m;
    ASSERT_EQUAL(m.size(),0);
    m.push_front('a');
    ASSERT_EQUAL(m.size(),1);
    m.push_front('b');
    m.push_front('c');
    m.push_front('d');
    ASSERT_EQUAL(m.size(),4);
}
TEST(test_front) {
    List<int> m;
    m.push_front('a');
    ASSERT_EQUAL(m.front(),'a');
    m.front() = 'c';
    ASSERT_EQUAL(m.front(),'c');
}
TEST(test_back) {
    List<int> m;
    m.push_front(0);
    ASSERT_EQUAL(m.back(),0);
    m.back() = 4;
    ASSERT_EQUAL(m.back(),4);
}

TEST_MAIN()

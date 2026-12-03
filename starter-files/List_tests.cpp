#include "List.hpp"
#include "unit_test_framework.hpp"
#include <sstream>
#include <string>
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
    m.push_front(1);
    m.push_front(2);
    ASSERT_EQUAL(m.front(),2);

}
TEST(test_back) {
    List<int> m;
    m.push_front(0);
    ASSERT_EQUAL(m.back(),0);
    m.back() = 4;
    ASSERT_EQUAL(m.back(),4);
    m.push_front(1);
    m.push_front(2);
    ASSERT_EQUAL(m.back(),4);
    ASSERT_EQUAL(m.size(),3);
}
TEST(test_both_back_and_front) {
    List<int> m;
    m.push_front(0);
    ASSERT_EQUAL(m.back(),0);
    ASSERT_EQUAL(m.front(),0);
    m.back() = 4;
    ASSERT_EQUAL(m.back(),4);
    ASSERT_EQUAL(m.front(),4);
    m.front() = 5;
    ASSERT_EQUAL(m.back(),5);
    ASSERT_EQUAL(m.front(),5);
}
TEST(test_push_back){
    List<int> m ;
    m.push_back(1);
    ASSERT_EQUAL(m.back(),1);
    ASSERT_EQUAL(m.front(),1);
    m.push_back(2);
    m.push_front(10);
    ASSERT_EQUAL(m.back(),2);
    ASSERT_EQUAL(m.size(),3);
}
TEST(copy_ctor){
    List<int> m1 ;
    m1.push_back(1);
    m1.push_back(2);
    m1.push_front(10);
    List<int> m2(m1);
    ASSERT_EQUAL(m2.back(),2);
    ASSERT_EQUAL(m2.front(),10);
    ASSERT_EQUAL(m2.size(),3);
}
TEST(copy_ctor_empty){
    List<int> m1 ;
    List<int> m2(m1);
    ASSERT_EQUAL(m2.size(),0);
    m1.push_back(5);
    ASSERT_NOT_EQUAL(m2.size(),m1.size());
}
TEST(Pop_front){
    List<int> m;
    m.push_front(20);
    m.push_front(30);
    m.pop_front();
    ASSERT_EQUAL(m.front(),20);
    ASSERT_EQUAL(m.back(),20);
    ASSERT_EQUAL(m.size(),1);
    m.pop_front();
    ASSERT_TRUE(m.empty());
}
TEST(Pop_back){
    List<int> m;
    m.push_front(20);
    m.push_front(30);
    m.pop_back();
    ASSERT_EQUAL(m.front(),30);
    ASSERT_EQUAL(m.back(),30);
    ASSERT_EQUAL(m.size(),1);
    m.pop_back();
    ASSERT_TRUE(m.empty());
}
TEST(PopBack_and_PopFront){
    List<int> m;
    m.push_front(30);
    m.push_front(20);
    m.push_back(40);
    m.push_back(50); // 20 30 40 50
    ASSERT_EQUAL(m.front(),20);
    m.pop_front();    //30  40 50
    ASSERT_EQUAL(m.front(),30);
    m.pop_back();         // 30 40
    ASSERT_EQUAL(m.front(),30);
    ASSERT_EQUAL(m.back(),40);
}
TEST(clear){
    List<int> m;
    m.push_front(30);
    m.push_front(20);
    m.push_back(40);
    m.push_back(50); // 20 30 40 50
    m.clear();
    ASSERT_TRUE(m.empty());
    ASSERT_EQUAL(m.size(),0);
}
TEST(DEEP_COPY_CONSTRUCTOR){
    List<int> a;
    a.push_back(1);
    a.push_back(2);
    List<int> m(a);
    a.back() = 5;
    ASSERT_TRUE(m.back()!=a.back());
}
TEST(DEREFERENCING_IT1){
    List<int> b;
    b.push_back(5);
    b.push_back(5);
    b.push_back(5);
    b.push_back(5);
    stringstream os;
    for(auto it = b.begin(); it!=b.end();it++){
        os<<*it<<" ";
    }
    *b.begin() = 6;
    
    string expected_output = "5 5 5 5 ";
    ASSERT_EQUAL(os.str(),expected_output);
    ASSERT_EQUAL(b.front(),6);
}
TEST(DEREFERENCING_IT2){
    List<int> b;
    stringstream os;
    for(auto it = b.begin(); it!=b.end();it++){
        os<<*it<<" ";
    }
    string expected_output = "";
    ASSERT_EQUAL(os.str(),expected_output);
}
TEST(ITERATOR_EQUALITY){
    List<int>::Iterator it1;
    List<int>::Iterator it2;
    ASSERT_TRUE(it1==it2);
    List<int> b;
    ASSERT_TRUE(it1!=b.begin());
    ASSERT_TRUE(it2!=b.end());
    ASSERT_FALSE(it1==b.begin());
    ASSERT_FALSE(it1==b.end());
}
TEST(ITERATOR_EQUALITY_IN_DIFFERENT_LIST){
    List<int> a;
    List<int> b;
    ASSERT_FALSE(a.begin()==b.begin());
    a.push_back(1);
    a.push_back(2);
    a.push_back(3);
    //
    b.push_back(1);
    b.push_back(2);
    b.push_back(3);
    auto it1 = a.begin();
    auto it2 = b.begin();
    while(it1!=a.end() && it2!=b.end()){
        ASSERT_FALSE(it1==it2);
        ASSERT_TRUE(it1==it1);
        it1++;
        it2++;
    }
}
TEST(ITERATOR_ERASE){
    List<int> b;
    b.push_back(5);
    b.push_back(2);
    b.push_back(6); // 5 2 6;
    auto it = b.begin();
    it++; // points to 2
    it = b.erase(it);
    ASSERT_EQUAL(*it,6);
    ASSERT_EQUAL(b.size(),2);
    stringstream os_1;
    for(auto it1 =b.begin();it1!=b.end();it1++){
        os_1<<*it1<<" ";
    }
    ASSERT_EQUAL(os_1.str(),"5 6 ");
    ASSERT_EQUAL(b.size(),2);
    stringstream os_2;
    auto it2 = b.end();
    do{
        it2--;
        os_2 <<*it2<<" ";
    }
    while(it2!=b.begin());
    ASSERT_EQUAL(os_2.str(),"6 5 ");
}
TEST(ITERATOR_INSERT){
    List<int> b;
    b.push_back(5);
    b.push_back(2);
    b.push_back(6);
    auto it =b.begin();
    it++;
    b.insert(it,100);
    stringstream os_1;
    for(auto it1 =b.begin();it1!=b.end();it1++){
        os_1<<*it1<<" ";
    }
    ASSERT_EQUAL(os_1.str(),"5 100 2 6 ");
    ASSERT_EQUAL(b.size(),4);
    stringstream os_2;
    auto it2 = b.end();
    do{
        it2--;
        os_2 <<*it2<<" ";
    }
    while(it2!=b.begin());
    ASSERT_EQUAL(os_2.str(),"6 2 100 5 ");
}
TEST_MAIN()

#include "List.hpp"
#include "unit_test_framework.hpp"

using namespace std;

// Add your test cases here

TEST(test_stub) {
    List<int> list;
    ASSERT_TRUE(list.empty());

    List<char> charlist;
    ASSERT_TRUE(charlist.empty());
}

TEST(test_empty) {
    List<int> emptylist;
    ASSERT_TRUE(emptylist.empty());
    ASSERT_EQUAL(emptylist.size(), 0);

    emptylist.push_front(5);
    ASSERT_FALSE(emptylist.empty());
}

TEST(test_list_push_front) {
    List<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    ASSERT_FALSE(list.empty());
    ASSERT_EQUAL(list.size(), 3);
    ASSERT_EQUAL(list.front(), 3);
    ASSERT_EQUAL(list.back(), 1);

    list.push_front(0);
    ASSERT_EQUAL(list.front(), 0);
}

TEST(test_list_push_back) {
    List<int> list;
    list.push_back(3);
    list.push_back(2);
    list.push_back(1);
    list.push_back(0);

    ASSERT_FALSE(list.empty());
    ASSERT_EQUAL(list.size(), 4);
    ASSERT_EQUAL(list.front(), 3);
    ASSERT_EQUAL(list.back(), 0);
}

TEST(test_pop_front) {
    List<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    list.pop_front();

    ASSERT_FALSE(list.empty());
    ASSERT_EQUAL(list.size(), 2);
    ASSERT_EQUAL(list.front(), 2);
    ASSERT_EQUAL(list.back(), 1);
}

TEST(test_pop_front_2) {
    List<int> list;
    list.push_back(33);

    list.pop_front();

    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);
}

TEST(test_pop_front_3) {
    List<int> list;
    for(int i = 0; i < 4; i++){
        list.push_front(i);
        list.pop_front();
    }

    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);
}

TEST(test_pop_back_3) {
    List<int> list;
    for(int i = 0; i < 4; i++){
        list.push_back(i);
        list.pop_back();
    }

    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);
}

TEST(test_pop_back) {
    List<int> list;
    list.push_front(1);

    list.pop_back();

    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);
}

TEST(test_pop_back_2) {
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.pop_back();

    ASSERT_FALSE(list.empty());
    ASSERT_EQUAL(list.size(), 2);
    ASSERT_EQUAL(list.front(), 1);
    ASSERT_EQUAL(list.back(), 2);
}

TEST(test_pop_back_2B) {
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.pop_front();
    ASSERT_FALSE(list.empty());
    ASSERT_EQUAL(list.size(), 2);
    ASSERT_EQUAL(list.front(), 2);
    ASSERT_EQUAL(list.back(), 3);

    list.pop_back();
    ASSERT_EQUAL(list.size(), 1);
    ASSERT_EQUAL(list.front(), 2);
    ASSERT_EQUAL(list.back(), 2);
}

TEST(test_list_clear) {
    List<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    list.clear();

    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);
}

TEST(test_list_clear_2) {
    List<int> list;

    for(int i = 0; i < 5; i++){
        list.push_front(i);
    }
    ASSERT_EQUAL(list.size(), 5);

    list.clear();

    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);
}



TEST(test_list_copy_all) {}


TEST(test_iterator) {
    List<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    List<int>::Iterator it = list.begin();
    ASSERT_EQUAL(*it, 3);
}

TEST(test_iterator_2) {
    List<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    List<int>::Iterator it = list.begin();
    ASSERT_EQUAL(*it, 3);
    it++;
    ASSERT_EQUAL(*it, 2);
    ++it;
    ASSERT_EQUAL(*it, 1);
}

TEST(test_iterator_3) {
    List<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    List<int>::Iterator it = list.begin();
    ASSERT_EQUAL(*it++, 3);
    ASSERT_EQUAL(*it++, 2);
    ASSERT_EQUAL(*it++, 1);
}

TEST(test_iterator_4) {
    List<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    List<int>::Iterator it = list.end();
    --it;
    ASSERT_EQUAL(*it, 1);
    it--;
    ASSERT_EQUAL(*it, 2);
    --it;
    ASSERT_EQUAL(*it, 3);
}

TEST(test_iterator_5) {//says "--it" cause false positive
    List<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    List<int>::Iterator it = list.end();
    --it;
    ASSERT_EQUAL(*it--, 1);
    ASSERT_EQUAL(*it--, 2);
    ASSERT_EQUAL(*it--, 3);
}

TEST(test_iterator_6) {
    List<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    List<int>::Iterator it1 = list.begin();
    List<int>::Iterator it2 = list.begin();
    List<int>::Iterator it3 = list.end();
    ASSERT_EQUAL(it1, it2);
    ASSERT_NOT_EQUAL(it2,it3);
}

TEST(test_iterator_insert){
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    
    list.insert(list.begin(), 33);

    List<int>::Iterator copybegin = list.begin();
    ASSERT_EQUAL(*copybegin, 33);
    ASSERT_EQUAL(*next(copybegin), 1);
    copybegin++;
    ASSERT_EQUAL(*prev(copybegin), 33);
}

TEST(test_iterator_insert_2){
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    List<int>::Iterator copybegin = list.begin();
    ++copybegin;
    list.insert(list.begin(), 20);
    ASSERT_TRUE(list.size() == 4);
    ASSERT_EQUAL(list.front(), 20);
    ASSERT_EQUAL(list.back(), 3);
    list.pop_front();
    ASSERT_EQUAL(list.front(), 1);
}

TEST(test_iterator_insert_2B){
    List<int> list;

    list.insert(list.begin(), 20);
    ASSERT_TRUE(list.size() == 1);
    ASSERT_EQUAL(list.front(), 20);
    ASSERT_EQUAL(list.back(), 20);
}

TEST(test_iterator_insert_3){
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    List<int>::Iterator copybegin = list.end();
    list.insert(copybegin, 33);
    ASSERT_TRUE(list.size() == 4);
    ASSERT_EQUAL(list.front(), 1);
    ASSERT_EQUAL(list.back(), 33);
}

TEST(test_iterator_insert_3B){
    List<int> list;

    List<int>::Iterator copybegin = list.end();
    list.insert(copybegin, 33);
    ASSERT_TRUE(list.size() == 1);
    ASSERT_EQUAL(list.front(), 33);
    ASSERT_EQUAL(list.back(), 33);
}

TEST(test_iterator_insert_4){
    List<int> list;

    List<int>::Iterator copybegin = list.begin();
    list.insert(copybegin, 33);

    ASSERT_TRUE(list.size() == 1);
    ASSERT_EQUAL(list.front(), 33);
    ASSERT_EQUAL(list.back(), 33);
}

TEST(test_iterator_insert_4B){
    List<int> list;

    for(int i = 0; i < 4; i++){
        list.push_back(i);
    }

    List<int>::Iterator copybegin(--list.end());
    ASSERT_EQUAL(*copybegin, 3);
    copybegin++;
    ASSERT_TRUE(copybegin == list.end());
    
}

TEST(test_iterator_erase){
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    List<int>::Iterator it = list.begin();
    it = list.erase(it);
    ASSERT_EQUAL(*it, 2);
    ASSERT_EQUAL(list.front(), 2);
    ASSERT_EQUAL(list.back(), 3);
}

TEST(test_iterator_erase_2){
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    List<int>::Iterator it = list.begin();
    it++;
    it = list.erase(it);
    ASSERT_TRUE(list.size() == 2);
    ASSERT_TRUE(*it == 3)
}

TEST(test_iterator_erase_2B){
    List<int> list;
    
    for(int i = 0; i < 4; i++){
        list.push_back(i);
    }

    List<int>::Iterator it = list.begin();
    while(it != list.end()){
        it = list.erase(it);
    }
    ASSERT_TRUE(list.empty());
}

TEST(test_iterator_erase_3){
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    List<int>::Iterator it = --list.end();
    it = list.erase(it);
    ASSERT_EQUAL(list.front(), 1);
    ASSERT_EQUAL(list.back(), 2);
    }


TEST(test_opreator_double_lists){
    List<int> list1;
    list1.push_back(1);
    list1.push_back(2);
    list1.push_back(3);

    List<int> list2;
    list2.push_back(4);
    list2.push_back(5);
    list2.push_back(6);

    list2 = list1;
    list1 = list2;

    ASSERT_EQUAL(list2.size(), list1.size());
    ASSERT_EQUAL(list2.front(), 1);
}

TEST(test_opreator_double_lists_1){
    List<int> list1;
    list1.push_back(1);
    list1.push_back(2);
    list1.push_back(3);

    List<int> list2;

    list2 = list1;
    list1 = list2;

    ASSERT_EQUAL(list2.size(), list1.size());
    ASSERT_EQUAL(list2.front(), 1);
}

TEST(test_double_iterator){
    List<int> list;
    list.push_back(6);
    list.push_back(7);

    List<int>::Iterator it1 = list.begin();
    List<int>::Iterator it2 = it1;

    ASSERT_EQUAL(it1, it2);
}

TEST(test_double_iterator_2){
    List<int> list;

    List<int>::Iterator it1 = list.begin();
    List<int>::Iterator it2 = list.end();

    ASSERT_EQUAL(it1, it2);
}

TEST(test_double_iterator_2B){
    List<int> list;
    list.push_back(33);
    list.push_front(44);

    List<int>::Iterator it1 = list.begin();
    List<int>::Iterator it2 = list.end();

    ASSERT_NOT_EQUAL(it1, it2);
}

TEST(test_double_iterator_2C){
    List<int> list;
    list.push_back(33);
    list.push_front(44);

    List<int>::Iterator it1 = list.begin();
    it1++;
    List<int>::Iterator it2 = list.end();

    ASSERT_FALSE(it1 == it2);
}

TEST(test_double_iterator_3){
    List<int> list;
    List<int>::Iterator it1;
    it1 = list.begin();

    ASSERT_TRUE(it1 == list.end());

    list.push_back(33);
    list.push_back(44);

    it1 = list.begin();
    it1++;
    ASSERT_EQUAL(*it1, 44);
    it1++;

    List<int>::Iterator it2 = list.end();

    ASSERT_FALSE(it1 != it2);
}

TEST(test_constuctor_copy){
    List<int> list;
    ASSERT_TRUE(list.size() == 0);

    List<int> list2;
    list2 = list;
    ASSERT_TRUE(list2.size() == list.size());
}

TEST(test_constuctor_copy_1){
    List<int> list;
    
    for(int i = 0; i < 5; i++){
        list.push_back(i);
    }

    List<int> copy1(list);
    ASSERT_TRUE(list.size() == copy1.size());
}

TEST(test_constuctor_copy_1B){
    List<int> list;
    
    for(int i = 0; i < 5; i++){
        list.push_back(i);
    }

    List<int> copy1 = list;
    ASSERT_TRUE(list.size() == copy1.size());
    ASSERT_TRUE(list.back() == copy1.back());
}

TEST(test_constuctor_copy_1C){
    List<int> list;
    List<int> copy1;
    for(int i = 0; i < 5; i++){
        list.push_back(i);
    }

    copy1 = list;
    ASSERT_TRUE(list.size() == copy1.size());
    ASSERT_TRUE(list.back() == copy1.back());
}

TEST(test_constuctor_copy_2){
    List<int> list;
    ASSERT_TRUE(list.size() == 0);

    List<int> list2(list);
    ASSERT_TRUE(list2.size() == list.size());
}

TEST(test_constuctor_copy_2B){
    List<int> list;
    List<int> copy1;

    for(int i = 0; i < 5; i++){
        list.push_back(i);
        copy1.push_front(i);
    }

    copy1 = list;
    ASSERT_TRUE(list.size() == copy1.size());
    ASSERT_TRUE(list.back() == copy1.back());
    
}

TEST(test_constuctor_copy_2C){
    List<int> list;
    ASSERT_TRUE(list.size() == 0);

    List<int> list2;
    list2 = list;
    ASSERT_TRUE(list2.empty());
    ASSERT_TRUE(list2.size() == list.size());
}


TEST(test_assign_tri) {
    List<int> ig;
    ig.push_back(1);
    List<int> fpx;
    fpx.push_back(11);
    fpx.push_back(22);
    fpx.push_back(33);
    fpx.push_back(44);
    ig = fpx;
    assert(ig.size() == 4);
    assert(ig.front() == 11);
    assert(ig.back() == 44);
    List<int> edg;
    edg.push_back(0);
    fpx = edg;
    assert(fpx.size() == 1);
    assert(fpx.front() == 0);
    assert(fpx.back() == 0);
}

TEST(test_self_assign){
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    ASSERT_EQUAL(list.size(), 3);
    ASSERT_EQUAL(list.front(), 1);
    ASSERT_EQUAL(list.back(), 3)

    List<int>& ref = list;
    list = ref;

    ASSERT_EQUAL(list.size(), 3);
    ASSERT_EQUAL(list.front(), 1);
    ASSERT_EQUAL(list.back(), 3)
}

TEST(test_self_assign_2){
    List<int> list;
    List<int>& ref = list;
    list = ref;
    
    ASSERT_TRUE(list.empty());
}
TEST_MAIN()

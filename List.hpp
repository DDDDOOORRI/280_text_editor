#ifndef LIST_HPP
#define LIST_HPP
/* List.hpp
 *
 * doubly-linked, double-ended list with Iterator interface
 * EECS 280 List/Editor Project
 */

#include <iostream>
#include <iterator> //std::bidirectional_iterator_tag
#include <cassert>  //assert
using namespace std;  // debug


template <typename T>
class List {
  //OVERVIEW: a doubly-linked, double-ended list with Iterator interface
public:
  

  //EFFECTS:  returns true if the list is empty
  bool empty() const{
    return first == nullptr;
  }

  //EFFECTS: returns the number of elements in this List
  //HINT:    Traversing a list is really slow. Instead, keep track of the size
  //         with a private member variable. That's how std::list does it.
  int size() const{
    int count = 0;
    for(Node* current = first; current != nullptr; current = current -> next){
      count+=1;
    }
    return count;
  }

  //REQUIRES: list is not empty
  //EFFECTS: Returns the first element in the list by reference
  T & front(){
    assert(!empty());
    return first->datum;
    

  }

  //REQUIRES: list is not empty
  //EFFECTS: Returns the last element in the list by reference
  T & back(){
    assert(!empty());
    return last->datum;
  }

  //EFFECTS:  inserts datum into the front of the list
  void push_front(const T &datum){
    // after pushed new elemnt to the front, update first 
    // if empty, create 1st element (node)
    // node has nullptr as prev, nullptr as next, datum as content
      Node* newnode = new Node{ first, nullptr, datum };
      if (empty()) {
      first = last = newnode;
      }
      else {
        first->prev = newnode;
        first = newnode;
      }
    }


  //EFFECTS:  inserts datum into the back of the list
  void push_back(const T &datum){
    //Node* firstNode= new Node{nullptr, nullptr, datum};  // Create new node
    Node* insert= new Node{nullptr, last, datum}; // create new last element
    if (empty()) {
        first = last = insert;
      }
    else {
        last->next = insert;
        last = insert;
    }
  }

  //REQUIRES: list is not empty
  //MODIFIES: may invalidate list iterators
  //EFFECTS:  removes the item at the front of the list
  void pop_front(){
    assert(!empty());
    Node *to_delete = first;
    first = first->next;

    if(first == nullptr){
      last = nullptr;
    }else{
      first->prev = nullptr;
    }
    
    delete to_delete;
  }

  //REQUIRES: list is not empty
  //MODIFIES: may invalidate list iterators
  //EFFECTS:  removes the item at the back of the list
  void pop_back(){
    assert(!empty());
    Node *delete1 = last;
    if (first == last) {
        first = last = nullptr;
    } else {
        last = last->prev;
        last->next = nullptr;
    }
    delete delete1;
  }

  //MODIFIES: may invalidate list iterators
  //EFFECTS:  removes all items from the list
  void clear(){
    while(!empty()){ //each time delete the first itams
      pop_front();
    }
  }

  // You should add in a default constructor, destructor, copy constructor,
  // and overloaded assignment operator, if appropriate. If these operations
  // will work correctly without defining these, you should omit them. A user
  // of the class must be able to create, copy, assign, and destroy Lists.

  List() : first(nullptr), last(nullptr) {}

  List(const List<T>& other) : List(){copy_all(other);}

  ~List() {
        clear();
    }

  List<T>& operator=(const List<T>& other) {
    if(this == &other){
      return *this;
    }
    
      clear();
      copy_all(other);
    return *this;
  }

  friend class Iterator;

private:
  //a private type
  struct Node {
    Node *next;
    Node *prev;
    T datum;
  };

  //REQUIRES: list is empty
  //EFFECTS:  copies all nodes from other to this
  void copy_all(const List<T> &other){
    for(Node* node_ptr = other.first; node_ptr; node_ptr = node_ptr->next){
      push_back(node_ptr->datum);
    }
  }

  Node *first;   // points to first Node in list, or nullptr if list is empty
  Node *last;    // points to last Node in list, or nullptr if list is empty

public:
  ////////////////////////////////////////

  class Iterator {
  public:
    //OVERVIEW: Iterator interface to List
    
      Iterator(): list_ptr(nullptr), node_ptr(nullptr){}
    // Add a default constructor here. The default constructor must set both
    // pointer members to null pointers.  

    // add constructor for first time buffer init, so data can be linked to cursor
      Iterator(List* list) : list_ptr(list){
        
      // cursor init calls this
      // should be given a list that has at least 1 element (node)
      // this node is the "pass the end point"
      // first element (node) would be nullptr, end element would be 
      // empty 
      node_ptr = &Node{nullptr, nullptr, list};}

      Iterator(List* list, Node* node) : list_ptr(list), node_ptr(node) {}
      Iterator(const Iterator& other) : list_ptr(other.list_ptr), 
                                        node_ptr(other.node_ptr) {}

      //Iterator(Node* node) : node_ptr(node) {}
      Iterator& operator=(const Iterator& other) {
          if (this != &other){
          list_ptr = other.list_ptr;
          node_ptr = other.node_ptr;
          }
        return *this;
      }


      

      ~Iterator() {}
    
    // Add custom implementations of the destructor, copy constructor, and
    // overloaded assignment operator, if appropriate. If these operations
    // will work correctly without defining these, you should omit them. A user
    // of the class must be able to copy, assign, and destroy Iterators.



    // Your iterator should implement the following public operators:
    // *, ++ (both prefix and postfix), == and !=.
    // Equality comparisons must satisfy the following rules:
    // - two default-constructed iterators must compare equal
    // - a default-constructed iterator must compare unequal to an
    //   iterator obtained from a list, even if it is the end iterator
    // - two iterators to the same location in the same list must
    //   compare equal
    // - two iterators to different locations in the same list must
    //   compare unequal
    // - comparing iterators obtained from different lists results in
    //   undefined behavior
    //   - Your implementation can handle this however you like, but
    //     don't assume any particular behavior in your test cases --
    //     comparing iterators from different lists essentially
    //     violates the REQURES clause.
    // Note: comparing both the list and node pointers should be
    // sufficient to meet these requirements.



    // Type aliases required to work with STL algorithms. Do not modify these.
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;



    // This operator will be used to test your code. Do not modify it.
    // REQUIRES: Iterator is decrementable. All iterators associated with a
    //           list are decrementable, including end iterators, except for
    //           begin iterators (those equal to begin() on the list)
    // EFFECTS:  moves this Iterator to point to the previous element
    //           and returns a reference to this Iterator
    Iterator& operator--() { // prefix -- (e.g. --it)
      assert(list_ptr);
      if(node_ptr){
        node_ptr = node_ptr->prev;
      }else{
        node_ptr = list_ptr->last;
      }
      return *this;
    }

    // This operator will be used to test your code. Do not modify it.
    // REQUIRES: Iterator is decrementable. All iterators associated with a
    //           list are decrementable, including end iterators, except for
    //           begin iterators (those equal to begin() on the list)
    // EFFECTS:  moves this Iterator to point to the previous element
    //           and returns a copy of the original Iterator
    Iterator operator--(int /*dummy*/) { // postfix -- (e.g. it--)
      Iterator copy = *this;
      operator--();
      return copy;
    }
    
    T& operator*() const {
      assert(node_ptr != nullptr);
      return node_ptr->datum;
    }

    Iterator& operator++() {
      assert(node_ptr != nullptr);
        node_ptr = node_ptr->next;
      return *this;
    }

    Iterator operator++(int) {
      Iterator copy = *this;
      operator++();
      return copy;
    }


    bool operator == (const Iterator& compare) const{
      //cout<<"got here"<<endl;
      return list_ptr == compare.list_ptr && node_ptr == compare.node_ptr;
    }
    bool operator != (const Iterator& compare) const{
      return !(list_ptr == compare.list_ptr && node_ptr == compare.node_ptr);
    }
    // REQUIRES: Iterator is dereferenceable
    // EFFECTS: returns the underlying element by pointer
    // NOTE: T must be a class type to use the syntax it->. If T has a
    //       member variable f, then it->f accesses f on the
    //       underlying T element.
    T* operator->() const {
      return &operator*();
    }

    Node* get_node_ptr() const {
        return node_ptr;
    }

    const List* get_list_ptr() const {
        return list_ptr;
    }

    friend Iterator List::begin() const;
    friend Iterator List::end() const;
    friend Iterator List::insert(Iterator i, const T &datum);
    friend Iterator List::erase(Iterator i);


  private:
    const List *list_ptr; //pointer to the List associated with this Iterator
    Node *node_ptr; //current Iterator position is a List node
    // add any additional necessary member variables here


    // add any friend declarations here
    friend class List;

    // construct an Iterator at a specific position in the given List
    //Iterator(const List *lp, Node *np);
    Iterator(const List *lp, Node *np): list_ptr(lp), node_ptr(np){}

  };//List::Iterator
  ////////////////////////////////////////

  // return an Iterator pointing to the first element
  Iterator begin() const{
    return Iterator(this, first);
  }

  // return an Iterator pointing to "past the end"
  Iterator end() const{
    return Iterator(this, nullptr);
  }

  //REQUIRES: i is a valid, dereferenceable iterator associated with this list
  //MODIFIES: may invalidate other list iterators
  //EFFECTS: Removes a single element from the list container.
  //         Returns An iterator pointing to the element that followed the
  //         element erased by the function call
  Iterator erase(Iterator i){
    Node *temp = i.node_ptr;
    Iterator shouldreturn = Iterator(this, temp->next);

    if (temp == first) {
      pop_front();
    } else if (temp == last) {
      pop_back();
    } else {
      temp->prev->next = temp->next;
      temp->next->prev = temp->prev;
      delete temp;
    }

      return shouldreturn;
    }

  //REQUIRES: i is a valid iterator associated with this list
  //EFFECTS: Inserts datum before the element at the specified position.
  //         Returns an iterator to the the newly inserted element.
  Iterator insert(Iterator i, const T &datum){
    //Node* newnode = new Node{nullptr, nullptr, datum};
    // if at beginning of the linked list
    //cout<<"got here"<<endl;
    if (i == begin()) {
        push_front(datum);
        return begin();
    } else if (i == end()) {
        push_back(datum);
        return Iterator(this, last);
    } else {
        Node* newNode = new Node{nullptr, nullptr, datum};
        Node* temp = i.node_ptr;
        newNode->next = temp;
        newNode->prev = temp->prev;
        temp->prev->next = newNode;
        temp->prev = newNode;
        return Iterator(this, newNode);
    }
  }

};//List


////////////////////////////////////////////////////////////////////////////////
// Add your member function implementations below or in the class above
// (your choice). Do not change the public interface of List, although you
// may add the Big Three if needed.  Do add the public member functions for
// Iterator.

#endif // Do not remove this. Write all your code above this line.

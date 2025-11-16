#include <iostream>
#include "MyIterator.h"

using namespace std;

template<typename T, typename Ref, typename Ptr, size_t BufSiz>
class __deque_iterator : public MyIterator<T>{
public:
    typedef __deque_iterator<T, T&, T*, BufSiz> iterator;
    typedef __deque_iterator<T, const T&, const T*, BufSiz> const_iterator;
    typedef T& reference;
    static size_t buffer_size() {return __deque_buffer_size(BufSiz, sizeof(T));}
    typedef T** map_pointer;
    typedef __deque_iterator self;

    T* cur;
    T* first;
    T* last;
    map_pointer node;

    typename MyIterator<T>::reference operator*() const {return *cur;}
    typename MyIterator<T>::pointer operator->() const {return cur;}
    typename MyIterator<T>::difference_type operator-(const self& x) const {
       return (typename MyIterator<T>::difference_type)(node - x.node - 1) * buffer_size() + (last - cur) + (x.cur - x.first);
    }
    self& operator++() {
        ++cur;
        if(cur == last){
            set_node(node + 1);
            cur = first;
        }
        return *this;
    }
    self operator++(int) {
        self tmp =  *this;
        ++*this;
        return tmp;
    }
    self& operator--() {
        if(cur == first){
            set_node(node - 1);
            cur = last;
        }
        cur--;
        return *this;
    }
    self operator--(int){
        self tmp = *this;
        --(*this);
        return tmp;
    }

    self& operator+=(typename MyIterator<T>::difference_type n){
        typename MyIterator<T>::difference_type offset = n + (cur - first);
        if(offset >= 0 && offset < (typename MyIterator<T>::difference_type)(buffer_size())){
            cur += n;
        }else{
            typename MyIterator<T>::difference_type node_offset = offset > 0 ? offset / buffer_size() : (offset - 1) / buffer_size() - 1;
            set_node(node + node_offset);
            cur = first + offset - (buffer_size() * node_offset);
        }
        return *this;
    }
    self operator+(typename MyIterator<T>::difference_type n) {
        self tmp = *this;
        return tmp += n;
    }

    self& operator-=(typename MyIterator<T>::difference_type n) {return *this += -n;}
    self operator-(typename MyIterator<T>::difference_type n) {
        self tmp = *this;
        return tmp -= n;
    }

    reference operator[](typename MyIterator<T>::difference_type n){
        return *(*this + n);
    }

    bool operator==(const self& x) const {return this->cur == x.cur;}
    bool operator!=(const self& x) const {return this->cur != x.cur;}
    bool operator<(const self& x) const {
        return node == x.node ? (cur < x.cur) : (node < x.node); 
    }
    
private:
    static size_t __deque_buffer_size(size_t n, size_t sz){
        return n != 0 ? n : (sz < 512 ? size_t(512 / sz) : size_t(1));
    }
public:
    void set_node(map_pointer new_node){
        node = new_node;
        first = *new_node;
        last = first + (size_t)buffer_size();
    }
};
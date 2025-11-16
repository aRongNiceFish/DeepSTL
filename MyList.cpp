#pragma once
#include <iostream>
#include "MyIterator.h"
#include "MyAllocator.h"

using namespace std;

//定义节点
template<typename T>
class M__list__node{
public:
    typedef void* void_pointer;
    void_pointer prev;
    void_pointer next;
    T m_data;
};

//定义迭代器
template<typename T, typename Ref, typename Ptr>
class M__list__iterator{
public:
    typedef M__list__iterator<T, T&, T*> iterator;
    typedef M__list__iterator<T, Ref, Ptr> self;

    typedef Mbidrectional_iterator_tag iterator_category;
    typedef T value_type;
    typedef Ref reference;
    typedef Ptr pointer;
    typedef M__list__node<T>* link_type;
    typedef size_t size;
    typedef ptrdiff_t difference_type;

    link_type m_node;

    M__list__iterator(link_type x) : m_node(x){}
    M__list__iterator(){}
    M__list__iterator(const iterator& x) : m_node(x.m_node){}  

    bool operator==(const self& x) const {return x.m_node == m_node;}
    bool operator!=(const self& x) const {return x.m_node != m_node;}

    reference operator*() const {return (*m_node).m_data;}
    pointer operator->() const {return &(oprtator*());}

    self& operator++(){
        node = (link_type)((*m_node).next);
        return *this;
    }
    self& operator++(int){
        self tmp = *this;
        ++*this;
        return tmp;
    }

    self& operator--(){
        node = (link_type)((*m_node).prev);
        return *this;
    }
    self& operator--(int){
        self tmp = *this;
        --*this;
        return tmp;
    }
};

template<typename T, typename Alloc = MyAlloc<T>>
class Mylist{
public:
    typedef M__list__node<T>* link_type;
    typedef M__list__node<T> list_node;
    typedef MyAlloc<list_node> list_node_allocator;//使用偏特化专属定义的list专用配置器
    Mylist(){empty_initialize();}
protected:
    link_type node;
    link_type get_node(){ return list_node_allocator::allocate();}
    void put_node(link_type p){list_node_allocator::deallocate(p);}
    link_type create_node(const T& data){
        link_type node = get_node();
        Mconstruct(&(node->m_data), data);//全局构造函数
        return node;
    }
    void destroy_node(link_type p){
        Mdestory(&(p->m_data));
        put_node(p);
    }
    void empty_initialize(){
        node = get_node();
        node->next = node;
        node->prev = node;
    }
public:
    M__list__iterator::iterator begin() {return (*node).next;}
    M__list__iterator::iterator end() {return node;}
    bool empty() { return node->next == node;}
    size_t size() const{
        size_t result = 0;
        result = Mdistance(begin(), end());
        return result;
    }
    M__list__iterator::reference front(){return *begin();}
    M__list__iterator::reference back(){return *(end() - 1);}
};

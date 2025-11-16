#include <iostream>
#include "MyAllocator.h"
#include "MyDequeIterator.h"

template <typename T, typename Alloc = MyAlloc<T>, size_t Bufsiz = 0>
class Mydeque
{
public:
    typedef T value_type;
    typedef T &reference;
    typedef value_type *pointer;
    typedef size_t size_type;
    typedef __deque_iterator<T, T &, T *, Bufsiz> iterator;

    Mydeque(size_t n, const value_type &value) : start(), finish(), map(0), map_size(0)
    {
        fill_initialize(n, value);
    }

    iterator begin() { return start; }
    iterator end() { return finish; }

    reference operator[](size_type n)
    {
        return start[static_cast<typename MyIterator<T>::difference_type>(n)];
    }
    reference front() { return *start; }
    reference back()
    {
        iterator tmp = finish;
        --tmp;
        return *tmp;
    }

    size_type size() const
    {
        return finish - start;
        ;
    }
    size_type buffer_size() const
    {
        return (size_type)Bufsiz;
    }
    size_type max_size() const
    {
        return size_type(-1);
    }
    bool empty()
    {
        return start == finish;
    }

    void push_back(const value_type & t){
        if(finish.cur != finish.last - 1){
            construct(finish.cur, t);
            ++finish.cur;
        }else{
            push_back_aux(t);
        }
    }
    void pop_back(){
        if(finish.cur != finish.first){
            --finish.cur;
            destroy(finish.cur);
        }else{
            pop_back_aux();
        }
    }
    void push_front(const value_type & t){
        if(start.cur != start.first){
            construct(start.cur - 1, t);
            --start.cur;
        }else{
            push_front_aux(t);
        }
    }
    void pop_front(){
        if(start.cur != start.last - 1){
            destroy(start.cur);
            ++start.cur;
        }else{
            pop_front_aux();
        }
    }
    iterator erase(iterator pos){
        iterator next = pos;
        size_type index = pos - start;
        ++next;
        if(index < size() >> 1){
            copy_backward(start, pos, next);
            pop_front();
        }else{
            copy(next, finish, pos);
            pop_back();
        }
        return start + index;
    }
    iterator erase(iterator first, iterator last){
        if(first == start && last == finish){
            clear();
            return finish;
        }else{
            size_type n = last - first;
            size_type elem_node = first - start;
            if((elem_node) < (size() - n) / 2){
                copy_backward(start, first, last);
                iterator new_start = start + n;
                destroy(start.cur, new_start.cur);
                for(map_pointer cur = start.node; cur != new_start.node; ++cur){
                     Alloc::deallocate(*cur, buffer_size());
                }
                start = new_start;
            }else{
                copy(last, finish, first);
                iterator new_finish = finish - n;
                destroy(new_finish.cur, finish.cur);
                for(map_pointer cur = new_finish.node; cur != finish.node; ++cur){
                    Alloc::deallocate(*cur, buffer_size());
                }
                finish = new_finish;
            }
            return start + elem_node;
        }
    }
    void clear(){
        for(map_pointer node = start.node + 1; node < finish.node; ++node){
            destroy(*node, *node + buffer_size());
            Alloc::deallocate(*node, buffer_size());
        }
        if(start.node != finish.node){
            destroy(start.cur, start.last);
            destroy(finish.first, finish.cur);
            Alloc::deallocate(finish.first, buffer_size());
        }else{
            destroy(start.cur, finish.cur);
            finish = start;
        }
    }

    iterator insert(iterator position, const value_type & x){
        if(position == start){
            push_front(x);
            return start;
        }else if(position == finish){
            push_back(x);
            iterator tmp = finish;
            --tmp;
            return tmp;
        }else{
            return insert_aux(position, x);
        }
    }
protected:
    typedef pointer *map_pointer;
    typedef MyAlloc<value_type, Alloc> data_allocator;
    typedef MyAlloc<pointer, Alloc> map_allocator;
    iterator start;
    iterator finish;
    map_pointer map;
    size_type map_size;

    void fill_initialize(size_type n, const value_type &value)
    {
        create_map_and_nodes(n);
        map_pointer cur;
        try
        {
            for (cur = start.node; cur != finish.node; ++cur)
                uninitialized_fill(*cur, *cur + Bufsiz, value);
            uninitialized_fill(finish.first, finish.cur, value);
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
    }

    void destroy(T* ptr){
        if (!std::is_trivially_destructible<T>::value) {
            ptr->~T();
        }
    }

    void destroy(T* ptr1, T* ptr2){
        for(T* ptr = ptr1; ptr != ptr2; ++ptr){
            destroy(ptr);
        } 
    }

    void create_map_and_nodes(size_type num_elements)
    {
        size_type num_nodes = num_elements / buffer_size() + 1;
        map_size = max(initial_map_size(), num_nodes + 2);
        map = MyAlloc<pointer>::allocate(map_size);
        map_pointer nstart = map + (map_size - num_nodes) / 2;
        map_pointer nfinish = nstart + num_nodes - 1;
        map_pointer cur;
        try
        {
            for (cur = nstart; cur <= nfinish; ++cur)
            {
                *cur = allocate_node();
            }
        }
        catch (const std::bad_alloc &e)
        {
            --cur;
            while (cur >= nstart)
            {
                Alloc::deallocate(*cur, Bufsiz);
                --cur;
            }
            throw;
        }

        start.set_node(nstart);
        start.cur = start.first;
        finish.set_node(nfinish);
        finish.cur = finish.first + num_elements % Bufsiz;
    }
    void uninitialized_fill(pointer pstart, pointer pend, const value_type & value)
    {
        pointer pcur;
        for (pcur = pstart; pcur != pend; ++pcur)
        {
            *pcur = value;
        }
    }
    //构造新元素
    void construct(pointer ptr, const value_type & t){
        *ptr = t;
    }
    //在当前区块插入最后一个元素
    void push_back_aux(const value_type & t){
        construct(finish.cur, t);
        try
        {
            *(finish.node + 1) = allocate_node();
            finish.set_node(finish.node + 1);
            finish.cur = finish.first;
        }
        catch(const std::exception& e)
        {
            Alloc::deallocate(*(finish.node + 1), Bufsiz);
            std::cerr << e.what() << '\n';
        }
            
    }
    void push_front_aux(const value_type & t){
            *(start.node - 1) = allocate_node();
        try{
            start.set_node(start.node - 1);
            start.cur = (start.last - 1);
            construct(start.cur, t);
        }
        catch(const std::exception& e)
        {
            start.set_node(start.node + 1);
            start.cur = start.first;
            std::cerr << e.what() << '\n';
            throw;
        }
        
    }
    void pop_back_aux(){
        Alloc::deallocate(finish.first);
        finish.set_node(finish.node - 1);
        finish.cur = finish.last - 1;
        destroy(finish.cur);
    }
    void pop_front_aux(){
        Alloc::deallocate(start.first);
        start.set_node(start.node + 1);
        start.cur = start.first;
    }
    
    iterator insert_aux(iterator position, const value_type& x){
        size_type index = position - start;
        if(index < size() / 2){
            push_front(x);
            iterator front1 = start + 1;
            copy(front1, position, start);
        }else{
            push_back(x);
            iterator back1 = finish - 1;
            copy_backward(position, back1 - 1 , finish - 1);
        }
        *position = x;
        return position;
    }

    size_type initial_map_size() { return (size_type)Bufsiz; }
    pointer allocate_node() { return Alloc::allocate(Bufsiz); }
};

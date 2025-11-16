#pragma once
#include <iostream>
#include "MyAllocator.h"

using namespace std;

template<typename T, typename Alloc = MyAlloc<T>>
class MyVector{
public:
    typedef T value_type;
    typedef value_type* pointer;
    typedef value_type* iterator;
    typedef value_type& reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef Miterator_traits<T*> iterator_traits;

protected:
    typedef MyAlloc<T> data_allocator;
    iterator start;
    iterator finish;
    iterator end_of_storage;

    void insert_aux(iterator position, const T& x);
    void deallocate(){
        if(start)
            data_allocator::deallocate(start, end_of_storage - start);
    }
    
    iterator allocate_and_fill(size_type n, const T& x){
        iterator result = data_allocator::allocate(n);
        Muninitialized_fill_n(result, n, x);
        return result;
    }

    void fill_initialize(size_type n, const T& value){
        start = allocate_and_fill(n, value);
        finish = start + n;
        end_of_storage = finish;
    }

public:
    iterator begin(){return start;}
    iterator end(){return finish;}
    size_type size(){return (size_type)(finish - start);}
    size_type capacity(){
        return size_type(end_of_storage - begin());
    }
    void insert(iterator position, size_type n, const T& value);
    bool empty(){return begin() == end();}
    reference operator[](size_type n){return *(start + n);}

    MyVector() : start(nullptr), finish(nullptr), end_of_storage(nullptr){}
    MyVector(size_type n, const T& value){fill_initialize(n, value);}
    explicit MyVector(size_type n){fill_initialize(n, T());}
    ~MyVector(){
        Mdestory(start, finish);
        deallocate();
    }
    reference front(){return *start;}
    reference back(){return *(finish - 1);}

    void push_back(const T& value){
        if(finish != end_of_storage){
            Mconstruct(finish, value);
            ++finish;
        }else{
            insert_aux(finish, value);
        }
    }

    void pop_back(){
        --finish;
        Mdestory(finish);
    }
    iterator erase(iterator first, iterator last){
        Mdestory(first, last);
        std::copy(last, finish, first);
        finish -= (last - first);
        return first;
    }

    iterator erase(iterator position){
        if(position + 1 != finish){
            std::copy(position + 1, finish, position);    
        --finish;
        return position;
        }
    }
    void resize(size_type new_size, const T& value){
        if(new_size < size()){
            size_type n = (size_type)(size() - new_size);
            for(; n > 0; --n)
            {
                erase(finish - 1);
            }
        }else{
            insert(end(), new_size - size(), value);
        }
    }

    void resize(size_type new_size) {resize(new_size, T());}
    void clear(){
        while (start != finish)
        {
            erase(start);
        }
    }
};

template<typename T, typename Alloc>
void MyVector<T, Alloc>::insert_aux(iterator position, const T& x){
    if(finish != end_of_storage){
        iterator TemPos = finish - 1;
        ++finish;
        while (TemPos != position)
        {
            Mconstruct((TemPos + 1), *TemPos);
            --TemPos;
        }
        Mconstruct(position, x);
    }
    else{
        size_type old_size = size();
        size_type len = old_size == 0 ? 1 : 2 * old_size;
        iterator new_start = data_allocator::allocate(len);//这里返回的是指向空间首地址
        iterator new_finish = new_start;
        try
        {
            new_finish = Muninitialized_copy(start, position, new_start);
            Mconstruct(new_finish, x);
            ++new_finish;
            new_finish = Muninitialized_copy(position, finish, new_finish);
        }
        catch(...)
        {
            Mdestory(new_start, new_finish);
            data_allocator::deallocate(new_start, len);
            std::cerr << "insert_auxErr " << std::endl;
            throw;
        }
        Mdestory(start, finish);
        deallocate();
        start = new_start;
        finish = new_finish;
        end_of_storage = new_start + len;
    }   
}

template<typename T, typename Alloc>
void MyVector<T, Alloc>::insert(iterator position, size_type n, const T& value){
    if(n != 0){
        if((size_type)(end_of_storage - finish) >= n){
            T x_copy = value;
            const size_type elems_after = finish - position;
            iterator old_finish = finish;
            if(elems_after > n){
                Muninitialized_copy(finish - n, finish, finish);
                Muninitialized_copy(position, position + n, x_copy);
                finish += n;
            }else{
                Muninitialized_fill_n(finish, n - elems_after, x_copy);//考虑n > finish 的情况
                finish += (n - elems_after);
                Muninitialized_copy(position, old_finish, finish);
                std::fill(position, old_finish, x_copy);
            }
        }else{
            const size_type old_size = size();
            size_type len = old_size + std::max(old_size, n);
            iterator new_start = data_allocator::allocate(len);
            iterator new_finish = new_start;
            try
            {
                new_finish = Muninitialized_copy(start, position, new_start);
                new_finish = Muninitialized_fill_n(new_finish, n, value);
                new_finish = Muninitialized_copy(position, finish, new_finish);
            }
            catch(...)
            {
                Mdestory(new_start, new_finish);
                data_allocator::deallocate(new_start, len);
                std::cerr << "InsertErr "  << std::endl;
                throw;
            }
            Mdestory(start, finish);
            deallocate();
            start = new_start;
            finish = new_finish;
            end_of_storage = new_start + len;
        }
    }
}


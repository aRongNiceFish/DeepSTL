#pragma once
#include <iostream>
#include "AllocateFirst.h"

enum {__ALLIGN = 8};
enum {_MAX_BYTES = 128};
enum {__NFREELISTS = _MAX_BYTES / __ALLIGN};

template<bool threads, int inst>
class __default_alloc_template{
private:
    //将bytes上调至8的倍数
    static size_t ROUND_UP(size_t bytes){
        return (((bytes) + __ALLIGN - 1) & ~(__ALLIGN - 1));
    }

    union obj{
        union obj* free_list_link;
        char client_data[1];
    };

    static obj* free_list[__NFREELISTS];
    //选择第几号区块
    static size_t FREEINDEX_LIST(size_t bytes){
        return (((bytes) + __ALLIGN - 1)/__ALLIGN -1); 
    }
    
    static void *refill(size_t n);
    static char * chunk_alloc(size_t size, int &nobjs);
    
    static char* start_free;
    static char* end_free;
    static size_t heap_size;

public:
    static void* allocate(size_t n);
    static void deallocate(void * p, size_t n);
    static void* reallocate(void* p, size_t n, size_t new_n);

};

template<bool threads, int inst>
char* __default_alloc_template<threads, inst>::start_free = 0;

template<bool threads, int inst>
char* __default_alloc_template<threads, inst>::end_free = 0;

template<bool threads, int inst>
size_t __default_alloc_template<threads, inst>::heap_size = 0;

template<bool threads, int inst>
typename __default_alloc_template<threads, inst>::obj * __default_alloc_template<threads, inst>::free_list[__NFREELISTS] = 
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};

template<bool thread, int inst>
void * __default_alloc_template<thread, inst>::allocate(size_t n){
    obj ** my_free_list;
    obj * result;
    if(n > (size_t)_MAX_BYTES){
        return __malloc_alloc_template<inst>::allocate(n);
    }
    //这里依靠的是指针移动进行加减
    my_free_list = free_list + FREEINDEX_LIST(n);

    result = *my_free_list;
    if(result == 0){
        void *r = refill(ROUND_UP(n));
        return r;
    }

    *my_free_list = result -> free_list_link;
    return result;
}

template<bool thread, int inst>
void __default_alloc_template<thread, inst>::deallocate(void *p, size_t n){
    obj *q = (obj*)p;
    obj * volatile * my_free_list;
    
    if(n > (size_t)_MAX_BYTES){
        __malloc_alloc_template<inst>::deallocate(p);
    }
    my_free_list = free_list + FREEINDEX_LIST(n);
    q ->free_list_link = *my_free_list;
    *my_free_list = q;
}

//在内存池中默认取出20个区块加到free_list的某一个列中
template<bool thread, int inst>
void * __default_alloc_template<thread, inst>::refill(size_t n){
    int nobjs = 20;
    char * chunk = chunk_alloc(n, nobjs);
    obj * volatile *my_free_list;
    obj * result;
    obj * current_obj, * next_obj;
    int i;
    
    if(1 == nobjs) return chunk;
    my_free_list = free_list + FREEINDEX_LIST(n);
    result = (obj*)chunk;

    *my_free_list = next_obj = (obj*)(chunk + n);
    for(i = 1; ; i++){
        current_obj = next_obj;
        next_obj = (obj*)((char*)next_obj + n);
        if(nobjs - 1 == i){
            current_obj -> free_list_link = 0;
            break;
        }else{
            current_obj -> free_list_link = next_obj;
        }
    }
    return(result);
}

template<bool thread, int inst>
char * __default_alloc_template<thread, inst>::chunk_alloc(size_t size, int& nobjs){
    char * results;
    size_t total_bytes = size * nobjs;
    size_t bytes_left = end_free - start_free;
    if(bytes_left >= total_bytes){
        results = start_free;
        start_free += total_bytes;
        return results;
    }else if(bytes_left >= size){
        nobjs = bytes_left/size;
        total_bytes = size * nobjs;
        results = start_free;
        start_free += total_bytes;
        return results;
    }else{
        size_t bytes_to_get = 2 * total_bytes + ROUND_UP(heap_size >> 4);
        if(bytes_left > 0){
            obj ** my_free_list = free_list + FREEINDEX_LIST(bytes_left);
            ((obj*)start_free) -> free_list_link = *my_free_list;
            *my_free_list = (obj*)start_free;
        }

        start_free = (char*)malloc(bytes_to_get);
        if(0 == start_free){
            int i;
            obj* volatile * my_free_list;
            obj* p;
            for(i = size; i <= _MAX_BYTES; i += __ALLIGN){
                my_free_list = free_list + FREEINDEX_LIST(i);
                p = *my_free_list;
                if(0 != p){
                    *my_free_list = p -> free_list_link;
                    start_free = (char*)p;
                    end_free = start_free + i;
                    return (chunk_alloc(size, nobjs));
                }
            }
            end_free = 0;
            start_free = (char*)malloc_alloc::allocate(bytes_to_get);
        }
        heap_size += bytes_to_get;
        end_free = start_free + bytes_to_get;
        return(chunk_alloc(size, nobjs));
    }
}


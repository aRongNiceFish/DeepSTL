#if 0
#include <new.h>
define __THROW_BAD_ALLOC throw bad_alloc
#elif !defined(__THROW_BAD_ALLOC)
#include <iostream>
#include <type_traits>
#include <algorithm>
#include "MyIterator.h"
#define __THROW_BAD_ALLOC std::cerr<<"out of memory" <<std::endl;exit(1)
#endif

template<int inst>
class __malloc_alloc_template{
public:

    static void * oom_alloc(size_t);
    static void * oom_realloc(void*, size_t);
    static void (* __malloc_alloc_oom_handler)();

    static void * allocate(size_t n){
        void * result = malloc(n);
        if(result == 0){
            result = oom_alloc(n);
        }
        return result;
    }

    static void * reallocate(void * p, size_t n){
        void * result = malloc(n);
        if(0 == result) result = oom_realloc(p, n);
        return result;
    }

    static void deallocate(void * p){
        free(p);
    }

    static void (* set_malloc_handler(void(*f)()))(){
        void (* old)() = __malloc_alloc_oom_handler;
        __malloc_alloc_oom_handler = f;
        return old;
    }

};

template<int inst>
void (* __malloc_alloc_template<inst>::__malloc_alloc_oom_handler)() = 0;

template<int inst>
void * __malloc_alloc_template<inst>::oom_alloc(size_t n){
    void (*my_alloc_handler)();
    void *result;
    for(;;){
        my_alloc_handler = __malloc_alloc_oom_handler;
        if(0 == my_alloc_handler) __THROW_BAD_ALLOC;
        (*my_alloc_handler);
        result = malloc(n);
        if(result) return result;
    }
}

template<int inst>
void * __malloc_alloc_template<inst>::oom_realloc(void* p, size_t n){
    void (*my_alloc_handler)();
    void *result;
    for(;;){
        my_alloc_handler = __malloc_alloc_oom_handler;
        if(0 == my_alloc_handler) __THROW_BAD_ALLOC;
        (*my_alloc_handler);
        result = realloc(p, n);
        if(result) return result;
    }
}

typedef __malloc_alloc_template<0> malloc_alloc;

template<typename T1, typename T2>
inline void Mconstruct(T1 * p, T2 & value){
    new(p) T1(value);
}

template<typename T>
inline void Mdestory(T * pointer){
    pointer->~T();
}

template<typename ForwardIterator>
inline void M__destory_aux(ForwardIterator first, ForwardIterator last, std::false_type){
    for(; first < last; ++first){
        Mdestory(&*first);
    }
}

template<typename ForwardIterator>
inline void M__destory_aux(ForwardIterator first, ForwardIterator last, std::true_type){
}

template<typename ForwardIterator, typename T>
inline void M_destory(ForwardIterator first, ForwardIterator last, T*){
    typedef std::is_trivially_destructible<T> trival_destructor;
    M__destory_aux(first, last, trival_destructor());
}

template<typename ForwardIterator>
inline void Mdestory(ForwardIterator first, ForwardIterator last){
    M_destory(first, last, typename std::iterator_traits<ForwardIterator>::pointer());
}

template<typename ForwardIterator, typename Size, typename T>
inline ForwardIterator M__uninitialized__fill_n_aux(ForwardIterator first, Size n, const T& x, std::true_type){
    return std::fill_n(first, n, x);
}

template<typename ForwardIterator, typename Size, typename T>
ForwardIterator M__uninitialized__fill_n_aux(ForwardIterator first, Size n, const T& x, std::false_type){
    ForwardIterator cur = first;
    for(; n > 0; --n, ++cur){
        Mconstruct(&*cur, x);
    }
    return cur;
}

template<typename ForwardIterator, typename Size, typename T, typename T1>
inline ForwardIterator M__uninitialized_fill_n(ForwardIterator first, Size n, const T& x, T1*){
    return M__uninitialized__fill_n_aux(first, n, x, typename std::is_pod<T1>::type());
}

template<typename ForwardIterator, typename Size, typename T>
inline ForwardIterator Muninitialized_fill_n(ForwardIterator first, Size n, const T& x){
    return M__uninitialized_fill_n(first, n, x, typename std::iterator_traits<ForwardIterator>::pointer());
}

template<typename InputIterator, typename ForwardIterator>
inline ForwardIterator M_uninitialized_copy_aux(InputIterator first, InputIterator last, ForwardIterator result, std::true_type){
    return std::copy(first, last, result);
}

template<typename InputIterator, typename ForwardIterator>//这里接受result，返回尾后迭代器，其中result指向所分配区域的首元素
inline ForwardIterator M_uninitialized_copy_aux(InputIterator first, InputIterator last, ForwardIterator result, std::false_type){
    ForwardIterator cur = result;
    for(; first != last; ++first, ++cur){
        Mconstruct(&*cur, *first);
    }
    return cur;
}

template<typename InputIterator, typename ForwardIterator, typename T>
inline ForwardIterator M_uninitialized_copy(InputIterator first, InputIterator last, ForwardIterator result, T){
    return M_uninitialized_copy_aux(first, last, result, typename std::is_pod<T>::type());
}

template<typename InputIterator, typename ForwardIterator>
inline ForwardIterator Muninitialized_copy(InputIterator first, InputIterator last, ForwardIterator result){
    return M_uninitialized_copy(first, last, result, typename std::iterator_traits<InputIterator>::value_type());
}



template<typename InputIterator = char*, typename ForwardIterator = char *>
inline char* Muninitialized_copy(char* first, char* last, char* result){
    memmove(result, first, last - first);
    return result + (last - first);
}

template<typename ForwardIterator, typename T>
inline void Muninitialized_fill(ForwardIterator first, ForwardIterator last, const T& value){
    M_uninitialized_fill(first, last, value, std::iterator_traits<ForwardIterator>::value_type());
}

template<typename ForwardIterator, typename T1, typename T2>
inline void M_uninitialized_fill(ForwardIterator first, ForwardIterator last, const T1& value, T2){
    M_uninitialized_fill_aux(first, last, value, std::is_pod<T1>::type);
}

template<typename ForwardIterator, typename T>
inline void M_uninitialized_fill_aux(ForwardIterator first, ForwardIterator last, const T& value, std::true_type){
    std::fill(first, last, value);
}

template<typename ForwardIterator, typename T>//这里接受result，返回尾后迭代器，其中result指向所分配区域的首元素
inline void M_uninitialized_fill_aux(ForwardIterator first, ForwardIterator last, const T& value, std::false_type){
    ForwardIterator cur = first;
    for(; first != last; ++cur)
        Mconstruct(&*cur, value);
}
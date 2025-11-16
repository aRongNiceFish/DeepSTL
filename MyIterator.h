#ifndef MY_ITERATOR_H
#define MY_ITERATOR_H
#include <iostream>
#include <cstddef>

using namespace std;

class Minput_iterator_tag{};
class Moutput_iterator_tag{};
class Mforward_iterator_tag : public Minput_iterator_tag{};
class Mbidrectional_iterator_tag : public Mforward_iterator_tag{};
class Mrandom_access_iterator_tag : public Mbidrectional_iterator_tag{};

template<typename T>
class MyIterator{
public:
    typedef Mrandom_access_iterator_tag iterator_category;
    typedef T value_type;
    typedef ptrdiff_t difference_type;
    typedef T* pointer;
    typedef T& reference;
    T * ptr;
    MyIterator(T * p = 0) : ptr(p){}
    T& operator*(){return *ptr;}
    MyIterator operator+(difference_type n) {MyIterator tmp = *this; tmp.ptr+= n; return tmp;}
    MyIterator& operator++(){ ++ptr; return *this;}
    MyIterator& operator+=(difference_type n) { ptr += n; return *this; }
    difference_type operator-(const MyIterator& rhs){return ptr - rhs.ptr;}
};

//这里的I是一个MyIterator类型的迭代器
template<typename I>
class Miterator_traits{
public:
    typedef typename I::iterator_category iterator_category;
    typedef typename I::value_type value_type; 
    typedef typename I::difference_type difference_type;
    typedef typename I::pointer pointer;
    typedef typename I::reference reference;
};

template<typename T>
class Miterator_traits<T*>{
public:
    typedef T value_type;
    typedef ptrdiff_t difference_type;
    typedef T* pointer;
    typedef T& reference;
    typedef Mrandom_access_iterator_tag iterator_category;
};

template<typename T>
class Miterator_traits<const T*>{
public:
    typedef T value_type;
    typedef ptrdiff_t difference_type;
    typedef const T* pointer;
    typedef const T& reference;
    typedef Mrandom_access_iterator_tag iterator_category;
};

template<typename Iterator>
inline typename Miterator_traits<Iterator>::iterator_category iterator_category(const Iterator&){
    typedef typename Miterator_traits<Iterator>::iterator_category category;
    return category();
}

template<typename Iterator>
inline typename Miterator_traits<Iterator>::difference_type* distance_type(const Iterator&){
    return static_cast<typename Miterator_traits<Iterator>::difference_type*>(0);
}

template<typename Iterator>
inline typename Miterator_traits<Iterator>::value_type* value_type(const Iterator&){
    return static_cast<typename Miterator_traits<Iterator>::value_type*>(0);//指向0即指向nullptr
}

template<class InputIterator, class Distance>
inline void __advance(InputIterator & i, Distance n, Minput_iterator_tag){
    while (n--) ++i;
}

/*可通过继承关系实现，不需要另外通过函数调用
template<class InputIterator, class Distance>
inline void __advance(InputIterator & i, Distance n, forward_iterator_tag){
    __advance(i, n, input_iterator_tag());
}*/

template<class InputIterator, class Distance>
inline void __advance(InputIterator & i, Distance n, Mbidrectional_iterator_tag){
    if(n > 0){
        while (n--) ++i;
    }else{
        while (n++) --i;
    }
}

template<class InputIterator, class Distance>
inline void __advance(InputIterator & i, Distance n, Mrandom_access_iterator_tag){
    i += n;
}

template<class InputIterator, class Distance>
inline void Madvance(InputIterator & i, Distance n){
    __advance(i, n, typename Miterator_traits<InputIterator>::iterator_category());
}

template<class IntputIterator>
inline typename Miterator_traits<IntputIterator>::difference_type __distance(IntputIterator first, IntputIterator last, Minput_iterator_tag){
    typename Miterator_traits<IntputIterator>::difference_type n = 0;
    while (first != last)
    {
        ++first;
        ++n;
    }
    return n;
}

template<class RadomAccessIterator>
inline typename Miterator_traits<RadomAccessIterator>::difference_type __distance(RadomAccessIterator first, RadomAccessIterator last, Mrandom_access_iterator_tag){
    return first - last;
}


template<class InputIterator>
inline typename Miterator_traits<InputIterator>::difference_type Mdistance(InputIterator first, InputIterator last){
    typedef typename Miterator_traits<InputIterator>::iterator_category catagory;
    return __distance(first, last, catagory());
}
#endif





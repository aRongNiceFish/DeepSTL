#include <iostream>
#include "MyDeque.h"

template<typename T, typename Sequence = Mydeque<T>>
class stack{
public:
    friend bool operator==(const stack<T, Sequence>& , const stack<T, Sequence>&);
    friend bool operator<(const stack<T, Sequence>& , const stack<T, Sequence>&);
    typedef typename Sequence::value_type value_type;
    typedef typename Sequence::size_type size_type;
    typedef typename Sequence::reference reference;
    typedef typename Sequence::const_reference const_reference;
protected:
    Sequence c;
public:
    bool empty() const {return c.empty();}

};


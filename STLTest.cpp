#include "MyDeque.h"
#include <iostream>

using namespace std;

int main(){
    Mydeque<int, MyAlloc<int>, 32> ideq(100,9); 
    std::cout << ideq[0] << std::endl;
    ideq.push_front(1);
    std::cout << ideq[0] << endl;
    ideq.push_back(20);
    std::cout << ideq[11] <<endl;
    Mydeque<int, MyAlloc<int>, 32>::iterator pos = ideq.begin();
    ideq.erase(pos + 1, pos + 99);
    for(Mydeque<int, MyAlloc<int>, 32>::iterator post = ideq.begin(); post != ideq.end(); ++post){
        cout << *post << " ";
    }
}
#include "AllocateFirst.h"

using namespace std;

int main(int argc, char const *argv[])
{
    void * p = __malloc_alloc_template<100>::allocate(100);
    cout << "address is " << p << endl;
    p = __malloc_alloc_template<100>::reallocate(p,10000);
    return 0;
}

#include "../unit_test_Heap.hpp"

bool UNIT_TEST_Heap::heap201()
{
    string name = "Heap201";

    //! data ------------------------------------
    Heap<int> heap;

    int data[] = {0, 10, 2, 20, 40, 5, 6, 70, 80, 90, 100, 7};
    int size = sizeof(data) / sizeof(data[0]);

    for (int i = 0; i < size; ++i)
    {
        heap.push(data[i]);
    }

    //! expect ----------------------------------

    string expect = "size=11;empty=0;[0,7,2,10,40,5,6,70,80,90,100]";
    heap.remove(20);
    //! output ----------------------------------
    stringstream output;
    output << "size=" << heap.size() << ";empty=" << heap.empty() << ";"
           << heap.toString();

    //! result ----------------------------------
    return printResult(output.str(), expect, name);
}
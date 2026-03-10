#include "../unit_test_Heap.hpp"

bool UNIT_TEST_Heap::heap237()
{
    string name = "Heap237";
    //! data ------------------------------------
    Heap<int> heap;
    heap.push(4);
    heap.push(2);
    heap.push(1);

    //! expect ----------------------------------
    string expect = "[0, 1, 5, 11, 22, 33, 1000, 2000, 4000, 9000, 9000, 9000]\n";

    //! output ----------------------------------
    stringstream output;

    XArrayList<int> arrayList;
    arrayList.add(11);
    arrayList.add(22);
    arrayList.add(33);
    arrayList.add(0);
    arrayList.add(1);
    arrayList.add(1000);
    arrayList.add(2000);
    arrayList.add(4000);
    arrayList.add(9000);
    arrayList.add(9000);
    arrayList.add(9000);
    arrayList.add(5);
    heap.heapsort(arrayList);
    cout << arrayList.toString() << endl;
    //! remove data -----------------------------

    //! result ----------------------------------
    return printResult("TEST HEAPSORT READ COUT.LOG", expect, name);
}
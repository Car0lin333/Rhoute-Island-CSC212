#include <iostream>
#include "MinHeap.h"

int passed = 0;
int failed = 0;

void check(const char* name, bool ok){
    if(ok){
        std::cout << "  PASS  " << name << "\n";
        passed++;
    } else {
        std::cout << "  FAIL  " << name << "\n";
        failed++;
    }
}

int main(){
    std::cout << "MinHeap tests\n";

    // brand new heap should be empty
    {
        MinHeap h;
        check("new heap is empty", h.isEmpty());
    }

    // insert one, pull it back out
    {
        MinHeap h;
        h.insert(7, 42);
        check("not empty after insert", !h.isEmpty());

        HeapNode n = h.extractMin();
        check("got the right vertex back", n.vertexId == 7);
        check("got the right cost back",   n.cost == 42);
        check("empty again after extract",  h.isEmpty());
    }

    // items come out in cost order no matter how they went in
    {
        MinHeap h;
        h.insert(0, 30);
        h.insert(1, 10);
        h.insert(2, 50);
        h.insert(3, 20);
        h.insert(4, 40);

        int prev = -1;
        bool sorted = true;
        for(int i = 0; i < 5; i++){
            HeapNode n = h.extractMin();
            if(n.cost < prev) sorted = false;
            prev = n.cost;
        }
        check("extractMin returns costs in order", sorted);
        check("empty after draining", h.isEmpty());
    }

    // duplicate costs both come out
    {
        MinHeap h;
        h.insert(0, 5);
        h.insert(1, 5);
        h.insert(2, 3);

        HeapNode a = h.extractMin();
        HeapNode b = h.extractMin();
        HeapNode c = h.extractMin();

        check("smallest cost (3) comes first", a.cost == 3);
        check("both cost-5 nodes extracted",   b.cost == 5 && c.cost == 5);
        check("empty after three extracts",     h.isEmpty());
    }

    // operations counter goes up on insert and extract
    {
        MinHeap h;
        check("ops starts at 0", h.operations == 0);

        h.insert(0, 1);
        h.insert(1, 2);
        check("ops is 2 after two inserts", h.operations == 2);

        h.extractMin();
        check("ops is 3 after one extract", h.operations == 3);
    }

    // resetOps zeroes the counter
    {
        MinHeap h;
        h.insert(0, 1);
        h.extractMin();
        h.resetOps();
        check("ops is 0 after reset", h.operations == 0);
    }

    // stress test: 100 items inserted worst-case (descending) still come out sorted
    {
        MinHeap h;
        for(int i = 99; i >= 0; i--){
            h.insert(i, i);
        }

        bool sorted = true;
        for(int i = 0; i < 100; i++){
            HeapNode n = h.extractMin();
            if(n.cost != i){ sorted = false; break; }
        }
        check("100 reverse inserts come out sorted", sorted);
        check("empty after extracting all 100",       h.isEmpty());
    }

    // summary
    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return (failed == 0) ? 0 : 1;
}

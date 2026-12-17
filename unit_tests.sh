echo "  Building unit tests..."
g++ src/tests.cpp src/MinHeap.cpp -o rhoute_tests
echo "  Running unit tests..."
./rhoute_tests

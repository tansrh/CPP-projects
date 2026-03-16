// ===============================
// Arena Allocator Project Instructions
// ===============================
//
// 1. Arena Class Skeleton
//    - Create a class `Arena`.
//    - Add a constructor that takes the buffer size (e.g., 1024 bytes).
//    - Add a destructor.
//
// 2. Buffer Management
//    - Internally, allocate a raw char array (buffer) of the given size.
//    - Keep a pointer or offset to track the current allocation position (bump pointer).
//
// 3. Allocation Function
//    - Implement `void* alloc(size_t bytes)`:
//        - Returns a pointer to the next free region in the buffer.
//        - Advances the bump pointer by `bytes`.
//        - Throws or returns nullptr if out of space.
//
// 4. Reset Function
//    - Implement `void reset()`:
//        - Resets the bump pointer to the start (all memory reusable).
//
// 5. No new/delete inside Arena
//    - All memory comes from the preallocated buffer.
//
// 6. Demonstration in main()
//    - Allocate ints, structs, and arrays from the arena.
//    - Show that reset() allows reuse of the buffer.
//    - Print addresses and values to verify correct allocation.
//
// Let me know when you finish each step or want a review!
#include <iostream>
#include <stdexcept>
class Arena{
private:
    char* buffer;
    size_t bufferSize;
    size_t offset;
public:
    Arena(size_t size): bufferSize(size), offset(0) {
        buffer = new char[size];
    }
    ~Arena() {
        delete[] buffer;
    }
    void* alloc(size_t bytes) {
        if (offset + bytes > bufferSize)
            throw std::runtime_error("Arena out of memory");
        void* ptr = buffer + offset;
        offset += bytes;
        return ptr;
    }
    void reset() {
        offset = 0;
    }

};

int main(){
    Arena arena(1024); // 1 KB arena
    
    // Allocate an int
    int* myInt = static_cast<int*>(arena.alloc(sizeof(int)));
    *myInt = 42;
    std::cout << "Allocated int: " << *myInt << " at " << static_cast<void*>(myInt) << "\n";

    // Allocate a struct
    struct Point { int x, y; };
    Point* myPoint = static_cast<Point*>(arena.alloc(sizeof(Point)));
    myPoint->x = 10;
    myPoint->y = 20;
    std::cout << "Allocated Point: (" << myPoint->x << ", " << myPoint->y << ") at " << static_cast<void*>(myPoint) << "\n";

    // Allocate an array of doubles
    double* myArray = static_cast<double*>(arena.alloc(5 * sizeof(double)));
    for (int i = 0; i < 5; ++i)
        myArray[i] = i * 1.1;
    std::cout << "Allocated array of doubles at " << static_cast<void*>(myArray) << ": ";
    for (int i = 0; i < 5; ++i)
        std::cout << myArray[i] << " ";
    std::cout << "\n";

    // Reset the arena and allocate again
    arena.reset();
    int* anotherInt = static_cast<int*>(arena.alloc(sizeof(int)));
    *anotherInt = 99;
    std::cout << "After reset, allocated another int: " << *anotherInt << " at " << static_cast<void*>(anotherInt) << "\n";

    // allocating character array
    char* c = static_cast<char*>(arena.alloc(6 * sizeof(char)));
    std::strcpy(c, "Hello");
    std::cout << c << std::endl;
    std::cout<<*myArray<<std::endl;
    return 0;
}
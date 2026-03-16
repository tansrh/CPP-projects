#include <iostream>

template <typename T>
class UniquePtr
{
private:
    T *ptr;

public:
    UniquePtr(T *p = nullptr) : ptr(p) {}
    ~UniquePtr() { delete ptr; }
    UniquePtr(const UniquePtr &) = delete;
    UniquePtr &operator=(const UniquePtr &) = delete;
    UniquePtr(UniquePtr &&other) noexcept : ptr(other.ptr) { other.ptr = nullptr; }
    UniquePtr &operator=(UniquePtr &&other) noexcept
    {
        if (this != &other)
        {
            delete ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }
    T &operator*() const { return *ptr; }
    T *operator->() const { return ptr; }
    T *get() const { return ptr; }
};

template <typename T>
class SharedPtr
{
private:
    T *ptr;
    int *ref_count;

public:
    SharedPtr(T *p = nullptr) : ptr(p), ref_count(new int(1)) {}
    ~SharedPtr()
    {
        if (--(*ref_count) == 0)
        {
            delete ptr;
            delete ref_count;
        }
    }
    SharedPtr(const SharedPtr &other) : ptr(other.ptr), ref_count(other.ref_count)
    {
        ++(*ref_count);
    }
    SharedPtr &operator=(const SharedPtr &other)
    {
        if (this != &other)
        {
            if (--(*ref_count) == 0)
            {
                delete ptr;
                delete ref_count;
            }
            ptr = other.ptr;
            ref_count = other.ref_count;
            ++(*ref_count);
        }
        return *this;
    }
    SharedPtr(SharedPtr &&other) noexcept : ptr(other.ptr), ref_count(other.ref_count)
    {
        other.ptr = nullptr;
        other.ref_count = nullptr;
    }
    SharedPtr &operator=(SharedPtr &&other) noexcept
    {
        if (this != &other)
        {
            if (--(*ref_count) == 0)
            {
                delete ptr;
                delete ref_count;
            }
            ptr = other.ptr;
            ref_count = other.ref_count;
            other.ptr = nullptr;
            other.ref_count = nullptr;
        }
        return *this;
    }
    T &operator*() const { return *ptr; }
    T *operator->() const { return ptr; }
    T *get() const { return ptr; }
    bool operator bool() const { return ptr != nullptr; }
    int getRefCount() const { return *ref_count; }
};

// 3. WeakPtr Implementation
//    - Create a template class WeakPtr<T>.
//    - Store a raw pointer T*, a reference count pointer, and a weak count pointer.
//    - Can be constructed from a SharedPtr<T>.
//    - Does not affect the strong reference count.
//    - Implement lock() to get a SharedPtr<T> if the object is still alive.
//
template <typename T>
class WeakPtr
{
private:
    T *ptr;
    int *ref_count;
    int *weak_count;

public:
    WeakPtr() : ptr(nullptr), ref_count(nullptr), weak_count(nullptr) {}
    WeakPtr(const SharedPtr<T> &shared) : ptr(shared.get()), ref_count(shared.ref_count), weak_count(new int(1)) {}
    ~WeakPtr()
    {
        if (weak_count && --(*weak_count) == 0)
        {
            delete weak_count;
        }
    }
    WeakPtr(const WeakPtr &other) : ptr(other.ptr), ref_count(other.ref_count), weak_count(other.weak_count)
    {
        if (weak_count)
            ++(*weak_count);
    }
    WeakPtr &operator=(const WeakPtr &other)
    {
        if (this != &other)
        {
            if (weak_count && --(*weak_count) == 0)
            {
                delete weak_count;
            }
            ptr = other.ptr;
            ref_count = other.ref_count;
            weak_count = other.weak_count;
            if (weak_count)
                ++(*weak_count);
        }
        return *this;
    }
    WeakPtr(WeakPtr &&other) noexcept : ptr(other.ptr), ref_count(other.ref_count), weak_count(other.weak_count)
    {
        other.ptr = nullptr;
        other.ref_count = nullptr;
        other.weak_count = nullptr;
    }
    WeakPtr &operator=(WeakPtr &&other) noexcept
    {
        if (this != &other)
        {
            if (weak_count && --(*weak_count) == 0)
            {
                delete weak_count;
            }
            ptr = other.ptr;
            ref_count = other.ref_count;
            weak_count = other.weak_count;
            other.ptr = nullptr;
            other.ref_count = nullptr;
            other.weak_count = nullptr;
        }
        return *this;
    }
    SharedPtr<T> lock() const
    {
        if (ref_count && *ref_count > 0)
        {
            return SharedPtr<T>(ptr);
        }
        return SharedPtr<T>(nullptr);
    }
};

int main()
{
    {
        UniquePtr<int> up1(new int(10));
        std::cout << "UniquePtr value: " << *up1 << std::endl;

        // UniquePtr<int> up2 = up1; // Error: copy constructor is deleted
        UniquePtr<int> up3 = std::move(up1);
        std::cout << "Moved UniquePtr value: " << *up3 << std::endl;
    }

    {
        SharedPtr<int> sp1(new int(20));
        std::cout << "SharedPtr value: " << *sp1 << ", Ref count: " << sp1.getRefCount() << std::endl;

        SharedPtr<int> sp2 = sp1;
        std::cout << "SharedPtr value: " << *sp2 << ", Ref count: " << sp2.getRefCount() << std::endl;

        SharedPtr<int> sp3 = sp2;
        std::cout << "SharedPtr value: " << *sp3 << ", Ref count: " << sp3.getRefCount() << std::endl;
    }

    {
        SharedPtr<int> sp1(new int(30));
        WeakPtr<int> wp1(sp1);
        std::cout << "SharedPtr value: " << *sp1 << ", Ref count: " << sp1.getRefCount() << std::endl;

        if (auto locked = wp1.lock())
        {
            std::cout << "Locked WeakPtr value: " << *locked << ", Ref count: " << locked.getRefCount() << std::endl;
        }
        else
        {
            std::cout << "WeakPtr expired" << std::endl;
        }
    }

    return 0;
}
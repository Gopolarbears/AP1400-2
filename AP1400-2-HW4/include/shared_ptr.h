#ifndef SHARED_PTR
#define SHARED_PTR

template<typename T>
class SharedPtr {
private:
    T* _p;

    int* count;

public:
    SharedPtr(T* p);

    SharedPtr();

    ~SharedPtr();

    SharedPtr(const SharedPtr& other);

    SharedPtr& operator=(const SharedPtr& other);

    int use_count();

    T* get();

    T operator*();

    T* operator->();

    void reset();

    void reset(T* p);

    explicit operator bool() const {
        return _p != nullptr;
    }
};

template<typename T>
T* make_shared(T value);

#include "shared_ptr.hpp"

#endif //SHARED_PTR
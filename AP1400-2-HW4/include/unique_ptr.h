#ifndef UNIQUE_PTR
#define UNIQUE_PTR

template <typename T>
class UniquePtr {
private: 
    T* _p;

public: 
    UniquePtr(T* p);

    UniquePtr();

    ~UniquePtr();

    UniquePtr(const UniquePtr& uniquePtr) = delete;

    UniquePtr& operator=(const UniquePtr& uniquePtr) = delete;

    T* get();

    T& operator*();

    T* operator->();

    void reset();

    void reset(T* p);

    T* release();

    explicit operator bool() const {
        return _p != nullptr;
    }
};

template<typename T>
T* make_unique(T value);

#include "unique_ptr.hpp"

#endif //UNIQUE_PTR
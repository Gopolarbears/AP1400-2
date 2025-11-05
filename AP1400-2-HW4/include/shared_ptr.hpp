#include "shared_ptr.h"

template<typename T>
SharedPtr<T>::SharedPtr(T* p) {
    _p = p;
    count = new int(1);
}

template<typename T>
T* make_shared(T value) {
    return new T(value);
}

template<typename T>
SharedPtr<T>::SharedPtr() {
    _p = nullptr;
    count = new int(0);
}

template<typename T>
SharedPtr<T>::~SharedPtr() {
    (*count)--;
    if (*count == 0) {
        delete _p;
    }
    _p = nullptr;
}

template<typename T>
SharedPtr<T>::SharedPtr(const SharedPtr& other) {
    _p = other._p;
    count = other.count;
    (*count)++;
}

template<typename T>
SharedPtr<T>& SharedPtr<T>::operator=(const SharedPtr& other) {
    if (&other == this) {
        return *this;
    }

    _p = other._p;
    count = other.count;
    (*count)++;
    return *this;
}

template<typename T>
int SharedPtr<T>::use_count() {
    return *count;
}

template<typename T>
T* SharedPtr<T>::get() {
    return _p;
}

template<typename T>
T SharedPtr<T>::operator*() {
    return *_p;
}

template<typename T>
T* SharedPtr<T>::operator->() {
    return _p;
}

template<typename T>
void SharedPtr<T>::reset() {
    delete _p;
    _p = nullptr;
    count = new int(0);
}

template<typename T>
void SharedPtr<T>::reset(T* p) {
    reset();
    _p = p;
    count = new int(1);
}

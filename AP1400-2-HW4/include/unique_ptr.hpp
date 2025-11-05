#include "unique_ptr.h"

template<typename T>
UniquePtr<T>::UniquePtr(T* p) {
    _p = p;
}

template<typename T>
T* make_unique(T value) {
    return new T(value);
}

template<typename T>
UniquePtr<T>::UniquePtr() {
    _p = nullptr;
}

template<typename T>
UniquePtr<T>::~UniquePtr() {
    delete _p;
    _p = nullptr;
}

template<typename T>
T* UniquePtr<T>::get() {
    return _p;
}

template<typename T>
T& UniquePtr<T>::operator*() {
    return *_p;
}

template<typename T>
T* UniquePtr<T>::operator->() {
    return _p;
}

template<typename T>
void UniquePtr<T>::reset() {
    delete _p;
    _p = nullptr;
}

template<typename T>
void UniquePtr<T>::reset(T* p) {
    delete _p;
    _p = p;
}

template<typename T>
T* UniquePtr<T>::release() {
    T* temp = _p;
    _p = nullptr;
    return temp;
}
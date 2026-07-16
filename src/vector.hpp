#ifndef SJTU_VECTOR_HPP
#define SJTU_VECTOR_HPP

#include "exceptions.hpp"

#include <climits>
#include <cstddef>

namespace sjtu
{
/**
 * a data container like std::vector
 * store data in a successive memory and support random access.
 */
template<typename T>
class vector
{
private:
    T *data_;
    size_t size_;
    size_t capacity_;
    char *raw_memory_;  // Raw memory for placement new

    void reallocate(size_t new_capacity) {
        if (new_capacity < size_) new_capacity = size_;
        if (new_capacity == 0) {
            clear();
            return;
        }
        
        char *new_raw = static_cast<char*>(operator new(new_capacity * sizeof(T)));
        T *new_data = reinterpret_cast<T*>(new_raw);
        
        for (size_t i = 0; i < size_; ++i) {
            new (new_data + i) T(data_[i]);
        }
        
        // Destroy old objects
        for (size_t i = 0; i < size_; ++i) {
            data_[i].~T();
        }
        
        if (raw_memory_) {
            operator delete(raw_memory_);
        }
        
        raw_memory_ = new_raw;
        data_ = new_data;
        capacity_ = new_capacity;
    }

public:
    /**
     * TODO
     * a type for actions of the elements of a vector, and you should write
     *   a class named const_iterator with same interfaces.
     */
    /**
     * you can see RandomAccessIterator at CppReference for help.
     */
    class const_iterator;
    class iterator
    {
    public:
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = T*;
        using reference = T&;
        using iterator_category = std::random_access_iterator_tag;

    private:
        T *ptr_;
        const vector<T> *vec_;
        
    public:
        friend class const_iterator;
        
        iterator(T *p = nullptr, const vector<T> *v = nullptr) : ptr_(p), vec_(v) {}
        
        iterator operator+(const int &n) const {
            return iterator(ptr_ + n, vec_);
        }
        iterator operator-(const int &n) const {
            return iterator(ptr_ - n, vec_);
        }
        int operator-(const iterator &rhs) const {
            if (vec_ != rhs.vec_) throw invalid_iterator();
            return static_cast<int>(ptr_ - rhs.ptr_);
        }
        iterator& operator+=(const int &n) {
            ptr_ += n;
            return *this;
        }
        iterator& operator-=(const int &n) {
            ptr_ -= n;
            return *this;
        }
        iterator operator++(int) {
            iterator tmp = *this;
            ++ptr_;
            return tmp;
        }
        iterator& operator++() {
            ++ptr_;
            return *this;
        }
        iterator operator--(int) {
            iterator tmp = *this;
            --ptr_;
            return tmp;
        }
        iterator& operator--() {
            --ptr_;
            return *this;
        }
        T& operator*() const { return *ptr_; }
        bool operator==(const iterator &rhs) const { return ptr_ == rhs.ptr_; }
        bool operator==(const const_iterator &rhs) const { return ptr_ == rhs.ptr_; }
        bool operator!=(const iterator &rhs) const { return ptr_ != rhs.ptr_; }
        bool operator!=(const const_iterator &rhs) const { return ptr_ != rhs.ptr_; }
        bool operator<(const iterator &rhs) const { return ptr_ < rhs.ptr_; }
        bool operator<=(const iterator &rhs) const { return ptr_ <= rhs.ptr_; }
        bool operator>(const iterator &rhs) const { return ptr_ > rhs.ptr_; }
        bool operator>=(const iterator &rhs) const { return ptr_ >= rhs.ptr_; }
    };
    
    class const_iterator
    {
    public:
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = T*;
        using reference = T&;
        using iterator_category = std::random_access_iterator_tag;

    private:
        const T *ptr_;
        const vector<T> *vec_;
        
    public:
        const_iterator(const T *p = nullptr, const vector<T> *v = nullptr) : ptr_(p), vec_(v) {}
        const_iterator(const iterator &it) : ptr_(it.ptr_), vec_(it.vec_) {}
        
        const_iterator operator+(const int &n) const {
            return const_iterator(ptr_ + n, vec_);
        }
        const_iterator operator-(const int &n) const {
            return const_iterator(ptr_ - n, vec_);
        }
        int operator-(const const_iterator &rhs) const {
            if (vec_ != rhs.vec_) throw invalid_iterator();
            return static_cast<int>(ptr_ - rhs.ptr_);
        }
        const_iterator& operator+=(const int &n) {
            ptr_ += n;
            return *this;
        }
        const_iterator& operator-=(const int &n) {
            ptr_ -= n;
            return *this;
        }
        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ++ptr_;
            return tmp;
        }
        const_iterator& operator++() {
            ++ptr_;
            return *this;
        }
        const_iterator operator--(int) {
            const_iterator tmp = *this;
            --ptr_;
            return tmp;
        }
        const_iterator& operator--() {
            --ptr_;
            return *this;
        }
        const T& operator*() const { return *ptr_; }
        bool operator==(const const_iterator &rhs) const { return ptr_ == rhs.ptr_; }
        bool operator==(const iterator &rhs) const { return ptr_ == rhs.ptr_; }
        bool operator!=(const const_iterator &rhs) const { return ptr_ != rhs.ptr_; }
        bool operator!=(const iterator &rhs) const { return ptr_ != rhs.ptr_; }
        bool operator<(const const_iterator &rhs) const { return ptr_ < rhs.ptr_; }
        bool operator<=(const const_iterator &rhs) const { return ptr_ <= rhs.ptr_; }
        bool operator>(const const_iterator &rhs) const { return ptr_ > rhs.ptr_; }
        bool operator>=(const const_iterator &rhs) const { return ptr_ >= rhs.ptr_; }
    };

    /**
     * TODO Constructs
     * At least two: default constructor, copy constructor
     */
    vector() : data_(nullptr), size_(0), capacity_(0), raw_memory_(nullptr) {}
    vector(const vector &other) : data_(nullptr), size_(0), capacity_(0), raw_memory_(nullptr) {
        if (other.size_ > 0) {
            raw_memory_ = static_cast<char*>(operator new(other.size_ * sizeof(T)));
            data_ = reinterpret_cast<T*>(raw_memory_);
            capacity_ = other.size_;
            for (size_t i = 0; i < other.size_; ++i) {
                new (data_ + i) T(other.data_[i]);
            }
            size_ = other.size_;
        }
    }
    /**
     * TODO Destructor
     */
    ~vector() {
        clear();
    }
    /**
     * TODO Assignment operator
     */
    vector &operator=(const vector &other) {
        if (this == &other) return *this;
        
        // Destroy current objects
        for (size_t i = 0; i < size_; ++i) {
            data_[i].~T();
        }
        
        if (raw_memory_) {
            operator delete(raw_memory_);
        }
        
        raw_memory_ = nullptr;
        data_ = nullptr;
        size_ = 0;
        capacity_ = 0;
        
        if (other.size_ > 0) {
            raw_memory_ = static_cast<char*>(operator new(other.size_ * sizeof(T)));
            data_ = reinterpret_cast<T*>(raw_memory_);
            capacity_ = other.size_;
            for (size_t i = 0; i < other.size_; ++i) {
                new (data_ + i) T(other.data_[i]);
            }
            size_ = other.size_;
        }
        
        return *this;
    }
    /**
     * assigns specified element with bounds checking
     * throw index_out_of_bound if pos is not in [0, size)
     */
    T & at(const size_t &pos) {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }
    const T & at(const size_t &pos) const {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }
    /**
     * assigns specified element with bounds checking
     * throw index_out_of_bound if pos is not in [0, size)
     * !!! Pay attentions
     *   In STL this operator does not check the boundary but I want you to do.
     */
    T & operator[](const size_t &pos) {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }
    const T & operator[](const size_t &pos) const {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }
    /**
     * access the first element.
     * throw container_is_empty if size == 0
     */
    const T & front() const {
        if (size_ == 0) throw container_is_empty();
        return data_[0];
    }
    /**
     * access the last element.
     * throw container_is_empty if size == 0
     */
    const T & back() const {
        if (size_ == 0) throw container_is_empty();
        return data_[size_ - 1];
    }
    /**
     * returns an iterator to the beginning.
     */
    iterator begin() { return iterator(data_, this); }
    const_iterator begin() const { return const_iterator(data_, this); }
    const_iterator cbegin() const { return const_iterator(data_, this); }
    /**
     * returns an iterator to the end.
     */
    iterator end() { return iterator(data_ + size_, this); }
    const_iterator end() const { return const_iterator(data_ + size_, this); }
    const_iterator cend() const { return const_iterator(data_ + size_, this); }
    /**
     * checks whether the container is empty
     */
    bool empty() const { return size_ == 0; }
    /**
     * returns the number of elements
     */
    size_t size() const { return size_; }
    /**
     * clears the contents
     */
    void clear() {
        for (size_t i = 0; i < size_; ++i) {
            data_[i].~T();
        }
        if (raw_memory_) {
            operator delete(raw_memory_);
        }
        raw_memory_ = nullptr;
        data_ = nullptr;
        size_ = 0;
        capacity_ = 0;
    }
    /**
     * inserts value before pos
     * returns an iterator pointing to the inserted value.
     */
    iterator insert(iterator pos, const T &value) {
        size_t index = pos - begin();
        return insert(index, value);
    }
    /**
     * inserts value at index ind.
     * after inserting, this->at(ind) == value
     * returns an iterator pointing to the inserted value.
     * throw index_out_of_bound if ind > size (in this situation ind can be size because after inserting the size will increase 1.)
     */
    iterator insert(const size_t &ind, const T &value) {
        if (ind > size_) throw index_out_of_bound();
        
        if (size_ >= capacity_) {
            size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;
            reallocate(new_capacity);
        }
        
        // Move elements to make room
        for (size_t i = size_; i > ind; --i) {
            new (data_ + i) T(data_[i - 1]);
            data_[i - 1].~T();
        }
        
        new (data_ + ind) T(value);
        ++size_;
        
        return iterator(data_ + ind, this);
    }
    /**
     * removes the element at pos.
     * return an iterator pointing to the following element.
     * If the iterator pos refers the last element, the end() iterator is returned.
     */
    iterator erase(iterator pos) {
        size_t index = pos - begin();
        return erase(index);
    }
    /**
     * removes the element with index ind.
     * return an iterator pointing to the following element.
     * throw index_out_of_bound if ind >= size
     */
    iterator erase(const size_t &ind) {
        if (ind >= size_) throw index_out_of_bound();
        
        data_[ind].~T();
        
        // Move elements to fill the gap
        for (size_t i = ind; i < size_ - 1; ++i) {
            new (data_ + i) T(data_[i + 1]);
            data_[i + 1].~T();
        }
        
        --size_;
        return iterator(data_ + ind, this);
    }
    /**
     * adds an element to the end.
     */
    void push_back(const T &value) {
        if (size_ >= capacity_) {
            size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;
            reallocate(new_capacity);
        }
        new (data_ + size_) T(value);
        ++size_;
    }
    /**
     * remove the last element from the end.
     * throw container_is_empty if size() == 0
     */
    void pop_back() {
        if (size_ == 0) throw container_is_empty();
        --size_;
        data_[size_].~T();
    }
};


}

#endif

#ifndef SJTU_VECTOR_HPP
#define SJTU_VECTOR_HPP

#include "exceptions.hpp"

#include <climits>
#include <cstddef>
#include <new>

namespace sjtu
{
/**
 * a data container like std::vector
 * store data in a successive memory and support random access.
 */
template<typename T>
class vector
{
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
	// The following code is written for the C++ type_traits library.
	// Type traits is a C++ feature for describing certain properties of a type.
	// For instance, for an iterator, iterator::value_type is the type that the
	// iterator points to.
	// STL algorithms and containers may use these type_traits (e.g. the following
	// typedef) to work properly. In particular, without the following code,
	// @code{std::sort(iter, iter1);} would not compile.
	// See these websites for more information:
	// https://en.cppreference.com/w/cpp/header/type_traits
	// About value_type: https://blog.csdn.net/u014299153/article/details/72419713
	// About iterator_category: https://en.cppreference.com/w/cpp/iterator
	public:
		using difference_type = std::ptrdiff_t;
		using value_type = T;
		using pointer = T*;
		using reference = T&;
		using iterator_category = std::output_iterator_tag;

    private:
        T *ptr = nullptr;
        const vector<T> *owner = nullptr;
    public:
        iterator() = default;
        iterator(T *p, const vector<T> *o) : ptr(p), owner(o) {}
        friend class vector;
		/**
		 * return a new iterator which pointer n-next elements
		 * as well as operator-
		 */
        iterator operator+(const int &n) const
        {
            iterator it = *this;
            it.ptr += n;
            return it;
        }
        iterator operator-(const int &n) const
        {
            iterator it = *this;
            it.ptr -= n;
            return it;
        }
		// return the distance between two iterators,
		// if these two iterators point to different vectors, throw invaild_iterator.
        int operator-(const iterator &rhs) const
        {
            if (owner != rhs.owner) throw invalid_iterator();
            return static_cast<int>(ptr - rhs.ptr);
        }
        iterator& operator+=(const int &n)
        {
            ptr += n;
            return *this;
        }
        iterator& operator-=(const int &n)
        {
            ptr -= n;
            return *this;
        }
		/**
		 * TODO iter++
		 */
        iterator operator++(int) { iterator tmp = *this; ++(*this); return tmp; }
		/**
		 * TODO ++iter
		 */
        iterator& operator++() { ++ptr; return *this; }
		/**
		 * TODO iter--
		 */
        iterator operator--(int) { iterator tmp = *this; --(*this); return tmp; }
		/**
		 * TODO --iter
		 */
        iterator& operator--() { --ptr; return *this; }
		/**
		 * TODO *it
		 */
        T& operator*() const{ return *ptr; }
		/**
		 * a operator to check whether two iterators are same (pointing to the same memory address).
		 */
        bool operator==(const iterator &rhs) const { return ptr == rhs.ptr && owner == rhs.owner; }
        bool operator==(const const_iterator &rhs) const { return ptr == rhs.ptr && owner == rhs.owner; }
		/**
		 * some other operator for iterator.
		 */
        bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
    };
	/**
	 * TODO
	 * has same function as iterator, just for a const object.
	 */
    class const_iterator
    {
    public:
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = T*;
        using reference = T&;
        using iterator_category = std::output_iterator_tag;

    private:
        const T *ptr = nullptr;
        const vector<T> *owner = nullptr;
    public:
        const_iterator() = default;
        const_iterator(const T *p, const vector<T> *o): ptr(p), owner(o) {}
        const_iterator operator+(const int &n) const { return const_iterator(ptr + n, owner); }
        const_iterator operator-(const int &n) const { return const_iterator(ptr - n, owner); }
        int operator-(const const_iterator &rhs) const { if (owner != rhs.owner) throw invalid_iterator(); return static_cast<int>(ptr - rhs.ptr); }
        const_iterator& operator+=(const int &n) { ptr += n; return *this; }
        const_iterator& operator-=(const int &n) { ptr -= n; return *this; }
        const_iterator operator++(int) { const_iterator tmp = *this; ++(*this); return tmp; }
        const_iterator& operator++() { ++ptr; return *this; }
        const_iterator operator--(int) { const_iterator tmp = *this; --(*this); return tmp; }
        const_iterator& operator--() { --ptr; return *this; }
        const T& operator*() const { return *ptr; }
        bool operator==(const const_iterator &rhs) const { return ptr == rhs.ptr && owner == rhs.owner; }
        bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
        friend class iterator;
        friend class vector;

    };
	/**
	 * TODO Constructs
	 * At least two: default constructor, copy constructor
	 */
    vector() : _data(nullptr), _size(0), _cap(0) {}
    vector(const vector &other) : _data(nullptr), _size(0), _cap(0) {
        if (other._size) {
            reserve_exact(other._size);
            for (size_t i = 0; i < other._size; ++i) new (_data + i) T(other._data[i]);
            _size = other._size;
        }
    }
	/**
	 * TODO Destructor
	 */
    ~vector() { clear(); operator delete[](static_cast<void*>(_data)); }
	/**
	 * TODO Assignment operator
	 */
    vector &operator=(const vector &other) {
        if (this == &other) return *this;
        clear();
        if (_cap < other._size) {
            operator delete[](static_cast<void*>(_data));
            _data = nullptr; _cap = 0;
            reserve_exact(other._size);
        }
        for (size_t i = 0; i < other._size; ++i) new (_data + i) T(other._data[i]);
        _size = other._size;
        return *this;
    }
	/**
	 * assigns specified element with bounds checking
	 * throw index_out_of_bound if pos is not in [0, size)
	 */
    T & at(const size_t &pos) { if (pos >= _size) throw index_out_of_bound(); return _data[pos]; }
    const T & at(const size_t &pos) const { if (pos >= _size) throw index_out_of_bound(); return _data[pos]; }
	/**
	 * assigns specified element with bounds checking
	 * throw index_out_of_bound if pos is not in [0, size)
	 * !!! Pay attentions
	 *   In STL this operator does not check the boundary but I want you to do.
	 */
    T & operator[](const size_t &pos) { if (pos >= _size) throw index_out_of_bound(); return _data[pos]; }
    const T & operator[](const size_t &pos) const { if (pos >= _size) throw index_out_of_bound(); return _data[pos]; }
	/**
	 * access the first element.
	 * throw container_is_empty if size == 0
	 */
    const T & front() const { if (_size == 0) throw container_is_empty(); return _data[0]; }
	/**
	 * access the last element.
	 * throw container_is_empty if size == 0
	 */
    const T & back() const { if (_size == 0) throw container_is_empty(); return _data[_size - 1]; }
	/**
	 * returns an iterator to the beginning.
	 */
    iterator begin() { return iterator{_data, this}; }
    const_iterator begin() const { return const_iterator{_data, this}; }
    const_iterator cbegin() const { return const_iterator{_data, this}; }
	/**
	 * returns an iterator to the end.
	 */
    iterator end() { return iterator{_data + _size, this}; }
    const_iterator end() const { return const_iterator{_data + _size, this}; }
    const_iterator cend() const { return const_iterator{_data + _size, this}; }
	/**
	 * checks whether the container is empty
	 */
    bool empty() const { return _size == 0; }
	/**
	 * returns the number of elements
	 */
    size_t size() const { return _size; }
	/**
	 * clears the contents
	 */
    void clear() { for (size_t i = 0; i < _size; ++i) _data[i].~T(); _size = 0; }
	/**
	 * inserts value before pos
	 * returns an iterator pointing to the inserted value.
	 */
    iterator insert(iterator pos, const T &value) {
        if (pos.owner != this) throw invalid_iterator();
        size_t idx = static_cast<size_t>(pos.ptr - _data);
        if (idx > _size) throw index_out_of_bound();
        ensure_capacity(_size + 1);
        // move elements to make space
        for (size_t i = _size; i > idx; --i) {
            new (_data + i) T(_data[i - 1]);
            _data[i - 1].~T();
        }
        new (_data + idx) T(value);
        ++_size;
        return iterator{_data + idx, this};
    }
	/**
	 * inserts value at index ind.
	 * after inserting, this->at(ind) == value
	 * returns an iterator pointing to the inserted value.
	 * throw index_out_of_bound if ind > size (in this situation ind can be size because after inserting the size will increase 1.)
	 */
    iterator insert(const size_t &ind, const T &value) {
        if (ind > _size) throw index_out_of_bound();
        return insert(iterator{_data + ind, this}, value);
    }
	/**
	 * removes the element at pos.
	 * return an iterator pointing to the following element.
	 * If the iterator pos refers the last element, the end() iterator is returned.
	 */
    iterator erase(iterator pos) {
        if (pos.owner != this) throw invalid_iterator();
        size_t idx = static_cast<size_t>(pos.ptr - _data);
        if (idx >= _size) throw index_out_of_bound();
        _data[idx].~T();
        for (size_t i = idx; i + 1 < _size; ++i) {
            new (_data + i) T(_data[i + 1]);
            _data[i + 1].~T();
        }
        --_size;
        return iterator{_data + idx, this};
    }
	/**
	 * removes the element with index ind.
	 * return an iterator pointing to the following element.
	 * throw index_out_of_bound if ind >= size
	 */
    iterator erase(const size_t &ind) {
        if (ind >= _size) throw index_out_of_bound();
        return erase(iterator{_data + ind, this});
    }
	/**
	 * adds an element to the end.
	 */
    void push_back(const T &value) {
        ensure_capacity(_size + 1);
        new (_data + _size) T(value);
        ++_size;
    }
	/**
	 * remove the last element from the end.
	 * throw container_is_empty if size() == 0
	 */
    void pop_back() { if (_size == 0) throw container_is_empty(); _data[_size - 1].~T(); --_size; }
private:
    T *_data;
    size_t _size;
    size_t _cap;
    void reserve_exact(size_t n) {
        _data = static_cast<T*>(operator new[](n * sizeof(T)));
        _cap = n;
    }
    void ensure_capacity(size_t needed) {
        if (needed <= _cap) return;
        size_t newcap = _cap ? _cap * 2 : 1;
        if (newcap < needed) newcap = needed;
        T *newdata = static_cast<T*>(operator new[](newcap * sizeof(T)));
        for (size_t i = 0; i < _size; ++i) {
            new (newdata + i) T(_data[i]);
            _data[i].~T();
        }
        operator delete[](static_cast<void*>(_data));
        _data = newdata; _cap = newcap;
    }
};


}

#endif

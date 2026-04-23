#ifndef SJTU_VECTOR_HPP
#define SJTU_VECTOR_HPP

#include "exceptions.hpp"

namespace sjtu
{

template<typename T>
class vector
{
private:
	T *data_ = nullptr;
	std::size_t size_ = 0;
	std::size_t cap_ = 0;

	static void destroy_at(T *p) { if (p) { p->~T(); } }
	void reserve(std::size_t new_cap) {
		if (new_cap <= cap_) return;
		std::size_t nc = cap_ ? cap_ : 1;
		while (nc < new_cap) nc <<= 1;
		T *nd = static_cast<T*>(::operator new(nc * sizeof(T)));
		for (std::size_t i = 0; i < size_; ++i) {
			new (nd + i) T(*(data_ + i));
		}
		for (std::size_t i = 0; i < size_; ++i) destroy_at(data_ + i);
		if (data_) ::operator delete(data_);
		data_ = nd; cap_ = nc;
	}

public:
	class const_iterator;
	class iterator
	{
	public:
		using difference_type = std::ptrdiff_t;
		using value_type = T;
		using pointer = T*;
		using reference = T&;
		struct iterator_category { };
	private:
		vector<T> *owner = nullptr;
		std::size_t idx = 0;
		iterator(vector<T> *o, std::size_t i) : owner(o), idx(i) {}
		friend class vector<T>;
		friend class const_iterator;
	public:
		iterator() {}
		iterator operator+(const int &n) const { return iterator(owner, idx + static_cast<std::size_t>(n)); }
		iterator operator-(const int &n) const { return iterator(owner, idx - static_cast<std::size_t>(n)); }
		int operator-(const iterator &rhs) const {
			if (owner != rhs.owner) throw invalid_iterator();
			return static_cast<int>(idx) - static_cast<int>(rhs.idx);
		}
		iterator& operator+=(const int &n) { idx += static_cast<std::size_t>(n); return *this; }
		iterator& operator-=(const int &n) { idx -= static_cast<std::size_t>(n); return *this; }
		iterator operator++(int) { iterator tmp(*this); ++idx; return tmp; }
		iterator& operator++() { ++idx; return *this; }
		iterator operator--(int) { iterator tmp(*this); --idx; return tmp; }
		iterator& operator--() { --idx; return *this; }
		T& operator*() const { return owner->data_[idx]; }
		bool operator==(const iterator &rhs) const { return owner == rhs.owner && idx == rhs.idx; }
		bool operator==(const const_iterator &rhs) const;
		bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
		bool operator!=(const const_iterator &rhs) const;
	};

	class const_iterator
	{
	public:
		using difference_type = std::ptrdiff_t;
		using value_type = T;
		using pointer = const T*;
		using reference = const T&;
		struct iterator_category { };
	private:
		const vector<T> *owner = nullptr;
		std::size_t idx = 0;
		const_iterator(const vector<T> *o, std::size_t i) : owner(o), idx(i) {}
		friend class vector<T>;
		friend class iterator;
	public:
		const_iterator() {}
		const T& operator*() const { return owner->data_[idx]; }
		const_iterator operator+(const int &n) const { return const_iterator(owner, idx + static_cast<std::size_t>(n)); }
		const_iterator operator-(const int &n) const { return const_iterator(owner, idx - static_cast<std::size_t>(n)); }
		int operator-(const const_iterator &rhs) const {
			if (owner != rhs.owner) throw invalid_iterator();
			return static_cast<int>(idx) - static_cast<int>(rhs.idx);
		}
		const_iterator& operator+=(const int &n) { idx += static_cast<std::size_t>(n); return *this; }
		const_iterator& operator-=(const int &n) { idx -= static_cast<std::size_t>(n); return *this; }
		const_iterator operator++(int) { const_iterator tmp(*this); ++idx; return tmp; }
		const_iterator& operator++() { ++idx; return *this; }
		const_iterator operator--(int) { const_iterator tmp(*this); --idx; return tmp; }
		const_iterator& operator--() { --idx; return *this; }
		bool operator==(const const_iterator &rhs) const { return owner == rhs.owner && idx == rhs.idx; }
		bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
		bool operator==(const iterator &rhs) const { return owner == rhs.owner && idx == rhs.idx; }
		bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
	};


	vector() {}
	vector(const vector &other) : data_(nullptr), size_(other.size_), cap_(other.size_) {
		if (cap_) data_ = static_cast<T*>(::operator new(cap_ * sizeof(T)));
		for (std::size_t i = 0; i < size_; ++i) new (data_ + i) T(*(other.data_ + i));
	}
	~vector() { clear(); if (data_) ::operator delete(data_); }
	vector &operator=(const vector &other) {
		if (this == &other) return *this;
		clear();
		if (other.size_ > cap_) {
			if (data_) ::operator delete(data_);
			cap_ = other.size_;
			data_ = static_cast<T*>(::operator new(cap_ * sizeof(T)));
		}
		size_ = other.size_;
		for (std::size_t i = 0; i < size_; ++i) new (data_ + i) T(*(other.data_ + i));
		return *this;
	}

	T & at(const size_t &pos) { if (pos >= size_) throw index_out_of_bound(); return data_[pos]; }
	const T & at(const size_t &pos) const { if (pos >= size_) throw index_out_of_bound(); return data_[pos]; }
	T & operator[](const size_t &pos) { if (pos >= size_) throw index_out_of_bound(); return data_[pos]; }
	const T & operator[](const size_t &pos) const { if (pos >= size_) throw index_out_of_bound(); return data_[pos]; }
	const T & front() const { if (size_ == 0) throw container_is_empty(); return data_[0]; }
	const T & back() const { if (size_ == 0) throw container_is_empty(); return data_[size_ - 1]; }

	iterator begin() { return iterator(this, 0); }
	const_iterator begin() const { return const_iterator(this, 0); }
	const_iterator cbegin() const { return const_iterator(this, 0); }
	iterator end() { return iterator(this, size_); }
	const_iterator end() const { return const_iterator(this, size_); }
	const_iterator cend() const { return const_iterator(this, size_); }

	bool empty() const { return size_ == 0; }
	size_t size() const { return size_; }
	void clear() {
		for (std::size_t i = 0; i < size_; ++i) destroy_at(data_ + i);
		size_ = 0;
	}

	iterator insert(iterator pos, const T &value) {
		if (pos.owner != this) throw invalid_iterator();
		return insert(pos.idx, value);
	}
	iterator insert(const size_t &ind, const T &value) {
		if (ind > size_) throw index_out_of_bound();
		reserve(size_ + 1);
		for (std::size_t i = size_; i > ind; --i) {
			new (data_ + i) T(*(data_ + i - 1));
			destroy_at(data_ + i - 1);
		}
		new (data_ + ind) T(value);
		++size_;
		return iterator(this, ind);
	}
	iterator erase(iterator pos) {
		if (pos.owner != this) throw invalid_iterator();
		return erase(pos.idx);
	}
	iterator erase(const size_t &ind) {
		if (ind >= size_) throw index_out_of_bound();
		destroy_at(data_ + ind);
		for (std::size_t i = ind; i + 1 < size_; ++i) {
			new (data_ + i) T(*(data_ + i + 1));
			destroy_at(data_ + i + 1);
		}
		--size_;
		return iterator(this, ind < size_ ? ind : size_);
	}
	void push_back(const T &value) {
		reserve(size_ + 1);
		new (data_ + size_) T(value);
		++size_;
	}
	void pop_back() {
		if (size_ == 0) throw container_is_empty();
		--size_;
		destroy_at(data_ + size_);
	}
};

}

#endif

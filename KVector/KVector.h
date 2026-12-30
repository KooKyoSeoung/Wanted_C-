#pragma once
#include <new>

template<typename T>
class KVector
{
public:
	KVector()
		: _data(nullptr), _size(0), _capacity(0)
	{
	}

	KVector(int size)
		: _data(static_cast<T*>(::operator new(sizeof(T) * size))), _size(size), _capacity(size)
	{
		for (int i = 0; i < _size; ++i)
		{
			::new (_data + i) T();
		}
	}

	KVector(int size, T defaultValue)
		: _data(static_cast<T*>(::operator new(sizeof(T) * size))), _size(size), _capacity(size)
	{
		for (int i = 0; i < _size; ++i)
		{
			::new (_data + i) T(defaultValue);
		}
	}

	~KVector()
	{
		for (int i = 0; i < _size; ++i)
		{
			_data[i].~T();
		}

		::operator delete(_data);
		_data = nullptr;
	}

	T& front() { return *_data; }
	T& back() { return *(_data + _size - 1); }
	/*at(int i);
	set(int i, T value);
	insert(int i, T value);
	erase(int i);*/

	int size() { return _size; }
	int capacity() { return _capacity; }
	bool empty() { return _size == 0; }

	void push_back(T value)
	{
		if (_size == _capacity)
		{
			int _newCapacity = (_capacity == 0) ? 1 : _capacity * 2;
			T* _newData = static_cast<T*>(::operator new(sizeof(T) * _newCapacity));
			for (int i = 0; i < _size; ++i)
			{
				*(_newData + i) = *(_data + i);
			}
			delete[] _data;

			_data = _newData;
			_capacity = _newCapacity;
		}

		*(_data + _size) = value;
		++_size;
	}

	void pop_back()
	{
		if (_size > 0)
		{
			--_size;
		}
	}

private:
	T* _data = nullptr;
	int _size = 0;
	int _capacity = 0;
};
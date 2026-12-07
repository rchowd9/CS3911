// vect.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

namespace OW
{
	template<typename T>
	class Vector
	{
	private:
		T* arr;
		int capacity;
		int sizet;

	public:
		Vector() : arr(nullptr), capacity(0), sizet(0) {}
		~Vector()
		{
			delete[] arr;
			arr = nullptr;
			sizet = 0;
			capacity = 0;
		}

		Vector(const Vector<T>& other) : arr(nullptr), capacity(0), sizet(0)
		{
			sizet = other.sizet;
			capacity = other.capacity;
			if (capacity > 0)
			{
				arr = new T[capacity];
				for (int i = 0; i < sizet; i++)
				{
					arr[i] = other.arr[i];
				}
			}
			std::cout << "Copy constructing " << arr << "\n";
		}

		Vector(Vector<T>&& other) noexcept
		{
			sizet = other.sizet;
			capacity = other.capacity;
			arr = std::move(other.arr);
			std::cout << "Move constructing " << arr << "\n";
		}

		int getCapacity() const
		{
			return capacity;
		}

		void push_back(const T& value)
		{
			if (sizet == capacity)
			{
				int newCapacity;
				if (capacity == 0)
				{
					newCapacity = 2;
				}
				else
				{
					newCapacity = capacity * 2;
				}
				reserve(newCapacity);
			}
			arr[sizet++] = value;
		}

		T& operator[](int index)
		{
			return arr[index];
		}

		int size() const
		{
			return sizet;
		}

		class Iterator
		{
		private:
			T* ptr;

		public:
			 Iterator(T* p) : ptr(p) {}

			T& operator*()
			{
				return *ptr;
			}

			Iterator& operator++()
			{
				ptr++;
				return *this;
			}

			bool operator ==(const Iterator& other)const
			{
				return ptr == other.ptr;
			}

			bool operator!=(const Iterator& other) const
			{
				return ptr != other.ptr;
			}

			Iterator& operator = (const Iterator& other)
			{
				ptr = other.ptr;
				return *this;
			}
		};

		Iterator begin()
		{
			return Iterator(arr);
		}

		Iterator end()
		{
			return Iterator(arr + sizet);
		}

		void reserve(int newCapacity)
		{
			if (newCapacity <= capacity)
			{
				return;
			}
			T* newArr = new T[newCapacity];
			if (arr != nullptr)
			{
				std::copy(arr, arr + sizet, newArr);
				delete[] arr;
			}
			arr = newArr;
			capacity = newCapacity;
		}
	};
}


int main()
{
	OW::Vector<int> vect;
	for (int i = 1; i < 10; i++)
	{
		vect.push_back(i * 20);
		std::cout << "Pushed back: " << i * 20 << ", size: " << vect.size() << std::endl;
	}

	std::cout << "Size: " << vect.size() << std::endl;
	std::cout << "The element at index 1 is: " << vect[1] << std::endl;
	for (OW::Vector<int>::Iterator it = vect.begin(); it != vect.end(); ++it)
	{
		std::cout << *it << std::endl;
	}

	OW::Vector<int>::Iterator i2 = vect.begin();
	OW::Vector<int>::Iterator i3 = vect.end();
	OW::Vector<int>::Iterator i4 = vect.end();
	++i2;
	std::cout << *i2 << std::endl;

	if (i2 != i3)
	{
		std::cout << "i2 != i3" << std::endl;
	}
	else
	{
		std::cout << "i2 == i3" << std::endl;
	}
	if (i3 == i4)
	{
		std::cout << "i3 == i4" << std::endl;
	}
	else
	{
		std::cout << "i3 != i4" << std::endl;
	}

	std::cout << "the capacity is: " << vect.getCapacity() << std::endl;
	vect.reserve(20);
	std::cout << "Size after reserve: " << vect.size() << std::endl;

	std::cout << "The capacity after reserve is: " << vect.getCapacity() << std::endl;

	OW::Vector<int> vectCopy = vect;
	std::cout << vect[0] << std::endl;
	std::cout << vectCopy[0] << std::endl;
	for (int i = 0; i < vectCopy.size(); i++)
	{
		std::cout << vectCopy[i] << std::endl;
	}
	vectCopy[0] = 45;
	std::cout << vectCopy[0] << std::endl;
	for (i2 = vectCopy.begin(); i2 != vectCopy.end(); ++i2) 
	{
		std::cout << *i2 << " ";
	}



}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file

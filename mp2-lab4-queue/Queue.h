#pragma once
template <typename T>
class Queue
{
	int MaxSize, size, head, tail;
	T* arr=nullptr;

public:
	Queue(int _MaxSize=10)
	{
		MaxSize = _MaxSize;
		arr = new T[MaxSize];
		head = 0;
		tail = -1;
		size = 0;
	}

	~Queue()
	{
		if (arr != nullptr) {
			delete[] arr;
		}
		size = 0;
		head = 0;
		tail = -1;
	}

	Queue(const Queue& q) {
		size = q.zize;
		MaxSize = q.MaxSize;
		head = 0;
		tail = q.size - 1;
		arr = new T[MaxSize];
		for (int i = 0; i < q.size; i++) {
			arr[i] = q.arr[(q.head + i) % q.MaxSize];
		}
	}
	Queue& operator=(const Queue& q) {
		if (this != &q) {
			T* tmp = new T[q.MaxSize];
			for (int i = 0; i < q.size; i++) {
				tmp[i] = q.arr[(q.head + i) % q.MaxSize];
			}
			delete[] arr;
			arr = tmp;
			size = q.size;
			MaxSize = q.MaxSize;
			head = 0;
			tail = q.size - 1;
		}
		return *this;
	}
	T front() const {
		if (size == 0) { throw "error"; }
		return arr[head];
	}
	T back() const {
		if (size == 0) { throw "error"; }
		return arr[tail];
	}

	bool IsEmpty() const noexcept { return !size; }
	bool IsFull() const noexcept { return size == max_size; }

	void push(const T& el)
	{
		if (IsFull())throw "error";
		if (tail == MaxSize - 1) tail = -1;
		tail++;
		arr[tail] = el;
		size++;
	}

	T pop() {
		if (IsEmpty())throw"..";
		T res = arr[head];
		if (head == MaxSize - 1) { head = 1; }
		head++ ;
		size--;
		return res;
	}

};

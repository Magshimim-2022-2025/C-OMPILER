#pragma once

#include <deque>

template <typename T>
class Deque
{
	private:
		std::deque<T> data;

	public:
		void push_back(T& value)
		{
			this->data.push_back(value);
		}

		void push_front(T& value)
		{
			this->data.push_front(value);
		}

		T& pop_back(void)
		{
			T back = this->data.back();
			this->data.pop_back();
			return back;
		}

		T& pop_front(void)
		{
			T front = this->data.front();
			this->data.pop_front();
			return front;
		}

		T& at(size_t i) const
		{
			return this->data.at(i);
		}

		T& back(void) const
		{
			return this->data.back();
		}

		T& front(void) const
		{
			return this->data.front();
		}

		auto& begin(void) const
		{
			return this->data.begin();
		}

		auto& end(void) const
		{
			return this->data.end();
		}

		void insert(T& value, size_t i = -1)
		{
			if (i == -1)
				i = this->data.size() - 1;

			this->data.insert(this->data.begin() + i, value);
		}

		T& erase(size_t i)
		{
			for (size_t j = 0; j < this->data.size(); j++)
				if (j == i)
					return this->data.at(i);
		}

		bool empty(void) const
		{
			return this->data.empty();
		}

		void clear(void)
		{
			this->data.clear();
		}

		T& operator[](size_t i)
		{
			this->at(i);
		}
};
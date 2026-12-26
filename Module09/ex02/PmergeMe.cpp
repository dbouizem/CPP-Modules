#include "PmergeMe.hpp"
#include <climits>
#include <stdexcept>
#include <algorithm>

PmergeMe::PmergeMe() : _vector(), _deque()
{}

PmergeMe::PmergeMe(const PmergeMe &other)
	: _vector(other._vector), _deque(other._deque)
{}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		_vector = other._vector;
		_deque = other._deque;
	}
	return *this;
}

PmergeMe::~PmergeMe()
{}

const std::vector<int> &PmergeMe::getVector() const
{
	return _vector;
}

const std::deque<int> &PmergeMe::getDeque() const
{
	return _deque;
}

int PmergeMe::parseNumber(const char *text)
{
	if (!text || !*text)
		throw std::runtime_error("Error");

	int number = 0;

	for (std::size_t i = 0; text[i]; ++i)
	{
		if (text[i] < '0' || text[i] > '9')
			throw std::runtime_error("Error");

		int digit = text[i] - '0';

		if (number > (INT_MAX - digit) / 10)
			throw std::runtime_error("Error");

		number = number * 10 + digit;
	}

	if (number == 0)
		throw std::runtime_error("Error");

	return number;
}

PmergeMe::VectorIndices PmergeMe::vectorOrder(std::size_t count)
{
	VectorIndices order;
	std::size_t previous = 1;
	std::size_t current = 3;

	while (previous < count)
	{
		std::size_t last = std::min(current, count);

		for (std::size_t i = last; i > previous; --i)
			order.push_back(i);

		std::size_t next = current + 2 * previous;
		previous = current;
		current = next;
	}
	return order;
}

PmergeMe::DequeIndices PmergeMe::dequeOrder(std::size_t count)
{
	DequeIndices order;
	std::size_t previous = 1;
	std::size_t current = 3;

	while (previous < count)
	{
		std::size_t last = std::min(current, count);

		for (std::size_t i = last; i > previous; --i)
			order.push_back(i);

		std::size_t next = current + 2 * previous;
		previous = current;
		current = next;
	}
	return order;
}

std::size_t PmergeMe::findVectorPosition(
	const VectorIndices &chain, int target,
	std::size_t right) const
{
	std::size_t left = 0;

	while (left < right)
	{
		std::size_t mid = left + (right - left) / 2;

		if (_vector[chain[mid]] < target)
			left = mid + 1;
		else
			right = mid;
	}
	return left;
}

std::size_t PmergeMe::findDequePosition(
	const DequeIndices &chain, int target,
	std::size_t right) const
{
	std::size_t left = 0;

	while (left < right)
	{
		std::size_t mid = left + (right - left) / 2;

		if (_deque[chain[mid]] < target)
			left = mid + 1;
		else
			right = mid;
	}
	return left;
}

void PmergeMe::fordJohnsonVector(VectorIndices &ids) const
{
	if (ids.size() < 2)
		return;

	VectorIndices partner(_vector.size());
	VectorIndices winners;

	for (std::size_t i = 0; i + 1 < ids.size(); i += 2)
	{
		std::size_t small = ids[i];
		std::size_t big = ids[i + 1];

		if (_vector[small] > _vector[big])
			std::swap(small, big);

		partner[big] = small;
		winners.push_back(big);
	}

	// Step 6.2: Sort the winners recursively
	fordJohnsonVector(winners);

	// Step 6.3: Build the main chain and pending elements
	VectorIndices chain;
	VectorIndices pending;
	VectorIndices partnerPos;

	chain.push_back(partner[winners[0]]);

	for (std::size_t i = 0; i < winners.size(); ++i)
	{
		pending.push_back(partner[winners[i]]);
		partnerPos.push_back(chain.size());
		chain.push_back(winners[i]);
	}

	if (ids.size() % 2 != 0)
		pending.push_back(ids.back());

	// Step 6.4: Insert pending elements in Jacobsthal order
	VectorIndices order = vectorOrder(pending.size());

	for (std::size_t i = 0; i < order.size(); ++i)
	{
		std::size_t index = order[i] - 1;
		std::size_t id = pending[index];

		std::size_t right = chain.size();
		if (index < partnerPos.size())
			right = partnerPos[index];

		std::size_t pos = findVectorPosition(chain, _vector[id], right);
		chain.insert(chain.begin() + pos, id);

		for (std::size_t j = 0; j < partnerPos.size(); ++j)
		{
			if (partnerPos[j] >= pos)
				++partnerPos[j];
		}
	}
	ids.swap(chain);
}

void PmergeMe::sortVector(int argc, char **argv)
{
	if (argc < 2)
		throw std::runtime_error("Error");

	_vector.clear();
	VectorIndices ids;

	for (int i = 1; i < argc; ++i)
	{
		_vector.push_back(parseNumber(argv[i]));
		ids.push_back(i - 1);
	}

	fordJohnsonVector(ids);

	std::vector<int> sorted;
	sorted.reserve(ids.size());

	for (std::size_t i = 0; i < ids.size(); ++i)
		sorted.push_back(_vector[ids[i]]);

	_vector.swap(sorted);
}

void PmergeMe::fordJohnsonDeque(DequeIndices &ids) const
{
	if (ids.size() < 2)
		return;

	DequeIndices partner(_deque.size());
	DequeIndices winners;

	for (std::size_t i = 0; i + 1 < ids.size(); i += 2)
	{
		std::size_t small = ids[i];
		std::size_t big = ids[i + 1];

		if (_deque[small] > _deque[big])
			std::swap(small, big);

		partner[big] = small;
		winners.push_back(big);
	}

	// Step 7.2: Sort the winners recursively
	fordJohnsonDeque(winners);

	// Step 7.3: Build the main chain and pending elements
	DequeIndices chain;
	DequeIndices pending;
	DequeIndices partnerPos;

	chain.push_back(partner[winners[0]]);

	for (std::size_t i = 0; i < winners.size(); ++i)
	{
		pending.push_back(partner[winners[i]]);
		partnerPos.push_back(chain.size());
		chain.push_back(winners[i]);
	}

	if (ids.size() % 2 != 0)
		pending.push_back(ids.back());

	// Step 7.4: Insert pending elements in Jacobsthal order
	DequeIndices order = dequeOrder(pending.size());

	for (std::size_t i = 0; i < order.size(); ++i)
	{
		std::size_t index = order[i] - 1;
		std::size_t id = pending[index];

		std::size_t right = chain.size();
		if (index < partnerPos.size())
			right = partnerPos[index];

		std::size_t pos = findDequePosition(chain, _deque[id], right);
		chain.insert(chain.begin() + pos, id);

		for (std::size_t j = 0; j < partnerPos.size(); ++j)
		{
			if (partnerPos[j] >= pos)
				++partnerPos[j];
		}
	}
	ids.swap(chain);
}

void PmergeMe::sortDeque(int argc, char **argv)
{
	if (argc < 2)
		throw std::runtime_error("Error");

	_deque.clear();
	DequeIndices ids;

	for (int i = 1; i < argc; ++i)
	{
		_deque.push_back(parseNumber(argv[i]));
		ids.push_back(i - 1);
	}

	fordJohnsonDeque(ids);

	std::deque<int> sorted;

	for (std::size_t i = 0; i < ids.size(); ++i)
		sorted.push_back(_deque[ids[i]]);

	_deque.swap(sorted);
}

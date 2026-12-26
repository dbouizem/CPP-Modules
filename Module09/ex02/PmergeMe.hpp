#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <cstddef>

class PmergeMe
{
private:
	typedef std::vector<std::size_t> VectorIndices;
	typedef std::deque<std::size_t> DequeIndices;

	std::vector<int> _vector;
	std::deque<int>  _deque;

	static int parseNumber(const char *text);

	static VectorIndices vectorOrder(std::size_t count);
	static DequeIndices dequeOrder(std::size_t count);

	std::size_t findVectorPosition(const VectorIndices &chain,
					int target, std::size_t right) const;

	std::size_t findDequePosition(const DequeIndices &chain,
					int target, std::size_t right) const;

	void fordJohnsonVector(VectorIndices &ids) const;
	void fordJohnsonDeque(DequeIndices &ids) const;

public:
	PmergeMe();
	PmergeMe(const PmergeMe &other);
	PmergeMe &operator=(const PmergeMe &other);
	~PmergeMe();

	void sortVector(int argc, char **argv);
	void sortDeque(int argc, char **argv);

	const std::vector<int> &getVector() const;
	const std::deque<int> &getDeque() const;
};

#endif

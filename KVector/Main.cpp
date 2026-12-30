#include "KVector.h"
#include "vector"

int main()
{
	KVector<int> vector(10);

	std::vector<int> stdVector(10);

	stdVector.back() = 100;

	return 0;
}
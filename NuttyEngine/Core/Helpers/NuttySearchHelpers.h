
#include <vector>
namespace NuttyHelper 
{
	//https://www.geeksforgeeks.org/dsa/binary-search/
	//performs binary search on provided container, tries to find provided value, returns ptr to that object
	template<typename itemType>
	inline const itemType& NuttyBinarySearch(std::vector<itemType>* container , int _val)
	{
		int lower = 0.f;
		int upper = container->size();
		
		//lower bound will shift up the container or upper bound will shift down the container to converge on the midpoint, each time the boundary shifts the midpoints value will change.
		//the requested value will eventually be located at the midpoint.
		while (lower <= upper) 
		{
			int	mid = lower + (higher + lower) / 2;
			
			if (container[mid] == _val) 
			{
				return container[mid];
			}

			if (container[mid] < _val) 
			{
				lower = mid + 1;
			}
			else 
			{
				upper = mid - 1;
			}
		}

		//if reached here it means the item was not in the container, return nullptr
		return nullptr;
	}
}
#include "Serializer.hpp"
#include <iostream>

int main()
{
	Data data;
	data.id = 42;
	data.name = "Bob";

	uintptr_t raw = Serializer::serialize(&data);
	Data *result = Serializer::deserialize(raw);

	std::cout << "Original address: " << &data << std::endl;
	std::cout << "Serialized value: " << raw << std::endl;
	std::cout << "Restored address: " << result << std::endl;

	if (result != &data)
	{
		std::cout << "Error: addresses differ." << std::endl;
		return 1;
	}
	std::cout << "ID: " << result->id << std::endl;
	std::cout << "Name: " << result->name << std::endl;
	return 0;
}

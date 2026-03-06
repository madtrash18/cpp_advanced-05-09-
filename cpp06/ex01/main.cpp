# include "Serializer.hpp"


int main()
{
	Data *origianl = new Data(42, "Example");

	std::cout << "Origianl pointer: " << origianl << std::endl;
	std::cout << "Original data - id:" << origianl->id \
	<< ", name: " << origianl->name << std::endl;

	uintptr_t	raw = Serializer::serialize(origianl);
	std::cout << "\nSerialized value: " << raw << std::endl;
	
	Data		*restored = Serializer::deserialize(raw);
	std::cout << "\nRestored pointer: " << restored << std::endl;

	if (origianl == restored)
	{
		std::cout << "\nSerialization successful!" << std::endl;
		std::cout << "Restored data id: " << restored->id << std::endl;
		std::cout << "Restored data name: " << restored->name << std::endl;
	}
	else
	{
		std::cout << "\nSerialization failed" << std::endl;
	}
	delete origianl;
	return 0;
}


// int main()
// {
// 	Data *origianl = new Data(42, "Example");

// 	uintptr_t	raw = Serializer::serialize(origianl);
// 	Data		*restored = Serializer::deserialize(raw);

// 	if (origianl == restored)
// 	{
// 		std::cout << "Serialization successful!" << std::endl;
// 		std::cout << "Original data id: " << origianl->id << std::endl;
// 		std::cout << "Restored data name: " << restored->name << std::endl;
// 	}
// 	else
// 	{
// 		std::cout << "Serialization failed" << std::endl;
// 	}
// 	delete origianl;
// 	return 0;
// }
#include "VehicleList.h"
void VehicleList::free() {

	for (int i = 0; i < capacity; i++)
	{
		delete vehicles[i];
	}

	delete[] vehicles;
	this->vehicles = nullptr;
	this->capacity = 0;
	this->countOfVehicles = 0;
}
void VehicleList::copyFrom(const VehicleList& other)
{
	this->capacity = other.capacity;
	this->countOfVehicles = other.countOfVehicles;

	this->vehicles = new Vehicle * [this->capacity];

	for (int i = 0; i < this->countOfVehicles; i++)
	{
		this->vehicles[i] = new Vehicle(*(other.vehicles[i]));
	}

	for (int i = this->countOfVehicles; i < this->capacity; i++)
	{
		this->vehicles[i] = nullptr;
	}
}
void VehicleList::moveFrom(VehicleList&& list)
{
	this->capacity = list.capacity;
	this->countOfVehicles = list.countOfVehicles;
	this->vehicles = list.vehicles;

	list.vehicles = nullptr;
	list.capacity = 0;
	list.countOfVehicles = 0;
}
const Vehicle& VehicleList::operator[](int index) const {

	return *(this->vehicles[index]);

}
int VehicleList::operator()(const char* input)
{
	int sizeOfInput = strlen(input);
	int count = 0;

	char* tempArray = new char[sizeOfInput + 1];

	for (int i = 0; i < countOfVehicles; i++)
	{
		for (int j = 0; j < sizeOfInput; j++)
		{
			tempArray[j] = vehicles[i]->getRegNumber()[j];
		}

		tempArray[sizeOfInput] = '\0';

		if (strcmp(input,tempArray) == 0)
		{
			count++;
		}
	}
	delete[] tempArray;

	return count;
}
 Vehicle& VehicleList::operator[](int index){

	return *(this->vehicles[index]);

}
void VehicleList::resize() {
	int sizeOfArray = this->capacity;
	Vehicle** newVehicles = new Vehicle*[sizeOfArray * 2];

	for (int i = 0; i < this->countOfVehicles; i++)
	{
		newVehicles[i] = this->vehicles[i];
	}

	delete[] vehicles;

	this->capacity = sizeOfArray * 2;
	this->vehicles = newVehicles;
}
auto VehicleList::operator<=>(const VehicleList& other)
{
	auto cmp = this->countOfVehicles <=> other.countOfVehicles;

	Vehicle* tempOfFirstArray = nullptr;
	Vehicle* tempOfSecondArray = nullptr;

	if (cmp == 0)
	{
		for (int i = 0; i < this->countOfVehicles; i++)
		{
			if (this->vehicles[i] != nullptr)
			{
				tempOfFirstArray = this->vehicles[i];
				break;
			}
		}
		for (int j = 0; j < other.countOfVehicles; j++)
		{
			if (other.vehicles[j] != nullptr)
			{
				tempOfSecondArray = other.vehicles[j];
				break;
			}
		}

		return tempOfFirstArray->getRegNumber() <=> tempOfSecondArray->getRegNumber();
	}

	return cmp;
}

bool VehicleList::searchVehicleByRegNumber(const char* registrationNumber)
{
	for (int i = 0; i < this->countOfVehicles; i++)
	{
		if (strcmp(vehicles[i]->getRegNumber(),registrationNumber) == 0)
		{
			return true;
		}
	}
	return false;
}

VehicleList::VehicleList(int capacity)
{
	this->vehicles = new Vehicle*[capacity];
}

VehicleList::~VehicleList()
{
	free();
}

VehicleList& VehicleList::operator+=(const Vehicle& vehicle)
{
	bool result = searchVehicleByRegNumber(vehicle.getRegNumber());

	if (!result)
	{
		if (countOfVehicles == capacity)
		{
			resize();
		}
		vehicles[countOfVehicles++] = new Vehicle(vehicle);
	}

	return *this;
}

VehicleList& VehicleList::operator-=(const Vehicle& vehicle)
{
	int index = 0;
	bool isInArray = searchVehicleByRegNumber(vehicle.getRegNumber());

	if (isInArray)
	{
		for (int i = 0; i < countOfVehicles; i++)
		{
			if (strcmp(vehicles[i]->getRegNumber(),vehicle.getRegNumber()) == 0)
			{
				index = i;
			}
		}

		vehicles[index] = nullptr;
	}

	return *this;
}
VehicleList::operator bool() const {

	return countOfVehicles > 0;

}

int VehicleList::getCapacity()
{
	return this->capacity;
}

int VehicleList::size()
{
	return this->countOfVehicles;
}

bool VehicleList::isFreeSlot(int pos)
{
	return this->vehicles[pos] == nullptr;
}

bool VehicleList::isEmpty()
{
	return this->countOfVehicles > 0;
}

Vehicle* VehicleList::find(const char* reg)
{
	for (int i = 0; i < this->countOfVehicles; i++)
	{
		if (strcmp(vehicles[i]->getRegNumber(), reg) == 0)
		{
			return vehicles[i];
		}
	}
	return nullptr;
}

std::ostream& operator<<(std::ostream& os, const VehicleList& vehicleList)
{
	for (int i = 0; i < vehicleList.capacity; i++)
	{
		if (vehicleList.vehicles[i] != nullptr)
		{
			os << *(vehicleList.vehicles[i]);
		}
		else {
			os << "*" << std::endl;
		}
	}
	return os;
}

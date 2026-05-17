#include "Point.h"
#include <sstream>
#include <vector>
#include <iostream>

#ifndef Matrix_h
#define Matrix_h
using namespace std;
template <typename Type>
class Matrix {
public:
	typedef unsigned int uint;
	typedef std::vector<Type> RowType;
	typedef std::vector<RowType> MassiveType;
	Matrix()
		: myRowCount(0), myColumnCount(0)
	{}
	Matrix(uint theRowCount, uint theColumnCount)
		: myRowCount(theRowCount), myColumnCount(theColumnCount)
	{
		myValues = MassiveType(myRowCount, RowType(myColumnCount));
	}
	uint RowCount() const { return myRowCount; }
	uint ColumnCount() const { return myColumnCount; }
	void SetRowCount(uint theRowCount)
	{
		myRowCount = theRowCount;
		myValues = MassiveType(myRowCount, RowType(myColumnCount));
	}
	void SetColumnCount(uint theColumnCount)
	{
		myColumnCount = theColumnCount;
		myValues = MassiveType(myRowCount, RowType(myColumnCount));
	}
	const Type& GetValue(const Point& thePoint) const
	{
		return myValues[thePoint.Row()][thePoint.Column()];
	}
	void SetValue(const Point& thePoint, Type& theValue)
	{
		if (thePoint.Row() > myRowCount || thePoint.Column() > myColumnCount) {
			return;
		}
		myValues[thePoint.Row()][thePoint.Column()] = theValue;
	}
	/* Функция заполнения элементов матрицы указанным значением theValue */
	void Fill(Type theValue)
	{
		for (uint i = 0; i < myRowCount; ++i) {
			for (uint j = 0; j < myColumnCount; ++j) {
				myValues[i][j] = theValue;
			}
		}
	}
	/* Функция очистки матрицы */
	void Erase()
	{
		myValues.clear();
	}
	bool IsEmpty()
	{
		return myValues.empty();
	}
	void Replace()
	{
		for (uint i = 0; i < myRowCount; i++)
		{
			for (uint j = 0; j < myColumnCount; j++)
			{
				if (myValues[i][j] == 'Б') {
					myValues[i][j] = '-';
				}
			}
		}
	}
	/* Функция вывода значений матрицы */
	void Print() const
	{
		for (uint i = 0; i < myRowCount; ++i) {
			for (uint j = 0; j < myColumnCount; ++j) {
				
				cout << myValues[i][j];
			
			}
			std::cout << std::endl;
		}
	}
	/* Количество ненулевых точек */
	uint NumberOfInitedPoints() const
	{
		uint aCount = 0;
		for (uint i = 0, n = myRowCount; i < n; ++i) {
			for (uint j = 0, n = myColumnCount; j < n; ++j) {
				Point aCurrentPoint(i, j);
				if (GetValue(aCurrentPoint) != 0) {
					++aCount;
				}
			}
		}
		return aCount;
	}
private:
	MassiveType myValues;
	uint myRowCount;
	uint myColumnCount;
};
#endif
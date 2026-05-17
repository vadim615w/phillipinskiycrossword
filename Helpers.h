#include "Point.h"
#include "Matrix.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#ifndef Helpers_h
#define Helpers_h
struct Combination {
	Combination(const Point& thePoint1, const Point& thePoint2)
	{
		Add(thePoint1);
		Add(thePoint2);
	}
	/* Функция добавления точки в контейнер myPoints. */
	void Add(const Point& thePoint)
	{
		myPoints.push_back(thePoint);
	}
	std::vector<Point> myPoints;
};
struct TwoPointsWithCombinations {
	Point myFirstPoint;
	Point mySecondPoint;
	unsigned int myValue;
	std::vector<Combination> myCombinations;
};
struct PointWithSymbol {
	Point myPoint;
	char mySymbol;
};
class Convert {
public:
	/* Функция для конверта char в unsigned int. */
	static unsigned int ConvertCharToUint(char theValue)
	{
		return static_cast<int> (theValue) - 48;
	}
	/* Функция для конверта unsigned int в char. */
	static char ConvertUintToChar(unsigned int theValue)
	{
		return static_cast<char> (theValue) + 48;
	}
};
class SymbolsHelper {
	/* Вспомогательный Enum для обозначения символов. */
	enum Symbols {
		TOPDOWN,
		LEFTRIGHT,
		RIGHTDOWN,
		LEFTDOWN,
		RIGHTTOP,
		LEFTTOP
	};

public:
	/* Возвращает символы для всех точек из комбинации theCombination. Используется КОИ-8
   кодировку. */
	static std::vector<PointWithSymbol> GetFillSymbolsForCombination(const Combination&
		theCombination)
	{
		std::vector<PointWithSymbol> aPointsWithSymbol;

		PointWithSymbol aTempPoint;
		aTempPoint.myPoint = theCombination.myPoints.front();
		aTempPoint.mySymbol = Convert::ConvertUintToChar
		(theCombination.myPoints.size());

		aPointsWithSymbol.push_back(aTempPoint); // Добавляем первую точку - число

		char aSymbol = '_';

		for (size_t i = 1; i < theCombination.myPoints.size() - 1; ++i) {
			// Добавляем символы в контейнер aPointsWithSymbol основываясь на текущей, предыдущей и следующей точках
			const Point& aPreviousPoint = theCombination.myPoints[i - 1];
			const Point& aCurrentPoint = theCombination.myPoints[i];
			const Point& aNextPoint = theCombination.myPoints[i + 1];

			if (aNextPoint.Row() == aCurrentPoint.Row() && aPreviousPoint.Row() == aCurrentPoint.Row()) {
				aSymbol = GetSymbolForEnum(LEFTRIGHT);
			}
			else if (aNextPoint.Column() == aCurrentPoint.Column() &&
				aPreviousPoint.Column() == aCurrentPoint.Column()) {
				aSymbol = GetSymbolForEnum(TOPDOWN);
			}
			else if (aNextPoint.Column() > aPreviousPoint.Column() && aNextPoint.Row()
> aPreviousPoint.Row()
&& aCurrentPoint.Row() == aPreviousPoint.Row()) {
				aSymbol = GetSymbolForEnum(RIGHTDOWN);
			}
			else if (aNextPoint.Column() > aPreviousPoint.Column() && aNextPoint.Row()
> aPreviousPoint.Row()
&& aCurrentPoint.Column() == aPreviousPoint.Column()) {
				aSymbol = GetSymbolForEnum(LEFTTOP);
			}
			else if (aNextPoint.Column() > aPreviousPoint.Column() && aNextPoint.Row()
				< aPreviousPoint.Row()) {
				aSymbol = GetSymbolForEnum(RIGHTTOP);
			}
			else if (aNextPoint.Column() < aPreviousPoint.Column() && aNextPoint.Row()
			> aPreviousPoint.Row()
				&& aCurrentPoint.Row() == aPreviousPoint.Row()) {
				aSymbol = GetSymbolForEnum(LEFTDOWN);
			}
			else if (aNextPoint.Column() < aPreviousPoint.Column() && aNextPoint.Row()
			> aPreviousPoint.Row()
				&& aCurrentPoint.Column() == aPreviousPoint.Column()) {
				aSymbol = GetSymbolForEnum(RIGHTTOP);
			}
			else if (aNextPoint.Column() < aPreviousPoint.Column() && aNextPoint.Row()
				< aPreviousPoint.Row()) {
				aSymbol = GetSymbolForEnum(LEFTTOP);
			}

			aTempPoint.myPoint = aCurrentPoint;
			aTempPoint.mySymbol = aSymbol;
			aPointsWithSymbol.push_back(aTempPoint); // Добавляем полученную точка + символ(структура PointWithSymbol)
		}

		aTempPoint.myPoint = theCombination.myPoints.back(); // Добавляем последнюю точку-число
		aTempPoint.mySymbol = Convert::ConvertUintToChar
		(theCombination.myPoints.size());

		aPointsWithSymbol.push_back(aTempPoint); // add end point
		return aPointsWithSymbol;
	}
private:
	// Функция возвращает символ для заданного значения Enum
	static char GetSymbolForEnum(Symbols theEnum)
	{
		// Символы из таблицы КОИ-8
		switch (theEnum) {
		case TOPDOWN: return (char)179; break;
		case LEFTRIGHT: return (char)196; break;
		case RIGHTDOWN: return (char)191; break;
		case LEFTDOWN: return (char)218; break;
		case RIGHTTOP: return (char)217; break;
		case LEFTTOP: return (char)192; break;
		default: return '*'; break;
		}
	}
};
class FstreamHelper {
public:
	/* Вспомогательная функция для чтения данных из файла и записи в матрицу. Возвращает
   true если считывание прошло
	успешно. */
	static bool ReadFileToMatrix(std::string& theFilename, Matrix<char>& theMatrix)
	{
		std::ifstream aFile(theFilename);
		if (!aFile.is_open()) {
			return false;
		}
		std::string aFileLineString;
		unsigned int aSize = 0;
		unsigned int aCurrentLine = 0;
		do {
			getline(aFile, aFileLineString); // Читаем строку
			if (aSize == 0) {
				aSize = aFileLineString.size();
				if (aSize == 0) {
					aFile.close();
					return false;
				}
			}
			if (theMatrix.IsEmpty()) {
				theMatrix.SetRowCount(aSize);
				theMatrix.SetColumnCount(aSize);
				theMatrix.Fill(0);
			}
			for (size_t j = 0; j < aFileLineString.size(); ++j) { // Посимвольно пишем строку в матрицу.
				theMatrix.SetValue(Point(aCurrentLine, j), aFileLineString[j]);
			}
			++aCurrentLine;
		} while (aCurrentLine < aSize);

		aFile.close();

		return true;
	}
};
#endif

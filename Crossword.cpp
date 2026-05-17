#include "Crossword.h"
#include <algorithm>
#include <string>
#include <fstream>
using namespace std;

/* Проверяет индексы на предмет выхода за пределы игровой матрицы. */
bool Crossword::CheckPointIndexes(int theRow, int theColumn)
{
	int aRows = static_cast<int> (myGameMatrix.RowCount());
	int aColumns = static_cast<int> (myGameMatrix.ColumnCount());

	if (theRow < 0 || theRow >= aRows || theColumn < 0 || theColumn >= aColumns) {
		return false;
	}

	return true;
}

/* Возвращает вектор точек окружающих данную точку. Выполняет проверку индексов на выход
за пределы матрицы.
 А так же производит проверку на предмет того что значение (число) в точке отсутствует.*/
std::vector<Point> Crossword::GetSiblingPoints(const Point& thePoint)
{
	std::vector<Point> aPoints;
	for (int i = 0; i < 4; ++i) {
		int aNewRow = thePoint.Row();
		int aNewColumn = thePoint.Column();
		switch (i) {
		case 0:
			aNewRow = thePoint.Row() - 1; // (i-1, j)
			break;
		case 1:
			aNewColumn = thePoint.Column() + 1; // (i, j+1)
			break;
		case 2:
			aNewRow = thePoint.Row() + 1; // (i+1, j)
			break;
		case 3:
			aNewColumn = thePoint.Column() - 1; // (i, j-1)
			break;
		default:
			break;
		}
		bool aResult = CheckPointIndexes(aNewRow, aNewColumn);
		if (aResult) {
			Point aPoint(aNewRow, aNewColumn);
			if (myGameMatrix.GetValue(aPoint) == '0') {
				aPoints.push_back(aPoint);
			}
		}
	}
	return aPoints;
}
/* Функция позволяет произвести проверку на предмет самопересечения, пересечения
theCombination других комбинаций * или чисел. */
bool Crossword::CheckIntersect(const Combination& theCombination, Matrix<char> theMatrix, char theFillSymbol)
{
	const std::vector<Point>& aCombPoints = theCombination.myPoints;
	for (size_t i = 1; i < aCombPoints.size() - 1; ++i) {
		const Point& aPoint = aCombPoints[i];
		// Проверяем самопересечение
		if (std::count(aCombPoints.begin() + i, aCombPoints.end(), aPoint) > 1) {
			return false;
		}
		// Проверяем пересечение с другими комбинациями или числами
		char aValue = theMatrix.GetValue(aPoint);
		if (aValue != theFillSymbol) {
			return false;
		}
	}
	return true;
}
/* Рекурсивная функция, возвращающая все комбинации (набор точек) которыми могут быть
соединены точки thePoint1 * и thePoint2. Аргумент theNumber характеризует количество точек между ними, включая их
самих. */
std::vector<Combination> Crossword::GetAllCombinationsForPoints(const Point& thePoint1, const Point& thePoint2, int theNumber)
{
	std::vector<Combination> aCombinations;

	if (theNumber == 2) {
		int aFirstPointRow = static_cast<int> (thePoint1.Row());
		int aSecondPointRow = static_cast<int> (thePoint2.Row());
		int aFirstPointColumn = static_cast<int> (thePoint1.Column());
		int aSecondPointColumn = static_cast<int> (thePoint2.Column());
		if ((aFirstPointRow == aSecondPointRow && std::abs(aFirstPointColumn -
			aSecondPointColumn) == 1) ||
			(aFirstPointColumn == aSecondPointColumn && std::abs(aFirstPointRow -
				aSecondPointRow) == 1)) {
			Combination aComb(thePoint1, thePoint2);
			aCombinations.push_back(aComb);
		}
	}
	else {
		std::vector<Point> aSiblingPoints = GetSiblingPoints(thePoint2); // Получаем окружающие точки

			for (size_t aPointIndex = 0; aPointIndex < aSiblingPoints.size(); ++aPointIndex)
			{
				// Для каждой из таких точек пытаемся получить комбинации соединящие ее с  первой точкой.
					std::vector<Combination> aCombsTemp = GetAllCombinationsForPoints(thePoint1, aSiblingPoints[aPointIndex], theNumber - 1);
				for (size_t aCombIndex = 0; aCombIndex < aCombsTemp.size(); ++aCombIndex) {
					aCombsTemp[aCombIndex].Add(thePoint2); // Добавляем вторую точку в эту комбинацию
						if (CheckIntersect(aCombsTemp[aCombIndex], myGameMatrix, '0')) { // Если нет пересечений, то добавляем
								aCombinations.push_back(aCombsTemp[aCombIndex]);
						}
				}
			}
	}
	return aCombinations;
}
/* Вспомогательная функция. Добавляет точку в необходимую пару или создает новую пару. */
void Crossword::AddOrCreatePair(const Point& thePoint, unsigned int theNumber)
{
	for (size_t i = 0; i < myPairs.size(); ++i) {
		TwoPointsWithCombinations& aPair = myPairs[i];
		if (aPair.myValue == theNumber && !aPair.mySecondPoint.IsValid()) {
			aPair.mySecondPoint = thePoint;
			return;
		}
	}
	// Если не нашли свободную пару, то создаем новую. Вторая точка не валидная при этом.
	TwoPointsWithCombinations aTempPair;
	aTempPair.myFirstPoint = thePoint;
	aTempPair.myValue = theNumber;
	myPairs.push_back(aTempPair);
}
/* Создает пары чисел и добавляет их в myPairs. Единицы пропускаем, поскольку они не
имеют пары. */
void Crossword::CreatePairs()
{
	for (unsigned int i = 0, n = myGameMatrix.RowCount(); i < n; ++i) {
		for (unsigned int j = 0, m = myGameMatrix.ColumnCount(); j < m; ++j) {
			Point aPoint(i, j);
			char aValue = myGameMatrix.GetValue(aPoint);
			if (aValue != '0') {
				int anIntValue = Convert::ConvertCharToUint(aValue);
				if (anIntValue == 1) {
					continue;
				}
				AddOrCreatePair(aPoint, anIntValue);
			}
		}
	}
}
// Инициализирует myPairs.myCombinations используя функцию GetAllCombinationsForPoints
void Crossword::FillCombinationsOfPairs()
{
	for (size_t i = 0; i < myPairs.size(); ++i) {
		TwoPointsWithCombinations& aPair = myPairs[i];
		if (!aPair.myFirstPoint.IsValid() || !aPair.mySecondPoint.IsValid()) {
			std::cout << "Error: point is not valid" << std::endl;
			return;
		}
		if (aPair.myValue == 1) {
			continue;
		}
		aPair.myCombinations = GetAllCombinationsForPoints(aPair.myFirstPoint,
			aPair.mySecondPoint, aPair.myValue);
	}
}
/* Заполняет указанную матрицу theMatrix необходимыми символами согласно комбинации
theCombination */
void Crossword::FillResolvedMatrix(const Combination& theCombination, Matrix<char>&
	theMatrix)
{
	//char aFillSymbol = '*';
	std::vector<PointWithSymbol> aSymbols = SymbolsHelper::GetFillSymbolsForCombination
	(theCombination);
	for (size_t i = 0; i < theCombination.myPoints.size(); ++i) {
		const Point& aPoint = theCombination.myPoints[i];
		theMatrix.SetValue(aPoint, aSymbols[i].mySymbol);
	}
}
void Crossword::FillOneNumbers(Matrix<char>& theOutputMatrix)
{
	for (unsigned int i = 0, n = myGameMatrix.RowCount(); i < n; ++i) {
		for (unsigned int j = 0, m = myGameMatrix.ColumnCount(); j < m; ++j) {
			Point aPoint(i, j);
			char aValue = myGameMatrix.GetValue(aPoint);
			if (aValue == '1') {
				theOutputMatrix.SetValue(aPoint, aValue);
			}
		}
	}
}
/* Функция выполняющая перебор комбинаций по возрастанию чисел. Проверяет пересечения с
другими комбинациями.
 Возвращает заполненую матрицу символами. Использует вспомогательную функцию
FillResolvedMatrix для заполнения */
Matrix<char> Crossword::MergeCombinations()
{
	char aFillSymbol = ' ';

	Matrix<char> aResolvedGame(myGameMatrix.ColumnCount(), myGameMatrix.RowCount());
	aResolvedGame.Fill(aFillSymbol);
	// Заполняем поле единицами, посколько они не добавлялись в myPair.
	FillOneNumbers(aResolvedGame);


	for (unsigned int i = 2; i <= 10; ++i) {
		for (size_t aPairIndex = 0; aPairIndex < myPairs.size(); ++aPairIndex) {
			TwoPointsWithCombinations& aPair = myPairs[aPairIndex];
			if (aPair.myValue == i) {
				for (unsigned int anCombIndex = 0; anCombIndex <
					aPair.myCombinations.size(); ++anCombIndex) {
					Combination& aCombination = aPair.myCombinations[anCombIndex];
					bool aRes = CheckIntersect(aCombination, aResolvedGame,
						aFillSymbol);
					if (aRes) {
						FillResolvedMatrix(aCombination, aResolvedGame);
						break;
					}
				}
			}
		}
	}
	return aResolvedGame;
}

/* Основная функция для решения филипинского кроссворда. */
bool Crossword::Perform(std::string& theFilename)
{
	bool aResult = FstreamHelper::ReadFileToMatrix(theFilename, myGameMatrix);

	if (!aResult) {
		myGameMatrix.Erase();
		return false;
	}
	myGameMatrix.Print();
	CreatePairs();
	FillCombinationsOfPairs();
	std::cout << "_____________________________________" << std::endl;
	Matrix<char> aResolvedGame = MergeCombinations();
	aResolvedGame.Replace();
	aResolvedGame.Print();

	myGameMatrix.Erase();

	return true;
}

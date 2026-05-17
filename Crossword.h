#include "Point.h"
#include "Matrix.h"
#include "Helpers.h"
#include <vector>

#ifndef Combination_h
#define Combination_h
class Crossword {
public:
	bool CheckPointIndexes(int theRow, int theColumn);
	std::vector<Point> GetSiblingPoints(const Point& thePoint);
	bool CheckIntersect(const Combination& theCombination, Matrix<char> theMatrix, char theFillSymbol);
	std::vector<Combination> GetAllCombinationsForPoints(const Point& thePoint1, const Point& thePoint2, int theNumber);
	void AddOrCreatePair(const Point& thePoint, unsigned int theNumber); 
	void CreatePairs();
		void FillCombinationsOfPairs(); 
	void FillResolvedMatrix(const Combination& theCombination, Matrix<char>& theMatrix);
	void FillOneNumbers(Matrix<char>& theOutputMatrix);
	Matrix<char> MergeCombinations();

	bool Perform(std::string& theFilename);
private:
	Matrix<char> myGameMatrix;
	std::vector<TwoPointsWithCombinations> myPairs;
};
#endif
#ifndef Point_h
#define Point_h

class Point {
public:
    // Конструкторы
    Point()
        : myIsValid(false)
    {}

    Point(unsigned int theRow, unsigned int theColumn)
        : myRow(theRow), myColumn(theColumn), myIsValid(true)
    {}

    // Получение номера строки и столбца
    unsigned int Row() const { return myRow; }
    unsigned int Column() const { return myColumn; }

    // Проверка валидности точки
    bool IsValid() const { return myIsValid; }

    // Перегрузка операторов сравнения
    bool operator != (const Point& thePoint) const { return !(thePoint == *this); }

    bool operator == (const Point& thePoint) const {
        return thePoint.Row() == Row() &&
            thePoint.Column() == Column();
    }

private:
    unsigned int myRow;     // Номер строки
    unsigned int myColumn;  // Номер столбца
    bool myIsValid;         // Флаг валидности точки
};

#endif

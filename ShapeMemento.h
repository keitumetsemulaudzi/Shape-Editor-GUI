#ifndef SHAPEMEMENTO_H
#define SHAPEMEMENTO_H

#include <QVector>
#include "Shape.h"

class ShapeMemento
{
public:
    QVector<Shape*> shapes;
    int currentIndex;
};

#endif
#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "Shape2Property.h"

class Rectangle : public Shape2Property{

public:

    Rectangle(){}

    void draw(QPainter &painter) const override{

    painter.setPen(QPen(getPenColour(), getPenWidth()));
    painter.setBrush(QBrush(getFillColour()));

    int width = getProperty1();
    int height = getProperty2();

    painter.drawRect(60, 40, width, height);

    }
};

#endif

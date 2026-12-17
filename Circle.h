#ifndef CIRCLE_H
#define CIRCLE_H

#include "Shape1Property.h"

class Circle : public Shape1Property{

public:

    Circle(){}

    void draw(QPainter &painter) const override{

        painter.setPen(QPen(getPenColour(), getPenWidth()));
        painter.setBrush(QBrush(getFillColour()));

        int radius = getProperty1();

        painter.drawEllipse(50, 50, radius, radius);
    }

};

#endif
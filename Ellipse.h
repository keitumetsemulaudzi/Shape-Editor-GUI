#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "Shape2Property.h"

class Ellipse : public Shape2Property{

public:

    Ellipse(){}

    void draw(QPainter &painter) const override{

        painter.setPen(QPen(getPenColour(), getPenWidth()));
        painter.setBrush(QBrush(getFillColour()));

        int width = getProperty1();
        int height = getProperty2();

        painter.drawEllipse(50, 50, width, height);
    }
};

#endif

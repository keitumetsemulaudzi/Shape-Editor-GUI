#ifndef SQUARE_H
#define SQUARE_H

#include "Shape1Property.h"

class Square : public Shape1Property{

public:

    Square(){}

    void draw(QPainter &painter) const override{

        painter.setPen(QPen(getPenColour(), getPenWidth()));
        painter.setBrush(QBrush(getFillColour()));

        int size = getProperty1();

        painter.drawRect(50, 50, size, size);
    }

};

#endif


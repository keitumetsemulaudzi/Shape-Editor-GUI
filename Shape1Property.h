#ifndef SHAPE1PROPERTY_H
#define SHAPE1PROPERTY_H

#include "Shape.h"

class Shape1Property : public Shape {

private:
    int property1;

public:
    Shape1Property()
    {
        property1 = 0;
    }

    int getProperty1() const
    {
        return property1;
    }

    void setProperty1(int property1)
    {
        this->property1 = property1;
    }
};

#endif
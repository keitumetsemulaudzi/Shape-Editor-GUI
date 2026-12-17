#ifndef SHAPE2PROPERTY_H
#define SHAPE2PROPERTY_H

#include "Shape1Property.h"

class Shape2Property : public Shape1Property {

private:
    int property2;

public:
    Shape2Property()
    {
        property2 = 0;
    }

    int getProperty2() const
    {
        return property2;
    }

    void setProperty2(int property2)
    {
        this->property2 = property2;
    }
};

#endif
#ifndef SHAPE_H
#define SHAPE_H

#include <QColor>
#include <QPainter>

class Shape {

public:
    Shape()
    {
        penWidth = 1;
        penColour = Qt::black;
        fillColour = Qt::white;
    }

    int getPenWidth() const
    {
        return penWidth;
    }

    QColor getPenColour() const
    {
        return penColour;
    }

    QColor getFillColour() const
    {
        return fillColour;
    }

    void setPenWidth(int penWidth)
    {
        this->penWidth = penWidth;
    }

    void setPenColour(QColor penColour)
    {
        this->penColour = penColour;
    }

    void setPenFillColour(QColor fillColour)
    {
        this->fillColour = fillColour;
    }

    virtual void draw(QPainter &painter) const = 0;

    virtual ~Shape() {}

private:
    int penWidth;
    QColor penColour;
    QColor fillColour;
};

#endif
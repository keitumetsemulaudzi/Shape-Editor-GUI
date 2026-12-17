#ifndef SHAPELIST_H
#define SHAPELIST_H

#include <QVector>
#include "Shape.h"
#include "ShapeMemento.h"

class ShapeList
{
private:
    QVector<Shape*> shapes;
    int currentIndex;

    ShapeList()
    {
        currentIndex = -1;
    }

public:
    static ShapeList& getInstance()
    {
        static ShapeList instance;
        return instance;
    }

    void addShape(Shape* shape)
    {
        shapes.append(shape);
        currentIndex = shapes.size() - 1;
    }

    Shape* getCurrentShape()
    {
        if (shapes.isEmpty())
            return nullptr;

        return shapes[currentIndex];
    }

    void next()
    {
        if (currentIndex < shapes.size() - 1)
            currentIndex++;
    }

    void previous()
    {
        if (currentIndex > 0)
            currentIndex--;
    }

    int size() const
    {
        return shapes.size();
    }

    ShapeMemento createMemento()
    {
        ShapeMemento memento;

        memento.shapes = shapes;
        memento.currentIndex = currentIndex;

        return memento;
    }

    void restoreMemento(const ShapeMemento &memento)
    {
        shapes = memento.shapes;

        if (!shapes.isEmpty())
            currentIndex = 0;
        else
            currentIndex = -1;
    }
};

#endif
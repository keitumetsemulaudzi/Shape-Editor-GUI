#include "mainwindow.h"
#include <QPainter>
#include <QLabel>
#include <QFile>
#include <QMessageBox>
#include <QDomDocument>
#include <QDomElement>
#include <QDomNodeList>
#include <QDir>
#include <QCoreApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QWidget>
#include "Circle.h"
#include "Square.h"
#include "Ellipse.h"
#include "Rectangle.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{

    setWindowTitle("Shape Drawer");
    resize(800, 600);

    shapeList = &ShapeList::getInstance();

    loadShapesFromXML();
    update();

    // widgets
    shapeComboBox = new QComboBox(this);
    penColourComboBox = new QComboBox(this);
    fillColourComboBox = new QComboBox(this);

    property1SpinBox = new QSpinBox(this);
    property2SpinBox = new QSpinBox(this);
    penWidthSpinBox = new QSpinBox(this);

    createButton = new QPushButton("Create Shape", this);
    nextButton = new QPushButton("Next", this);
    previousButton = new QPushButton("Previous", this);
    backupButton = new QPushButton("Backup", this);
    restoreButton = new QPushButton("Restore", this);

    // combo items
    shapeComboBox->addItems({"Circle", "Square", "Ellipse", "Rectangle"});
    penColourComboBox->addItems({"Black", "Red", "Green", "Blue"});
    fillColourComboBox->addItems({"Black", "Red", "Green", "Blue"});

    // spin ranges
    property1SpinBox->setRange(1, 500);
    property2SpinBox->setRange(1, 500);
    penWidthSpinBox->setRange(1, 20);

    // central widget
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // labels
    QLabel *shapeLabel = new QLabel("Shape");
    QLabel *property1Label = new QLabel("Property1");
    QLabel *property2Label = new QLabel("Property2");
    QLabel *penWidthLabel = new QLabel("Pen Width");
    QLabel *penColourLabel = new QLabel("Pen Colour");
    QLabel *fillColourLabel = new QLabel("Fill Colour");

    // layout
    QGridLayout *controlsLayout = new QGridLayout();

    controlsLayout->addWidget(shapeLabel, 0, 0);
    controlsLayout->addWidget(shapeComboBox, 0, 1);

    controlsLayout->addWidget(property1Label, 1, 0);
    controlsLayout->addWidget(property1SpinBox, 1, 1);

    controlsLayout->addWidget(property2Label, 2, 0);
    controlsLayout->addWidget(property2SpinBox, 2, 1);

    controlsLayout->addWidget(penWidthLabel, 3, 0);
    controlsLayout->addWidget(penWidthSpinBox, 3, 1);

    controlsLayout->addWidget(penColourLabel, 4, 0);
    controlsLayout->addWidget(penColourComboBox, 4, 1);

    controlsLayout->addWidget(fillColourLabel, 5, 0);
    controlsLayout->addWidget(fillColourComboBox, 5, 1);

    controlsLayout->addWidget(createButton, 6, 0, 1, 2);

    QHBoxLayout *navLayout = new QHBoxLayout();
    navLayout->addWidget(previousButton);
    navLayout->addWidget(nextButton);
    navLayout->addWidget(backupButton);
    navLayout->addWidget(restoreButton);

    QVBoxLayout *mainLayout = new QVBoxLayout();
    mainLayout->addLayout(controlsLayout);
    mainLayout->addStretch();
    mainLayout->addLayout(navLayout);

    centralWidget->setLayout(mainLayout);

    // connections
    connect(createButton, &QPushButton::clicked, this, &MainWindow::createShape);
    connect(nextButton, &QPushButton::clicked, this, &MainWindow::nextShape);
    connect(previousButton, &QPushButton::clicked, this, &MainWindow::previousShape);
    connect(backupButton, &QPushButton::clicked,this, &MainWindow::backupShapes);
    connect(restoreButton, &QPushButton::clicked,this, &MainWindow::restoreShapes);
}

// Color
static QColor getColor(const QString &text)
{
    if (text == "Red") return Qt::red;
    if (text == "Green") return Qt::green;
    if (text == "Blue") return Qt::blue;
    return Qt::black;
}

// CREATE SHAPE
void MainWindow::createShape()
{
    Shape *shape = nullptr;

    QString type = shapeComboBox->currentText();

    if (type == "Circle")
        shape = new Circle();
    else if (type == "Square")
        shape = new Square();
    else if (type == "Ellipse")
        shape = new Ellipse();
    else
        shape = new Rectangle();

    shape->setPenWidth(penWidthSpinBox->value());
    shape->setPenColour(getColor(penColourComboBox->currentText()));
    shape->setPenFillColour(getColor(fillColourComboBox->currentText()));

    if (auto s1 = dynamic_cast<Shape1Property*>(shape))
        s1->setProperty1(property1SpinBox->value());

    if (auto s2 = dynamic_cast<Shape2Property*>(shape))
        s2->setProperty2(property2SpinBox->value());

    shapeList->addShape(shape);

    update();
}

// PAINT
void MainWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    painter.translate(250,250);

    Shape *shape = shapeList->getCurrentShape();

    if (shape)
        shape->draw(painter);
}

void MainWindow::loadShapesFromXML()
{
    QFile file(QCoreApplication::applicationDirPath() + "/Shapes.xml");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::critical(this, "Error", "Cannot open XML from resources!");
        return;
    }

    QDomDocument doc;

    if (!doc.setContent(&file))
    {
        file.close();
        QMessageBox::critical(this, "Error", "Invalid XML format!");
        return;
    }

    file.close();

    QDomElement root = doc.documentElement();
    QDomNodeList shapes = root.elementsByTagName("shape");

    for (int i = 0; i < shapes.count(); i++)
    {
        QDomElement e = shapes.at(i).toElement();

        QString type = e.attribute("type");
        int pw = e.attribute("pw").toInt();
        QString pc = e.attribute("pc");
        QString fc = e.attribute("fc");
        int p1 = e.attribute("p1").toInt();
        int p2 = e.attribute("p2").toInt();

        Shape *shape = nullptr;

        if (type == "Circle") shape = new Circle();
        else if (type == "Square") shape = new Square();
        else if (type == "Ellipse") shape = new Ellipse();
        else if (type == "Rectangle") shape = new Rectangle();

        if (!shape) continue;

        shape->setPenWidth(pw);
        shape->setPenColour(getColor(pc));
        shape->setPenFillColour(getColor(fc));

        if (auto s1 = dynamic_cast<Shape1Property*>(shape))
            s1->setProperty1(p1);

        if (auto s2 = dynamic_cast<Shape2Property*>(shape))
            s2->setProperty2(p2);

        shapeList->addShape(shape);
    }
}

// NAVIGATION
void MainWindow::nextShape()
{
    shapeList->next();
    update();
}

void MainWindow::previousShape()
{
    shapeList->previous();
    update();
}

void MainWindow::backupShapes()
{
    backup = shapeList->createMemento();
    hasBackup = true;

    QMessageBox::information(this,"Backup","Application state saved.");
}

void MainWindow::restoreShapes()
{
    if (!hasBackup)
    {
        QMessageBox::warning(this,"Restore","No backup exists.");
        return;
    }

    shapeList->restoreMemento(backup);

    update();

    QMessageBox::information(this,"Restore","Application restored.");
}

// destructor
MainWindow::~MainWindow()
{

}
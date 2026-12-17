#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QComboBox>
#include <QSpinBox>
#include <QPaintEvent>
#include <QWidget>
#include <QPushButton>
#include "ShapeList.h"
#include "Shape.h"
#include "ShapeMemento.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void createShape();
    void nextShape();
    void previousShape();
    void backupShapes();
    void restoreShapes();

private:
    // UI widgets
    QComboBox *shapeComboBox;
    QComboBox *penColourComboBox;
    QComboBox *fillColourComboBox;

    QSpinBox *property1SpinBox;
    QSpinBox *property2SpinBox;
    QSpinBox *penWidthSpinBox;

    QPushButton *createButton;
    QPushButton *nextButton;
    QPushButton *previousButton;

    QPushButton *backupButton;
    QPushButton *restoreButton;

    ShapeList *shapeList;

    void loadShapesFromXML();

    ShapeMemento backup;
    bool hasBackup = false;
};

#endif

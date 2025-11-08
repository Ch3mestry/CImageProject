#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include <QMainWindow>
#include <QImage>
#include <QLabel>
#include <QScrollArea>
#include <QPushButton>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QSlider>
#include <QComboBox>
#include <QGroupBox>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void openImage();
    void saveImage();
    void scaleImage();
    void rotateImage();
    void applyFilter();
    void resetImage();
    void onCompareButtonPressed();
    void onCompareButtonReleased();

private:
    void setupUI();
    void updateImageDisplay();

    QImage originalImage;
    QImage currentImage;

    QScrollArea *scrollArea;
    QLabel *imageLabel;

    QPushButton *openButton;
    QPushButton *saveButton;
    QPushButton *resetButton;
    QPushButton *compareButton;

    QSpinBox *widthSpinBox;
    QSpinBox *heightSpinBox;
    QPushButton *scaleButton;

    QDoubleSpinBox *angleSpinBox;
    QPushButton *rotateButton;

    QComboBox *filterComboBox;
    QPushButton *applyFilterButton;

    QSlider *rSlider;
    QSlider *gSlider;
    QSlider *bSlider;

    QLabel *rLabel;
    QLabel *gLabel;
    QLabel *bLabel;
};

#endif
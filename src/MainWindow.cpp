#include "MainWindow.hpp"
#include "ImageProcessor.hpp"
#include <QFileDialog>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QGridLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    setWindowTitle("Image Processor with Compare Feature");
    setMinimumSize(1000, 700);
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    QVBoxLayout *imageLayout = new QVBoxLayout();

    scrollArea = new QScrollArea();
    imageLabel = new QLabel();
    imageLabel->setBackgroundRole(QPalette::Dark);
    imageLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    imageLabel->setScaledContents(false);
    imageLabel->setMinimumSize(600, 400);

    scrollArea->setWidget(imageLabel);
    scrollArea->setVisible(false);
    scrollArea->setWidgetResizable(true);
    imageLayout->addWidget(scrollArea);

    QVBoxLayout *controlLayout = new QVBoxLayout();
    controlLayout->setAlignment(Qt::AlignTop);

    QGroupBox *fileGroup = new QGroupBox("File Operations");
    QVBoxLayout *fileLayout = new QVBoxLayout();

    openButton = new QPushButton("Open Image");
    saveButton = new QPushButton("Save Image");
    resetButton = new QPushButton("Reset to Original");
    compareButton = new QPushButton("Show Original (Hold)");

    compareButton->setToolTip("Press and hold to see original image, release to see processed image");

    fileLayout->addWidget(openButton);
    fileLayout->addWidget(saveButton);
    fileLayout->addWidget(resetButton);
    fileLayout->addWidget(compareButton);
    fileGroup->setLayout(fileLayout);
    controlLayout->addWidget(fileGroup);

    QGroupBox *scaleGroup = new QGroupBox("Scale Image");
    QGridLayout *scaleLayout = new QGridLayout();

    scaleLayout->addWidget(new QLabel("Width:"), 0, 0);
    widthSpinBox = new QSpinBox();
    widthSpinBox->setRange(1, 5000);
    widthSpinBox->setValue(800);
    scaleLayout->addWidget(widthSpinBox, 0, 1);

    scaleLayout->addWidget(new QLabel("Height:"), 1, 0);
    heightSpinBox = new QSpinBox();
    heightSpinBox->setRange(1, 5000);
    heightSpinBox->setValue(600);
    scaleLayout->addWidget(heightSpinBox, 1, 1);

    scaleButton = new QPushButton("Apply Scale");
    scaleLayout->addWidget(scaleButton, 2, 0, 1, 2);
    scaleGroup->setLayout(scaleLayout);
    controlLayout->addWidget(scaleGroup);

    QGroupBox *rotateGroup = new QGroupBox("Rotate Image");
    QVBoxLayout *rotateLayout = new QVBoxLayout();

    rotateLayout->addWidget(new QLabel("Angle (degrees):"));
    angleSpinBox = new QDoubleSpinBox();
    angleSpinBox->setRange(-360, 360);
    angleSpinBox->setValue(0);
    angleSpinBox->setSingleStep(5);
    rotateLayout->addWidget(angleSpinBox);

    rotateButton = new QPushButton("Apply Rotation");
    rotateLayout->addWidget(rotateButton);
    rotateGroup->setLayout(rotateLayout);
    controlLayout->addWidget(rotateGroup);

    QGroupBox *filterGroup = new QGroupBox("Image Filters");
    QVBoxLayout *filterLayout = new QVBoxLayout();

    filterComboBox = new QComboBox();
    filterComboBox->addItem("Grayscale");
    filterComboBox->addItem("Gaussian Blur");
    filterComboBox->addItem("Contrast Stretching");
    filterComboBox->addItem("RGB Adjustment");
    filterLayout->addWidget(filterComboBox);

    rLabel = new QLabel("Red: 100%");
    filterLayout->addWidget(rLabel);
    rSlider = new QSlider(Qt::Horizontal);
    rSlider->setRange(0, 200);
    rSlider->setValue(100);
    filterLayout->addWidget(rSlider);

    gLabel = new QLabel("Green: 100%");
    filterLayout->addWidget(gLabel);
    gSlider = new QSlider(Qt::Horizontal);
    gSlider->setRange(0, 200);
    gSlider->setValue(100);
    filterLayout->addWidget(gSlider);

    bLabel = new QLabel("Blue: 100%");
    filterLayout->addWidget(bLabel);
    bSlider = new QSlider(Qt::Horizontal);
    bSlider->setRange(0, 200);
    bSlider->setValue(100);
    filterLayout->addWidget(bSlider);

    applyFilterButton = new QPushButton("Apply Filter");
    filterLayout->addWidget(applyFilterButton);
    filterGroup->setLayout(filterLayout);
    controlLayout->addWidget(filterGroup);

    controlLayout->addStretch();

    mainLayout->addLayout(imageLayout, 4);
    mainLayout->addLayout(controlLayout, 1);

    connect(openButton, &QPushButton::clicked, this, &MainWindow::openImage);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::saveImage);
    connect(resetButton, &QPushButton::clicked, this, &MainWindow::resetImage);
    connect(scaleButton, &QPushButton::clicked, this, &MainWindow::scaleImage);
    connect(rotateButton, &QPushButton::clicked, this, &MainWindow::rotateImage);
    connect(applyFilterButton, &QPushButton::clicked, this, &MainWindow::applyFilter);

    connect(compareButton, &QPushButton::pressed, this, &MainWindow::onCompareButtonPressed);
    connect(compareButton, &QPushButton::released, this, &MainWindow::onCompareButtonReleased);

    connect(rSlider, &QSlider::valueChanged, this, [this](int value)
            { rLabel->setText(QString("Red: %1%").arg(value)); });
    connect(gSlider, &QSlider::valueChanged, this, [this](int value)
            { gLabel->setText(QString("Green: %1%").arg(value)); });
    connect(bSlider, &QSlider::valueChanged, this, [this](int value)
            { bLabel->setText(QString("Blue: %1%").arg(value)); });
}

void MainWindow::openImage()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "Open Image", "", "Image Files (*.png *.jpg *.jpeg *.bmp)");

    if (!fileName.isEmpty())
    {
        originalImage.load(fileName);
        if (originalImage.isNull())
        {
            QMessageBox::warning(this, "Error", "Cannot load image file");
            return;
        }

        currentImage = originalImage;
        updateImageDisplay();
        scrollArea->setVisible(true);

        widthSpinBox->setValue(currentImage.width());
        heightSpinBox->setValue(currentImage.height());
    }
}

void MainWindow::saveImage()
{
    if (currentImage.isNull())
    {
        QMessageBox::warning(this, "Error", "No image to save");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Save Image", "", "PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)");

    if (!fileName.isEmpty())
    {
        if (!currentImage.save(fileName))
        {
            QMessageBox::warning(this, "Error", "Cannot save image file");
        }
    }
}

void MainWindow::scaleImage()
{
    if (currentImage.isNull())
        return;

    int newWidth = widthSpinBox->value();
    int newHeight = heightSpinBox->value();

    currentImage = ImageProcessor::scale(currentImage, newWidth, newHeight);
    updateImageDisplay();
}

void MainWindow::rotateImage()
{
    if (currentImage.isNull())
        return;

    double angle = angleSpinBox->value();
    currentImage = ImageProcessor::rotate(currentImage, angle);
    updateImageDisplay();
}

void MainWindow::applyFilter()
{
    if (currentImage.isNull())
        return;

    int filterIndex = filterComboBox->currentIndex();

    switch (filterIndex)
    {
    case 0:
        currentImage = ImageProcessor::convertToGrayscale(currentImage);
        break;
    case 1:
        currentImage = ImageProcessor::gaussianBlur(currentImage);
        break;
    case 2:
        currentImage = ImageProcessor::contrastStretching(currentImage);
        break;
    case 3:
    {
        double rFactor = rSlider->value() / 100.0;
        double gFactor = gSlider->value() / 100.0;
        double bFactor = bSlider->value() / 100.0;
        currentImage = ImageProcessor::adjustRGB(currentImage, rFactor, gFactor, bFactor);
    }
    break;
    }

    updateImageDisplay();
}

void MainWindow::resetImage()
{
    if (!originalImage.isNull())
    {
        currentImage = originalImage;
        updateImageDisplay();

        widthSpinBox->setValue(currentImage.width());
        heightSpinBox->setValue(currentImage.height());
        angleSpinBox->setValue(0);
        rSlider->setValue(100);
        gSlider->setValue(100);
        bSlider->setValue(100);
    }
}

void MainWindow::onCompareButtonPressed()
{
    if (!originalImage.isNull())
    {
        QPixmap pixmap = QPixmap::fromImage(originalImage);
        imageLabel->setPixmap(pixmap);
        imageLabel->adjustSize();

        compareButton->setText("Showing Original");
    }
}

void MainWindow::onCompareButtonReleased()
{
    if (!currentImage.isNull())
    {
        QPixmap pixmap = QPixmap::fromImage(currentImage);
        imageLabel->setPixmap(pixmap);
        imageLabel->adjustSize();

        compareButton->setText("Show Original (Hold)");
    }
}

void MainWindow::updateImageDisplay()
{
    if (!currentImage.isNull())
    {
        QPixmap pixmap = QPixmap::fromImage(currentImage);
        imageLabel->setPixmap(pixmap);
        imageLabel->adjustSize();
    }
}
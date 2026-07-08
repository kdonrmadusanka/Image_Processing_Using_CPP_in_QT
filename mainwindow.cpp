#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "DFSProcessor.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnLoad_clicked()
{
    //1. Open file dialog
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "",
        "Image (*.png *.jpg *.jpeg *.bmp)"
    );

    // 2. Load imageusing OpenCV
    originalImage = cv::imread(fileName.toStdString());

    if(originalImage.empty()) {
        qDebug() << "Failed to load image!";
        return;
    }

    // 3. Convert BGR (OpenCV) -> RGB (Qt)
    cv::Mat rgbImage;
    cv::cvtColor(originalImage, rgbImage, cv::COLOR_BGR2RGB);

    // 4. Convert cv::Mat -> QImage
    QImage qimg(
        rgbImage.data,
        rgbImage.cols,
        rgbImage.rows,
        rgbImage.step,
        QImage::Format_RGB888
        );

    // 5. Show in QLabel
    ui->lblOriginalImage->setPixmap(
        QPixmap::fromImage(qimg). scaled(
            ui->lblOriginalImage->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            )
        );
}

QImage MainWindow::convert(const cv::Mat& image)
{
    if (image.empty())
        return QImage();

    if (image.type() == CV_8UC3)
    {
        cv::Mat rgb;
        cv::cvtColor(image, rgb, cv::COLOR_BGR2RGB);

        return QImage(rgb.data,
                      rgb.cols,
                      rgb.rows,
                      rgb.step,
                      QImage::Format_RGB888).copy();
    }
    else if (image.type() == CV_8UC1)
    {
        return QImage(image.data,
                      image.cols,
                      image.rows,
                      image.step,
                      QImage::Format_Grayscale8).copy();
    }

    return QImage();
}

void MainWindow::displayImage(const cv::Mat& image)
{
    QImage qImage = convert(image);

    if (qImage.isNull())
        return;

    ui->lblProcessedImage->setPixmap(
        QPixmap::fromImage(qImage).scaled(
            ui->lblProcessedImage->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation));
}

void MainWindow::on_btnProcess_clicked()
{
    if (originalImage.empty())
        return;

    // Step 1: Convert to grayscale
    cv::cvtColor(originalImage, processedImage, cv::COLOR_BGR2GRAY);

    // Step 2: Threshold
    cv::threshold(processedImage,
                  processedImage,
                  128,
                  255,
                  cv::THRESH_BINARY);

    DFSProcessor processor;

    QImage qImage = convert(processedImage);

    processor.process(qImage);


    ui->lblObjects->setText(
        QString::number(
            processor.objectCount()));



    ui->lblLargest->setText(
        QString::number(
            processor.largestObject()));



    ui->lblAverage->setText(
        QString::number(
            processor.averageSize()));



    ui->lblTime->setText(
        QString::number(
            processor.processingTime())
        + " ms");

    // Display grayscale image
     displayImage(processedImage);
}
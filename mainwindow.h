#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QFileDialog>
#include <QPixmap>
#include <QImage>

#include <opencv2/opencv.hpp>

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_btnLoad_clicked();
    void on_btnProcess_clicked();
    // void on_btnSave_clicked();
    // void on_btnReset_clicked();


private:
    Ui::MainWindow *ui;
    cv::Mat originalImage;
    cv::Mat processedImage;
    void displayImage(const cv::Mat &image);
    QImage convert(const cv::Mat& image);
};
#endif // MAINWINDOW_H

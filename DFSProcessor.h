#ifndef DFSPROCESSOR_H
#define DFSPROCESSOR_H

#include <QImage>
#include <QVector>

class DFSProcessor
{

public:

    DFSProcessor();

    void process(QImage &image);


    // Results
    int objectCount();
    int largestObject();
    double averageSize();
    double processingTime();


private:

    QVector<QVector<bool>> visited;


    void dfs(QImage &image,
             int x,
             int y,
             int &size);


    bool isValid(QImage &image,
                 int x,
                 int y);


    int objects;
    int largest;
    double average;
    double time;

};

#endif